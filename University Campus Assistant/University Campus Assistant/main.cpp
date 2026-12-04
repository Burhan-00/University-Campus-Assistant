// main.cpp - University Campus Assistant
//
// This file creates the window, the controls (buttons, input fields, table),
// arranges them and paints the background.
//   Actions.cpp  - what each button does (uses the data structures)
//   Views.cpp    - pictures of the data structures and the dashboard
//   Draw.cpp     - colours, fonts, screen scaling and drawing helpers
//   AppData.cpp  - the data structures and the sample data

#include "Gui.h"
#include "Draw.h"
#include "AppData.h"
#include "Utils.h"
#include <stdio.h>
#include <string.h>

#pragma comment(lib, "comctl32.lib")
#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

// ======================= The pages =======================
// For every page: texts, input fields, buttons and table columns.
// 'badge' is the tag in the header that tells which data structure the page uses.
const PageInfo pages[PAGE_COUNT] =
{
    // ---- Dashboard ----
    { "Dashboard", "Overview of the campus system", "", "", "",
      0, {},
      5, { "Campus Navigation", "Student Requests", "Campus Events", "Campus Facilities", "Recommendations" },
      0, {}, {} },

    // ---- Graph ----
    { "Campus Navigation", "Graph (adjacency list) with BFS, DFS and shortest route",
      "Tip: click a row to fill the fields. 'Find Route' goes from the first field to the second field.\r\nBFS / DFS start from the first field (first location if empty).",
      "Campus Map", "DATA STRUCTURE:  GRAPH",
      2, { "Location name  (from)", "Connect to  (to)" },
      5, { "Add Location", "Add Connection", "BFS Traversal", "DFS Traversal", "Find Route" },
      3, { "ID", "Location", "Connected To" }, { 45, 135, 200 } },

    // ---- Queue ----
    { "Student Requests", "Queue (linked list) - first in, first out",
      "", "Queue View  (front to rear)", "DATA STRUCTURE:  QUEUE",
      2, { "Student name", "Request description" },
      2, { "Add Request", "Process Next Request" },
      4, { "Pos", "ID", "Student", "Request" }, { 50, 60, 130, 200 } },

    // ---- Binary Search Tree ----
    { "Campus Events", "Binary Search Tree - key is the Event ID",
      "Tip: click a row to fill the fields, then use Update or Delete. Date format: YYYY-MM-DD.",
      "Tree View", "DATA STRUCTURE:  BINARY SEARCH TREE",
      4, { "Event ID", "Event name", "Date (YYYY-MM-DD)", "Venue" },
      5, { "Insert Event", "Search Event", "Update Event", "Delete Event", "Show All (Inorder)" },
      4, { "ID", "Name", "Date", "Venue" }, { 55, 170, 95, 200 } },

    // ---- Hash Table ----
    { "Campus Facilities", "Hash Table with chaining - key is the Facility ID",
      "Category must be Study, Food, Medical, Sports or Administration. Click a row to fill the fields.",
      "Hash Table View  (color = category)", "DATA STRUCTURE:  HASH TABLE",
      4, { "Facility ID", "Facility name", "Category", "Location" },
      5, { "Add Facility", "Search Facility", "Update Facility", "Delete Facility", "Display Hash Table" },
      5, { "Bucket", "ID", "Name", "Category", "Location" }, { 60, 50, 150, 100, 200 } },

    // ---- Recommendations ----
    { "Facility Recommendations", "Choose what you need - the best facility is found using the hash table",
      "Click one of the buttons above.", "Recommended Facility", "USES:  HASH TABLE + IF / ELSE",
      0, {},
      5, { "Study", "Food", "Medical", "Sports", "Administration" },
      4, { "ID", "Name", "Category", "Location" }, { 55, 170, 110, 200 } },

    // ---- Data Structures guide (no picture, no buttons) ----
    { "Data Structures", "Which data structure is used where - click a row to read how it works",
      "Click a row to read how that data structure works.", "", "4 DATA STRUCTURES",
      0, {},
      0, {},
      5, { "Section", "Data structure", "Used for", "Operations (time)", "File" }, { 140, 150, 210, 250, 100 } }
};

