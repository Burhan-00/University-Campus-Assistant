#ifndef DRAW_H
#define DRAW_H

// Colours, fonts, screen-scaling (DPI) and small drawing helpers.

#include <windows.h>

// ---------- Colour theme: dark slate sidebar, teal + sky-blue accents ----------
const COLORREF COL_SIDEBAR      = RGB(15, 23, 42);
const COLORREF COL_SIDEBAR_SEL  = RGB(30, 41, 59);
const COLORREF COL_SIDEBAR_DOWN = RGB(24, 33, 54);
const COLORREF COL_SIDEBAR_LINE = RGB(51, 65, 85);
const COLORREF COL_SIDEBAR_ICON = RGB(51, 65, 85);
const COLORREF COL_ACCENT       = RGB(94, 234, 212);    // light teal (sidebar highlights)
const COLORREF COL_PRIMARY      = RGB(13, 148, 136);    // buttons, nodes
const COLORREF COL_PRIMARY_DOWN = RGB(15, 118, 110);
const COLORREF COL_BG           = RGB(244, 247, 250);
const COLORREF COL_TEXT         = RGB(15, 23, 42);
const COLORREF COL_GRAY         = RGB(100, 116, 139);
const COLORREF COL_BORDER       = RGB(226, 232, 240);
const COLORREF COL_SHADOW       = RGB(230, 235, 242);
const COLORREF COL_LINE         = RGB(203, 213, 225);   // graph / tree lines
const COLORREF COL_ROW_ALT      = RGB(247, 250, 252);   // table zebra row
const COLORREF COL_ROW_SELECTED = RGB(204, 251, 241);   // selected table row
const COLORREF COL_SKY          = RGB(14, 165, 233);
const COLORREF COL_GREEN        = RGB(22, 163, 74);
const COLORREF COL_AMBER        = RGB(245, 158, 11);
const COLORREF COL_ROSE         = RGB(244, 63, 94);
const COLORREF COL_PURPLE       = RGB(139, 92, 246);
const COLORREF COL_WHITE        = RGB(255, 255, 255);
const COLORREF COL_BANNER_TEXT  = RGB(220, 245, 240);

// ---------- Screen scaling ----------
// All coordinates in the program are written for a 96 DPI screen ("logical units").
// S() converts logical units to real pixels, Unscale() converts back.
extern int g_dpi;

inline int S(int logicalValue)
{
    return MulDiv(logicalValue, g_dpi, 96);
}

inline int Unscale(int pixelValue)
{
    return MulDiv(pixelValue, 96, g_dpi);
}

void InitDpi();                     // makes the program DPI-aware (sharp text) and reads the DPI
int BeginLogicalUnits(HDC hdc);     // afterwards drawing uses logical units; finish with RestoreDC(hdc, result)

// ---------- Fonts ----------
// Fonts for text that WE paint (logical size, Windows scales them to the screen)
extern HFONT fNormal;
extern HFONT fBold;
extern HFONT fTitle;
extern HFONT fHeading;
extern HFONT fBig;
extern HFONT fSmall;
extern HFONT fTiny;

// Fonts for Windows controls (edit boxes, table, labels): real pixel size, scaled with S()
extern HFONT fCtlNormal;
extern HFONT fCtlSmall;

void CreateFonts();
void DeleteFonts();

// ---------- Drawing helpers (coordinates in logical units) ----------
void Box(HDC hdc, int left, int top, int right, int bottom, COLORREF color);
void Label(HDC hdc, const char* text, int x, int y, int width, int height, HFONT font, COLORREF color, UINT format);
void RoundBox(HDC hdc, int left, int top, int right, int bottom, COLORREF fill, COLORREF border, int radius);
void Circle(HDC hdc, int centerX, int centerY, int radius, COLORREF fill, COLORREF border);
void Line(HDC hdc, int x1, int y1, int x2, int y2, COLORREF color, int width);
COLORREF Mix(COLORREF first, COLORREF second, int percentOfSecond);     // blends two colours
void Gradient(HDC hdc, int left, int top, int right, int bottom, COLORREF colorLeft, COLORREF colorRight);
void CardFrame(HDC hdc, int left, int top, int right, int bottom);      // white card with border and shadow
void Pill(HDC hdc, const char* text, int left, int top, int width, int height, COLORREF color);    // small tag

#endif
