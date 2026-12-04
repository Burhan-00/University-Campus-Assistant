#include "Draw.h"

int g_dpi = 96;

HFONT fNormal;
HFONT fBold;
HFONT fTitle;
HFONT fHeading;
HFONT fBig;
HFONT fSmall;
HFONT fTiny;
HFONT fCtlNormal;
HFONT fCtlSmall;

// =====================================================================
//  Screen scaling
// =====================================================================
void InitDpi()
{
    // without this, Windows stretches the window and the text looks blurry
    SetProcessDPIAware();

    HDC screen = GetDC(nullptr);
    g_dpi = GetDeviceCaps(screen, LOGPIXELSX);
    ReleaseDC(nullptr, screen);
}

int BeginLogicalUnits(HDC hdc)
{
    int savedState = SaveDC(hdc);

    SetMapMode(hdc, MM_ANISOTROPIC);
    SetWindowExtEx(hdc, 96, 96, nullptr);
    SetViewportExtEx(hdc, g_dpi, g_dpi, nullptr);

    return savedState;
}

// =====================================================================
//  Fonts
// =====================================================================
// forControl = false: size in logical units, for our own painting
//                     (BeginLogicalUnits already scales it to the screen).
// forControl = true : size scaled with S(), because Windows controls do not use our drawing mode.
// Scaling a font twice would make the text far too big on 125% / 150% screens.
static HFONT MakeFont(int height, int weight, bool forControl)
{
    int pixels = forControl ? S(height) : height;

    return CreateFont(pixels, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                      OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                      DEFAULT_PITCH | FF_DONTCARE, "Segoe UI");
}

void CreateFonts()
{
    // sizes in logical pixels (96 DPI)
    fNormal = MakeFont(-13, FW_NORMAL, false);
    fBold = MakeFont(-13, FW_SEMIBOLD, false);
    fTitle = MakeFont(-22, FW_BOLD, false);
    fHeading = MakeFont(-18, FW_BOLD, false);
    fBig = MakeFont(-32, FW_BOLD, false);
    fSmall = MakeFont(-12, FW_NORMAL, false);
    fTiny = MakeFont(-11, FW_SEMIBOLD, false);

    fCtlNormal = MakeFont(-13, FW_NORMAL, true);
    fCtlSmall = MakeFont(-12, FW_NORMAL, true);
}

void DeleteFonts()
{
    DeleteObject(fNormal);
    DeleteObject(fBold);
    DeleteObject(fTitle);
    DeleteObject(fHeading);
    DeleteObject(fBig);
    DeleteObject(fSmall);
    DeleteObject(fTiny);
    DeleteObject(fCtlNormal);
    DeleteObject(fCtlSmall);
}

// =====================================================================
//  Drawing helpers
// =====================================================================
void Box(HDC hdc, int left, int top, int right, int bottom, COLORREF color)
{
    RECT area = { left, top, right, bottom };

    SetDCBrushColor(hdc, color);
    FillRect(hdc, &area, (HBRUSH)GetStockObject(DC_BRUSH));
}

void Label(HDC hdc, const char* text, int x, int y, int width, int height, HFONT font, COLORREF color, UINT format)
{
    RECT area = { x, y, x + width, y + height };

    SetBkMode(hdc, TRANSPARENT);
    SelectObject(hdc, font);
    SetTextColor(hdc, color);
    DrawText(hdc, text, -1, &area, format);
}

void RoundBox(HDC hdc, int left, int top, int right, int bottom, COLORREF fill, COLORREF border, int radius)
{
    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 1, border);
    HGDIOBJ oldBrush = SelectObject(hdc, brush);
    HGDIOBJ oldPen = SelectObject(hdc, pen);

    RoundRect(hdc, left, top, right, bottom, radius, radius);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

void Circle(HDC hdc, int centerX, int centerY, int radius, COLORREF fill, COLORREF border)
{
    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 1, border);
    HGDIOBJ oldBrush = SelectObject(hdc, brush);
    HGDIOBJ oldPen = SelectObject(hdc, pen);

    Ellipse(hdc, centerX - radius, centerY - radius, centerX + radius, centerY + radius);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

void Line(HDC hdc, int x1, int y1, int x2, int y2, COLORREF color, int width)
{
    HPEN pen = CreatePen(PS_SOLID, width, color);
    HGDIOBJ oldPen = SelectObject(hdc, pen);

    MoveToEx(hdc, x1, y1, nullptr);
    LineTo(hdc, x2, y2);

    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

// percentOfSecond: 0 = only the first colour, 100 = only the second colour
COLORREF Mix(COLORREF first, COLORREF second, int percentOfSecond)
{
    int red = GetRValue(first) + (GetRValue(second) - GetRValue(first)) * percentOfSecond / 100;
    int green = GetGValue(first) + (GetGValue(second) - GetGValue(first)) * percentOfSecond / 100;
    int blue = GetBValue(first) + (GetBValue(second) - GetBValue(first)) * percentOfSecond / 100;

    return RGB(red, green, blue);
}

// Draws thin vertical strips, each one a little closer to the right colour
void Gradient(HDC hdc, int left, int top, int right, int bottom, COLORREF colorLeft, COLORREF colorRight)
{
    int width = right - left;

    if (width < 1)
    {
        return;
    }

    for (int x = 0; x < width; x += 2)
    {
        int stripRight = left + x + 2;

        if (stripRight > right)
        {
            stripRight = right;
        }
        Box(hdc, left + x, top, stripRight, bottom, Mix(colorLeft, colorRight, x * 100 / width));
    }
}

void CardFrame(HDC hdc, int left, int top, int right, int bottom)
{
    Box(hdc, left + 3, top + 3, right + 3, bottom + 3, COL_SHADOW);
    Box(hdc, left, top, right, bottom, COL_BORDER);
    Box(hdc, left + 1, top + 1, right - 1, bottom - 1, COL_WHITE);
}

void Pill(HDC hdc, const char* text, int left, int top, int width, int height, COLORREF color)
{
    RoundBox(hdc, left, top, left + width, top + height, color, color, height);
    Label(hdc, text, left, top, width, height, fTiny, COL_WHITE, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}