// Rows of the "Data Structures" page
const GuideRow guideRows[GUIDE_COUNT] =
{
    { "Campus Navigation", "Graph (adjacency list)", "Locations and the paths between them",
      "Add O(1)  |  BFS, DFS O(V + E)", "Graph.cpp",
      "GRAPH (adjacency list): every campus location is a vertex and keeps a linked list of its neighbours.\r\n"
      "Add location O(1), add connection O(degree), BFS / DFS O(V + E).  Files: Graph.h, Graph.cpp." },

    { "Navigation - BFS", "Queue (IntQueue)", "Visiting order of BFS and shortest route",
      "enqueue / dequeue O(1)", "Queue.cpp",
      "QUEUE inside BFS: take a location from the FRONT, add its unvisited neighbours at the REAR. "
      "Locations are therefore visited level by level (nearest first) - this is also how 'Find Route' gets the fewest steps.\r\n"
      "DFS needs no queue: it uses recursion." },

    { "Student Requests", "Queue (linked list)", "Requests served first in, first out",
      "enqueue / dequeue O(1)", "Queue.cpp",
      "QUEUE (linked list): a new request joins at the REAR, the next request to process leaves from the FRONT (FIFO).\r\n"
      "We keep a front and a rear pointer, so both operations are O(1)." },

    { "Campus Events", "Binary Search Tree", "Events sorted by Event ID",
      "Insert / search / delete O(h)  |  inorder O(n)", "BST.cpp",
      "BINARY SEARCH TREE: smaller IDs go left, bigger IDs go right. Search, insert and delete follow one path from the root: "
      "O(h), about O(log n) when the tree is balanced.\r\n"
      "Inorder traversal (left, root, right) lists the events sorted by ID. Delete handles 0, 1 or 2 children." },

    { "Campus Facilities", "Hash Table (chaining)", "Find a facility by its ID",
      "Add / search / delete O(1) average", "HashTable.cpp",
      "HASH TABLE: bucket = Facility ID mod 11. Facilities that land in the same bucket are linked in a list (chaining).\r\n"
      "With a good spread every operation is O(1) on average; the worst case is O(n) if everything lands in one bucket." },

    { "Recommendations", "Hash Table + if / else", "Suggest a facility for a need",
      "Lookup O(1) average", "Actions.cpp",
      "A simple if / else chooses a preferred facility ID for the need (Study, Food, Medical, Sports, Administration), "
      "then the HASH TABLE finds that facility in O(1).\r\nNo machine learning is used." }
};

// ======================= Shared window state =======================
HWND hMain;
HWND hList;
HWND hOutput;
HWND hEdit[4];
int currentPage = PAGE_DASH;
RECT vizRect;
RECT statusBar;
int statusKind = MSG_INFO;
int highlightId = -1;
bool routeMode = false;
int recoFacilityId = -1;
bool ignoreSelect = false;

static HWND hNav[PAGE_COUNT];  // sidebar buttons
static HWND hButton[5];  // action buttons
static HWND hLabel[4];  // labels above the input fields
static HBRUSH brBackground;
static HBRUSH brWhite;
static HWND hHover = nullptr;  // sidebar / action button under the mouse

// Control IDs (the first ID of every group)
enum
{
    ID_NAV0 = 100,
    ID_BTN0 = 200,
    ID_LABEL0 = 300,
    ID_EDIT0 = 400,
    ID_LIST = 500,
    ID_OUTPUT = 501
};

// ======================= Small helpers =======================
void RepaintAll()
{
    InvalidateRect(hMain, nullptr, FALSE);
}

void RepaintRect(const RECT& r)
{
    RECT device = { S(r.left), S(r.top), S(r.right + 4), S(r.bottom + 4) };  // +4 = shadow
    InvalidateRect(hMain, &device, FALSE);
}

void SetOutput(const char* text, int kind)
{
    statusKind = kind;
    SetWindowText(hOutput, text);
    RepaintRect(statusBar);
}

void GetField(int index, char* buffer, int size)
{
    GetWindowText(hEdit[index], buffer, size);
    Trim(buffer);
}

void ClearFields()
{
    for (int i = 0; i < 4; i++)
    {
        SetWindowText(hEdit[i], "");
    }
}

// Move / resize a control; the numbers are logical units
static void MoveCtl(HWND control, int x, int y, int w, int h)
{
    MoveWindow(control, S(x), S(y), S(w), S(h), TRUE);
}

