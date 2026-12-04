#ifndef GUI_H
#define GUI_H

// Things shared between main.cpp (window), Actions.cpp (buttons) and Views.cpp (pictures).

#include <windows.h>
#include <commctrl.h>

// ---------- Pages ----------
enum
{
    PAGE_DASH,
    PAGE_GRAPH,
    PAGE_QUEUE,
    PAGE_BST,
    PAGE_HASH,
    PAGE_RECO,
    PAGE_GUIDE,
    PAGE_COUNT
};

// What one page looks like: texts of the fields and buttons, columns of the table
struct PageInfo
{
    const char* title;
    const char* subtitle;
    const char* hint;        // first text shown in the result box
    const char* vizTitle;    // title of the picture panel (empty = no picture)
    const char* badge;       // small tag in the header: which data structure this page uses
    int fieldCount;
    const char* fields[4];
    int buttonCount;
    const char* buttons[5];
    int colCount;
    const char* cols[5];
    int widths[5];
};

extern const PageInfo pages[PAGE_COUNT];

// One row of the "Data Structures" page: which data structure is used where
struct GuideRow
{
    const char* section;      // part of the application
    const char* structure;    // data structure used
    const char* usedFor;
    const char* operations;   // main operations and their time
    const char* file;
    const char* note;         // explanation shown when the row is clicked
};

const int GUIDE_COUNT = 6;
extern const GuideRow guideRows[GUIDE_COUNT];

// Kinds of messages in the result box (decides the colour of the strip)
enum
{
    MSG_INFO,
    MSG_OK,
    MSG_ERR
};

const int SIDEBAR_W = 210;

// ---------- Shared window state (defined in main.cpp) ----------
extern HWND hMain;       // main window
extern HWND hList;       // table
extern HWND hOutput;     // result box
extern HWND hEdit[4];
extern int currentPage;
extern RECT vizRect;            // picture panel (logical units)
extern RECT statusBar;          // coloured strip next to the result box (logical units)
extern int statusKind;
extern int highlightId;         // item highlighted in the BST / hash picture (-1 = none)
extern bool routeMode;          // graph: last action was "Find Route"
extern int recoFacilityId;      // facility shown on the recommendation page (-1 = none)
extern bool ignoreSelect;       // true while the program selects a row itself

// ---------- Helpers implemented in main.cpp ----------
void SetOutput(const char* text, int kind = MSG_INFO);   // show a message in the result box
void GetField(int index, char* buffer, int size);        // read (and trim) an input field
void ClearFields();
void AddRow(const char* c0, const char* c1 = nullptr, const char* c2 = nullptr,
            const char* c3 = nullptr, const char* c4 = nullptr);   // add a row to the table
void RefreshList();                                      // refill the table and redraw
void SelectRow(int column, const char* text);            // select the table row with this text
void SwitchPage(int page);
void RepaintAll();
void RepaintRect(const RECT& logicalRect);

// ---------- Button logic (Actions.cpp) ----------
void OnAction(int button);          // one of the action buttons was clicked
int  PrimaryAction();               // which button the Enter key presses
void OnRowSelected(int row);        // a table row was clicked
void AppendQueueStatus(char* message, int size);

// ---------- Pictures (Views.cpp) ----------
void PaintDashboard(HDC hdc, int clientHeight, int contentLeft, int contentWidth);
void PaintPageView(HDC hdc);        // picture panel of the current page

#endif