// ======================= The table =======================
static void SetupColumns()
{
    // delete the old columns one by one until none is left
    while (ListView_DeleteColumn(hList, 0))
    {
    }

    const PageInfo& page = pages[currentPage];
    for (int i = 0; i < page.colCount; i++)
    {
        LVCOLUMN column;
        ZeroMemory(&column, sizeof(column));
        column.mask = LVCF_TEXT | LVCF_WIDTH;
        column.pszText = (LPSTR)page.cols[i];
        column.cx = S(page.widths[i]);
        ListView_InsertColumn(hList, i, &column);
    }
}

void AddRow(const char* c0, const char* c1, const char* c2, const char* c3, const char* c4)
{
    LVITEM item;
    ZeroMemory(&item, sizeof(item));
    item.mask = LVIF_TEXT;
    item.iItem = ListView_GetItemCount(hList);
    item.pszText = (LPSTR)c0;
    int row = ListView_InsertItem(hList, &item);

    const char* cells[4] = { c1, c2, c3, c4 };
    for (int i = 0; i < 4; i++)
    {
        if (cells[i] != nullptr)
        {
            ListView_SetItemText(hList, row, i + 1, (LPSTR)cells[i]);
        }
    }
}

// Fill the table from the data structure of the current page
void RefreshList()
{
    ListView_DeleteAllItems(hList);
    char firstCell[32];
    char secondCell[32];
    char connections[600];

    if (currentPage == PAGE_GRAPH)
    {
        for (int i = 0; i < campusGraph.getLocationCount(); i++)
        {
            snprintf(firstCell, sizeof(firstCell), "%d", i);
            campusGraph.getConnectionsText(i, connections, sizeof(connections));
            AddRow(firstCell, campusGraph.getLocationName(i), connections);
        }
    }
    else if (currentPage == PAGE_QUEUE)
    {
        int position = 1;
        for (RequestNode* node = requests.getFront(); node != nullptr; node = node->next)
        {
            snprintf(firstCell, sizeof(firstCell), "%d", position++);
            snprintf(secondCell, sizeof(secondCell), "#%d", node->data.id);
            AddRow(firstCell, secondCell, node->data.student, node->data.text);
        }
    }
    else if (currentPage == PAGE_BST)
    {
        Event list[MAX_EVENTS];
        int count = events.inorderToArray(list, MAX_EVENTS);  // inorder = sorted by ID
        for (int i = 0; i < count; i++)
        {
            snprintf(firstCell, sizeof(firstCell), "%d", list[i].id);
            AddRow(firstCell, list[i].name, list[i].date, list[i].venue);
        }
    }
    else if (currentPage == PAGE_HASH)
    {
        Facility list[MAX_FACILITIES];
        int bucketOf[MAX_FACILITIES];
        int count = facilities.copyToArray(list, bucketOf, MAX_FACILITIES);
        for (int i = 0; i < count; i++)
        {
            snprintf(firstCell, sizeof(firstCell), "%d", bucketOf[i]);
            snprintf(secondCell, sizeof(secondCell), "%d", list[i].id);
            AddRow(firstCell, secondCell, list[i].name, list[i].category, list[i].location);
        }
    }
    else if (currentPage == PAGE_GUIDE)
    {
        for (int i = 0; i < GUIDE_COUNT; i++)
        {
            AddRow(guideRows[i].section, guideRows[i].structure, guideRows[i].usedFor,
                   guideRows[i].operations, guideRows[i].file);
        }
    }
    RepaintAll();
}

// Select (and scroll to) the row whose column 'column' has this text
void SelectRow(int column, const char* text)
{
    char cell[128];
    for (int row = 0; row < ListView_GetItemCount(hList); row++)
    {
        ListView_GetItemText(hList, row, column, cell, sizeof(cell));
        if (strcmp(cell, text) == 0)
        {
            ignoreSelect = true;  // do not copy the row into the fields
            ListView_SetItemState(hList, row, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
            ListView_EnsureVisible(hList, row, FALSE);
            ignoreSelect = false;
            return;
        }
    }
}

// Zebra stripes and a soft indigo selection
static LRESULT TableCustomDraw(LPNMLVCUSTOMDRAW draw)
{
    if (draw->nmcd.dwDrawStage == CDDS_PREPAINT)
    {
        return CDRF_NOTIFYITEMDRAW;
    }

    if (draw->nmcd.dwDrawStage == CDDS_ITEMPREPAINT)
    {
        int row = (int)draw->nmcd.dwItemSpec;
        bool selected = (ListView_GetItemState(hList, row, LVIS_SELECTED) & LVIS_SELECTED) != 0;
        if (selected)
        {
            draw->clrTextBk = COL_ROW_SELECTED;
            draw->nmcd.uItemState &= ~(CDIS_SELECTED | CDIS_FOCUS);  // no default blue highlight
        }
        else
        {
            draw->clrTextBk = (row % 2) ? COL_ROW_ALT : COL_WHITE;
        }
        draw->clrText = COL_TEXT;
        return CDRF_NEWFONT;
    }
    return CDRF_DODEFAULT;
}

// ======================= Layout =======================
// Places all controls for the current page (logical units).
static void LayoutControls()
{
    RECT client;
    GetClientRect(hMain, &client);
    int clientWidth = Unscale(client.right);
    int clientHeight = Unscale(client.bottom);

    const PageInfo& page = pages[currentPage];
    bool dashboard = (currentPage == PAGE_DASH);
    bool hasPicture = (page.vizTitle[0] != '\0');

    int contentLeft = SIDEBAR_W + 30;  // left edge of the content area
    int contentWidth = clientWidth - contentLeft - 30;  // width of the content area
    if (contentWidth < 300)
    {
        contentWidth = 300;
    }

    // sidebar buttons
    for (int i = 0; i < PAGE_COUNT; i++)
    {
        MoveCtl(hNav[i], 0, 118 + i * 46, SIDEBAR_W, 42);
    }

    // input fields: label on top, edit box below
    int fieldsTop = 92;
    for (int i = 0; i < 4; i++)
    {
        bool visible = (i < page.fieldCount);
        if (visible)
        {
            int fieldWidth = (contentWidth - (page.fieldCount - 1) * 15) / page.fieldCount;
            int fieldX = contentLeft + i * (fieldWidth + 15);
            MoveCtl(hLabel[i], fieldX, fieldsTop, fieldWidth, 18);
            MoveCtl(hEdit[i], fieldX, fieldsTop + 20, fieldWidth, 26);
        }
        ShowWindow(hLabel[i], visible ? SW_SHOW : SW_HIDE);
        ShowWindow(hEdit[i], visible ? SW_SHOW : SW_HIDE);
    }

    // action buttons
    int buttonsTop;
    if (dashboard)
    {
        buttonsTop = clientHeight - 70;
    }
    else if (page.fieldCount > 0)
    {
        buttonsTop = fieldsTop + 56;
    }
    else
    {
        buttonsTop = fieldsTop;
    }

    int gap = 12;
    int buttonWidth = 170;
    if (page.buttonCount > 0)
    {
        buttonWidth = (contentWidth - (page.buttonCount - 1) * gap) / page.buttonCount;
        if (!dashboard && buttonWidth > 160)
        {
            buttonWidth = 160;
        }
    }
    for (int i = 0; i < 5; i++)
    {
        if (i < page.buttonCount)
        {
            MoveCtl(hButton[i], contentLeft + i * (buttonWidth + gap), buttonsTop, buttonWidth, 36);
        }
        ShowWindow(hButton[i], i < page.buttonCount ? SW_SHOW : SW_HIDE);
    }

    // table (left), picture panel (right), result box (bottom)
    ShowWindow(hList, dashboard ? SW_HIDE : SW_SHOW);
    ShowWindow(hOutput, dashboard ? SW_HIDE : SW_SHOW);
    if (dashboard)
    {
        return;
    }

    int outputHeight = 90;
    int outputTop = clientHeight - outputHeight - 20;
    int tableTop = (page.buttonCount > 0) ? buttonsTop + 36 + 14 : buttonsTop;
    int tableHeight = outputTop - tableTop - 14;
    if (tableHeight < 100)
    {
        tableHeight = 100;
    }
    int tableWidth = hasPicture ? (contentWidth * 58) / 100 : contentWidth;

    MoveCtl(hList, contentLeft, tableTop, tableWidth, tableHeight);
    if (hasPicture)
    {
        SetRect(&vizRect, contentLeft + tableWidth + 16, tableTop, contentLeft + contentWidth, tableTop + tableHeight);
    }
    else
    {
        SetRect(&vizRect, 0, 0, 0, 0);
    }
    MoveCtl(hOutput, contentLeft, outputTop, contentWidth, outputHeight);
    SetRect(&statusBar, contentLeft - 12, outputTop, contentLeft - 6, outputTop + outputHeight);

    if (page.colCount > 0)  // the last column takes the remaining width
    {
        ListView_SetColumnWidth(hList, page.colCount - 1, LVSCW_AUTOSIZE_USEHEADER);
    }
}

void SwitchPage(int pageNumber)
{
    currentPage = pageNumber;
    const PageInfo& page = pages[pageNumber];

    highlightId = -1;
    routeMode = false;
    recoFacilityId = -1;
    campusGraph.clearVisitedOrder();

    ClearFields();
    for (int i = 0; i < 4; i++)
    {
        SetWindowText(hLabel[i], i < page.fieldCount ? page.fields[i] : "");
    }
    for (int i = 0; i < page.buttonCount; i++)
    {
        SetWindowText(hButton[i], page.buttons[i]);
    }

    SetupColumns();
    LayoutControls();
    RefreshList();

    char message[700];
    strncpy(message, page.hint, sizeof(message) - 1);
    message[sizeof(message) - 1] = '\0';
    if (pageNumber == PAGE_QUEUE)
    {
        AppendQueueStatus(message, sizeof(message));
    }
    SetOutput(message, MSG_INFO);

    for (int i = 0; i < PAGE_COUNT; i++)
    {
        InvalidateRect(hNav[i], nullptr, TRUE);  // redraw the highlighted sidebar button
    }
    RepaintAll();
}

// ======================= Painting =======================
static void PaintSidebar(HDC hdc, int clientHeight)
{
    Box(hdc, 0, 0, SIDEBAR_W, clientHeight, COL_SIDEBAR);

    // application name on two lines, with the 64-bit tag
    Label(hdc, "University", 22, 16, 110, 24, fHeading, COL_WHITE, DT_LEFT | DT_SINGLELINE);
    Pill(hdc, (sizeof(void*) == 8) ? "x64" : "x86", 150, 20, 36, 16, COL_PRIMARY);
    Label(hdc, "Campus Assistant", 22, 38, SIDEBAR_W - 28, 24, fHeading, COL_WHITE, DT_LEFT | DT_SINGLELINE);
    Label(hdc, "Data Structures Project", 22, 66, SIDEBAR_W - 28, 18, fSmall, COL_ACCENT, DT_LEFT | DT_SINGLELINE);
    Box(hdc, 22, 94, SIDEBAR_W - 22, 95, COL_SIDEBAR_LINE);

    Label(hdc, "Graph | Queue | BST | Hash Table", 22, clientHeight - 30, SIDEBAR_W - 28, 16, fTiny, COL_ACCENT, DT_LEFT | DT_SINGLELINE);
}

// clientWidth and clientHeight are the client size in logical units
static void PaintWindow(HDC hdc, int clientWidth, int clientHeight)
{
    PaintSidebar(hdc, clientHeight);
    Box(hdc, SIDEBAR_W, 0, clientWidth, clientHeight, COL_BG);

    int contentLeft = SIDEBAR_W + 30;
    int contentWidth = clientWidth - contentLeft - 30;
    const PageInfo& page = pages[currentPage];
    Label(hdc, page.title, contentLeft, 16, contentWidth, 30, fTitle, COL_TEXT, DT_LEFT | DT_SINGLELINE);
    Label(hdc, page.subtitle, contentLeft, 48, contentWidth, 20, fNormal, COL_GRAY, DT_LEFT | DT_SINGLELINE);

    // tag that tells which data structure this page uses
    static const COLORREF badgeColors[PAGE_COUNT] = { COL_PRIMARY, COL_SKY, COL_ROSE, COL_AMBER,
                                                      COL_GREEN, COL_PURPLE, COL_PRIMARY_DOWN };
    if (page.badge[0] != '\0')
    {
        Pill(hdc, page.badge, contentLeft + contentWidth - 240, 18, 240, 24, badgeColors[currentPage]);
    }

    if (currentPage == PAGE_DASH)
    {
        PaintDashboard(hdc, clientHeight, contentLeft, contentWidth);
        return;
    }

    // coloured strip next to the result box: green = done, red = error, indigo = information
    COLORREF stripColor = (statusKind == MSG_OK) ? COL_GREEN : (statusKind == MSG_ERR) ? COL_ROSE : COL_PRIMARY;
    Box(hdc, statusBar.left, statusBar.top, statusBar.right, statusBar.bottom, stripColor);

    if (page.vizTitle[0] != '\0')
    {
        PaintPageView(hdc);
    }
}

// Sidebar button: round icon with a letter + text (lighter when the mouse is over it)
static void DrawNavButton(HDC hdc, int page, const char* text, int width, int height, bool pressed, bool hover)
{
    // Dashboard, Graph, Queue, Tree, Hash, Recommend, Info
    static const char* icons[PAGE_COUNT] = { "D", "G", "Q", "T", "H", "R", "i" };
    bool selected = (page == currentPage);

    COLORREF background = COL_SIDEBAR;
    if (selected)
    {
        background = COL_SIDEBAR_SEL;
    }
    else if (pressed)
    {
        background = COL_SIDEBAR_SEL;
    }
    else if (hover)
    {
        background = COL_SIDEBAR_DOWN;
    }
    Box(hdc, 0, 0, width, height, background);
    if (selected)
    {
        Box(hdc, 0, 0, 5, height, COL_ACCENT);
    }

    int cy = height / 2;
    COLORREF iconColor = (selected || hover) ? COL_PRIMARY : COL_SIDEBAR_ICON;
    Circle(hdc, 34, cy, 12, iconColor, iconColor);
    Label(hdc, icons[page], 22, cy - 12, 24, 24, fTiny, COL_WHITE, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    Label(hdc, text, 56, 0, width - 56, height, fNormal, COL_WHITE, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
}

// Indigo rounded action button with a small shadow (lighter on hover, pressed = moves down)
static void DrawActionButton(HDC hdc, const char* text, int width, int height, bool pressed, bool hover)
{
    Box(hdc, 0, 0, width, height, COL_BG);
    int offset = pressed ? 2 : 0;
    if (!pressed)
    {
        RoundBox(hdc, 0, 2, width, height, COL_BORDER, COL_BORDER, 10);  // shadow
    }

    COLORREF color = COL_PRIMARY;
    if (pressed)
    {
        color = COL_PRIMARY_DOWN;
    }
    else if (hover)
    {
        color = Mix(COL_PRIMARY, COL_WHITE, 15);
    }
    RoundBox(hdc, 0, offset, width, height - 2 + offset, color, color, 10);
    Label(hdc, text, 6, offset, width - 12, height - 2, fBold, COL_WHITE, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
}

static void DrawButton(LPDRAWITEMSTRUCT item)
{
    char text[64];
    GetWindowText(item->hwndItem, text, sizeof(text));
    bool pressed = (item->itemState & ODS_SELECTED) != 0;
    bool hover = (item->hwndItem == hHover);

    int saved = BeginLogicalUnits(item->hDC);
    int width = Unscale(item->rcItem.right - item->rcItem.left) + 1;
    int height = Unscale(item->rcItem.bottom - item->rcItem.top) + 1;

    int id = (int)item->CtlID;
    if (id >= ID_NAV0 && id < ID_NAV0 + PAGE_COUNT)
    {
        DrawNavButton(item->hDC, id - ID_NAV0, text, width, height, pressed, hover);
    }
    else
    {
        DrawActionButton(item->hDC, text, width, height, pressed, hover);
    }
    RestoreDC(item->hDC, saved);
}

// ======================= Creating the controls =======================
static HWND MakeControl(const char* className, const char* text, DWORD style, int id, HFONT font)
{
    HWND control = CreateWindow(className, text, WS_CHILD | style, 0, 0, 10, 10,
                                hMain, (HMENU)(INT_PTR)id, GetModuleHandle(nullptr), nullptr);
    SendMessage(control, WM_SETFONT, (WPARAM)font, TRUE);
    return control;
}

static void CreateControls()
{
    INITCOMMONCONTROLSEX common;
    common.dwSize = sizeof(common);
    common.dwICC = ICC_LISTVIEW_CLASSES;
    InitCommonControlsEx(&common);

    CreateFonts();
    brBackground = CreateSolidBrush(COL_BG);
    brWhite = CreateSolidBrush(COL_WHITE);

    static const char* navNames[PAGE_COUNT] = { "Dashboard", "Campus Navigation", "Student Requests",
                                                "Campus Events", "Campus Facilities", "Recommendations", "Data Structures" };
    for (int i = 0; i < PAGE_COUNT; i++)
    {
        hNav[i] = MakeControl("BUTTON", navNames[i], WS_VISIBLE | BS_OWNERDRAW, ID_NAV0 + i, fCtlNormal);
    }

    for (int i = 0; i < 5; i++)
    {
        hButton[i] = MakeControl("BUTTON", "", BS_OWNERDRAW, ID_BTN0 + i, fCtlNormal);
    }

    for (int i = 0; i < 4; i++)
    {
        hLabel[i] = MakeControl("STATIC", "", SS_LEFT, ID_LABEL0 + i, fCtlSmall);
        hEdit[i] = MakeControl("EDIT", "", WS_BORDER | ES_AUTOHSCROLL, ID_EDIT0 + i, fCtlNormal);
        SendMessage(hEdit[i], EM_LIMITTEXT, 70, 0);
    }

    hList = MakeControl(WC_LISTVIEW, "", WS_BORDER | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS, ID_LIST, fCtlNormal);
    ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);

    hOutput = MakeControl("EDIT", "", WS_BORDER | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL, ID_OUTPUT, fCtlNormal);
}

// ======================= Mouse hover =======================
static bool IsButtonControl(HWND window)
{
    if (window == nullptr)
    {
        return false;
    }
    for (int i = 0; i < PAGE_COUNT; i++)
    {
        if (window == hNav[i])
        {
            return true;
        }
    }

    for (int i = 0; i < 5; i++)
    {
        if (window == hButton[i])
        {
            return true;
        }
    }

    return false;
}

// ======================= Window procedure =======================
static LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        hMain = hwnd;
        CreateControls();
        SwitchPage(PAGE_DASH);
        SetTimer(hwnd, 1, 60, nullptr);  // checks which button is under the mouse
        return 0;

    case WM_TIMER:
    {
        POINT mouse;
        GetCursorPos(&mouse);
        HWND under = WindowFromPoint(mouse);
        if (!IsButtonControl(under))
        {
            under = nullptr;
        }
        if (under != hHover)
        {
            HWND old = hHover;
            hHover = under;
            if (old != nullptr)
            {
                InvalidateRect(old, nullptr, FALSE);
            }
            if (under != nullptr)
            {
                InvalidateRect(under, nullptr, FALSE);
            }
        }
        return 0;
    }

    case WM_SETCURSOR:  // hand cursor over the buttons
        if (IsButtonControl((HWND)wParam))
        {
            SetCursor(LoadCursor(nullptr, IDC_HAND));
            return TRUE;
        }
        break;

    case WM_SIZE:
        if (hList != nullptr)
        {
            LayoutControls();
        }
        return 0;

    case WM_GETMINMAXINFO:
    {
        MINMAXINFO* info = (MINMAXINFO*)lParam;
        int minWidth = S(1000);
        int minHeight = S(580);
        if (minWidth > GetSystemMetrics(SM_CXSCREEN))
        {
            minWidth = GetSystemMetrics(SM_CXSCREEN);
        }
        if (minHeight > GetSystemMetrics(SM_CYSCREEN))
        {
            minHeight = GetSystemMetrics(SM_CYSCREEN);
        }
        info->ptMinTrackSize.x = minWidth;
        info->ptMinTrackSize.y = minHeight;
        return 0;
    }

    case WM_COMMAND:
        if (HIWORD(wParam) == BN_CLICKED)
        {
            int id = LOWORD(wParam);
            if (id >= ID_NAV0 && id < ID_NAV0 + PAGE_COUNT)
            {
                SwitchPage(id - ID_NAV0);
            }
            else if (id >= ID_BTN0 && id < ID_BTN0 + 5)
            {
                OnAction(id - ID_BTN0);
            }
        }
        return 0;

    case WM_NOTIFY:
    {
        NMHDR* header = (NMHDR*)lParam;
        if (header->hwndFrom == hList)
        {
            if (header->code == NM_CUSTOMDRAW)
            {
                return TableCustomDraw((LPNMLVCUSTOMDRAW)lParam);
            }

            if (header->code == LVN_ITEMCHANGED)  // a row became selected
            {
                NMLISTVIEW* change = (NMLISTVIEW*)lParam;
                bool nowSelected = (change->uNewState & LVIS_SELECTED) != 0;
                bool wasSelected = (change->uOldState & LVIS_SELECTED) != 0;
                if ((change->uChanged & LVIF_STATE) && nowSelected && !wasSelected)
                {
                    OnRowSelected(change->iItem);
                }
            }
        }
        return 0;
    }

    case WM_DRAWITEM:
        DrawButton((LPDRAWITEMSTRUCT)lParam);
        return TRUE;

    case WM_CTLCOLORSTATIC:  // colours of the labels and of the read-only result box
    {
        HDC hdc = (HDC)wParam;
        if ((HWND)lParam == hOutput)
        {
            SetBkColor(hdc, COL_WHITE);
            SetTextColor(hdc, COL_TEXT);
            return (LRESULT)brWhite;
        }
        SetBkColor(hdc, COL_BG);
        SetTextColor(hdc, COL_GRAY);
        return (LRESULT)brBackground;
    }

    case WM_ERASEBKGND:
        return 1;  // we paint everything ourselves (no flicker)

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT client;
        GetClientRect(hwnd, &client);

        // draw into a memory bitmap first, then copy it to the window
        HDC memory = CreateCompatibleDC(hdc);
        HBITMAP bitmap = CreateCompatibleBitmap(hdc, client.right, client.bottom);
        HGDIOBJ oldBitmap = SelectObject(memory, bitmap);

        int saved = BeginLogicalUnits(memory);
        PaintWindow(memory, Unscale(client.right) + 1, Unscale(client.bottom) + 1);
        RestoreDC(memory, saved);

        BitBlt(hdc, 0, 0, client.right, client.bottom, memory, 0, 0, SRCCOPY);
        SelectObject(memory, oldBitmap);
        DeleteObject(bitmap);
        DeleteDC(memory);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DESTROY:
        KillTimer(hwnd, 1);
        DeleteFonts();
        DeleteObject(brBackground);
        DeleteObject(brWhite);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, message, wParam, lParam);
}

// Enter = press the main button, Tab / Shift+Tab = jump between the input fields.
// Returns true if the key was handled.
static bool HandleKey(const MSG& msg)
{
    if (msg.message != WM_KEYDOWN || (msg.wParam != VK_RETURN && msg.wParam != VK_TAB))
    {
        return false;
    }

    int current = -1;
    for (int i = 0; i < 4; i++)
    {
        if (GetFocus() == hEdit[i])
        {
            current = i;
        }
    }

    if (current < 0)
    {
        return false;
    }

    if (msg.wParam == VK_RETURN)
    {
        OnAction(PrimaryAction());
        return true;
    }

    bool backwards = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    int next = current;
    for (int tries = 0; tries < 4; tries++)
    {
        next = (next + (backwards ? 3 : 1)) % 4;
        if (IsWindowVisible(hEdit[next]))
        {
            break;
        }
    }
    SetFocus(hEdit[next]);
    SendMessage(hEdit[next], EM_SETSEL, 0, -1);
    return true;
}

// ======================= Program start =======================
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int showCommand)
{
    InitDpi();  // sharp text on high-DPI screens
    LoadSampleData();

    WNDCLASSEX windowClass;
    ZeroMemory(&windowClass, sizeof(windowClass));
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = WndProc;
    windowClass.hInstance = hInstance;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    windowClass.lpszClassName = "UniversityCampusAssistantWindow";
    if (!RegisterClassEx(&windowClass))
    {
        return 0;
    }

    // window size: 1160 x 660 (logical), but never bigger than the screen
    int width = S(1160);
    int height = S(660);
    if (width > GetSystemMetrics(SM_CXSCREEN) * 95 / 100)
    {
        width = GetSystemMetrics(SM_CXSCREEN) * 95 / 100;
    }
    if (height > GetSystemMetrics(SM_CYSCREEN) * 90 / 100)
    {
        height = GetSystemMetrics(SM_CYSCREEN) * 90 / 100;
    }

    char title[120];
    snprintf(title, sizeof(title), "University Campus Assistant  (%d-bit)", (int)(sizeof(void*) * 8));

    HWND window = CreateWindowEx(0, "UniversityCampusAssistantWindow", title,
                                 WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
                                 CW_USEDEFAULT, CW_USEDEFAULT, width, height, nullptr, nullptr, hInstance, nullptr);
    if (window == nullptr)
    {
        return 0;
    }

    ShowWindow(window, showCommand);
    UpdateWindow(window);

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0) > 0)
    {
        if (HandleKey(msg))
        {
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}
