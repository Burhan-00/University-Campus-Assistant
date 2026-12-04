// Views.cpp - the pictures: dashboard, graph map, queue, tree, hash table, recommendation card.
// All coordinates are in logical units (96 DPI); the scaling is done in Draw.cpp.

#include "Gui.h"
#include "Draw.h"
#include "AppData.h"
#include "Utils.h"
#include <stdio.h>
#include <math.h>

static COLORREF CategoryColor(const char* category)
{
    if (IsSameText(category, "Study"))
    {
        return COL_SKY;
    }
    else if (IsSameText(category, "Food"))
    {
        return COL_AMBER;
    }
    else if (IsSameText(category, "Medical"))
    {
        return COL_ROSE;
    }
    else if (IsSameText(category, "Sports"))
    {
        return COL_GREEN;
    }
    else
    {
        return COL_PURPLE;
    }
}

static void DrawEmptyText(HDC hdc, RECT panel, const char* text)
{
    Label(hdc, text, panel.left, panel.top + 90, panel.right - panel.left, 24, fNormal, COL_GRAY, DT_CENTER | DT_SINGLELINE);
}

// =====================================================================
//  Graph: locations on a circle, lines are the paths
// =====================================================================
static void DrawGraphView(HDC hdc, RECT panel)
{
    int n = campusGraph.getLocationCount();
    if (n == 0)
    {
        DrawEmptyText(hdc, panel, "No locations yet");
        return;
    }

    // centre and size of the circle on which the locations are placed
    int top = panel.top + 44;
    int bottom = panel.bottom - 26;
    int cx = (panel.left + panel.right) / 2;
    int cy = (top + bottom) / 2;
    int rx = (panel.right - panel.left) / 2 - 52;
    int ry = (bottom - top) / 2 - 22;
    if (rx < 30)
    {
        rx = 30;
    }
    if (ry < 30)
    {
        ry = 30;
    }

    int x[MAX_LOCATIONS];
    int y[MAX_LOCATIONS];
    int visitNumber[MAX_LOCATIONS];
    for (int i = 0; i < n; i++)
    {
        double angle = -3.14159265 / 2.0 + 2.0 * 3.14159265 * i / n;
        x[i] = cx + (int)(rx * cos(angle));
        y[i] = cy + (int)(ry * sin(angle));
        visitNumber[i] = -1;  // -1 = not part of the last BFS / DFS / route
    }
    for (int k = 0; k < campusGraph.getVisitedCount(); k++)
    {
        visitNumber[campusGraph.getVisitedLocation(k)] = k;
    }

    // paths (locationA route is drawn thick and amber)
    for (int locationA = 0; locationA < n; locationA++)
    {
        for (int locationB = locationA + 1; locationB < n; locationB++)
        {
            if (!campusGraph.hasConnection(locationA, locationB))
            {
                continue;
            }
            bool onRoute = routeMode && visitNumber[locationA] >= 0 && visitNumber[locationB] >= 0 &&
                           (visitNumber[locationA] - visitNumber[locationB] == 1 || visitNumber[locationB] - visitNumber[locationA] == 1);
            Line(hdc, x[locationA], y[locationA], x[locationB], y[locationB], onRoute ? COL_AMBER : COL_LINE, onRoute ? 4 : 2);
        }
    }

    // locations (amber + number = visit order, indigo + number = location ID)
    for (int i = 0; i < n; i++)
    {
        bool visited = visitNumber[i] >= 0;
        Circle(hdc, x[i], y[i], 14, visited ? COL_AMBER : COL_PRIMARY, COL_WHITE);

        char number[16];
        snprintf(number, sizeof(number), "%d", visited ? visitNumber[i] + 1 : i);
        Label(hdc, number, x[i] - 14, y[i] - 14, 28, 28, fTiny, COL_WHITE, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        Label(hdc, campusGraph.getLocationName(i), x[i] - 48, y[i] + 15, 96, 16, fTiny, COL_TEXT,
              DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }
    Label(hdc, "Indigo = location ID   |   Amber = visit / route order", panel.left + 10, panel.bottom - 22,
          panel.right - panel.left - 20, 16, fTiny, COL_GRAY, DT_CENTER | DT_SINGLELINE);
}

// =====================================================================
//  Queue: boxes from FRONT (top) to REAR (bottom)
// =====================================================================
static void DrawQueueView(HDC hdc, RECT panel)
{
    int count = requests.size();
    if (count == 0)
    {
        DrawEmptyText(hdc, panel, "Queue is empty");
        return;
    }

    int boxHeight = 40;
    int gap = 16;
    int y = panel.top + 46;
    int left = panel.left + 90;
    int right = panel.right - 18;
    int maxShown = (panel.bottom - y - 14 + gap) / (boxHeight + gap);
    if (maxShown < 1)
    {
        maxShown = 1;
    }

    RequestNode* node = requests.getFront();
    RequestNode* rear = requests.getRear();
    for (int i = 0; node != nullptr && i < maxShown; i++, node = node->next)
    {
        bool isFront = (i == 0);
        bool isRear = (node == rear);

        COLORREF fill = isFront ? Mix(COL_GREEN, COL_WHITE, 88) : Mix(COL_PRIMARY, COL_WHITE, 92);
        COLORREF border = isFront ? COL_GREEN : Mix(COL_PRIMARY, COL_WHITE, 60);
        RoundBox(hdc, left, y, right, y + boxHeight, fill, border, 10);

        char text[160];
        snprintf(text, sizeof(text), "#%d  %s", node->data.id, node->data.student);
        Label(hdc, text, left + 12, y, right - left - 20, boxHeight, fBold, COL_TEXT,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

        // FRONT / REAR tags
        if (isFront && isRear)
        {
            Pill(hdc, "FRONT", panel.left + 14, y + 1, 62, 18, COL_GREEN);
            Pill(hdc, "REAR", panel.left + 14, y + 21, 62, 18, COL_ROSE);
        }
        else if (isFront)
        {
            Pill(hdc, "FRONT", panel.left + 14, y + 11, 62, 18, COL_GREEN);
        }
        else if (isRear)
        {
            Pill(hdc, "REAR", panel.left + 14, y + 11, 62, 18, COL_ROSE);
        }

        // arrow to the next box
        if (node->next != nullptr && i < maxShown - 1)
        {
            int ax = (left + right) / 2;
            Line(hdc, ax, y + boxHeight + 2, ax, y + boxHeight + gap - 2, COL_GRAY, 2);
            Line(hdc, ax - 4, y + boxHeight + gap - 7, ax, y + boxHeight + gap - 2, COL_GRAY, 2);
            Line(hdc, ax + 4, y + boxHeight + gap - 7, ax, y + boxHeight + gap - 2, COL_GRAY, 2);
        }
        y += boxHeight + gap;
    }

    if (count > maxShown)
    {
        char more[64];
        snprintf(more, sizeof(more), "+ %d more waiting...", count - maxShown);
        Label(hdc, more, left, panel.bottom - 24, right - left, 18, fSmall, COL_GRAY, DT_CENTER | DT_SINGLELINE);
    }
}

// =====================================================================
//  Binary Search Tree: nodes get their x from the inorder position
// =====================================================================
// One node of the tree, prepared for drawing
struct TreeNodeInfo
{
    int id;
    int depth;  // 0 = root
    int xIndex;  // position from left to right (inorder position)
    int parent;  // index of the parent node in the list, -1 for the root
};

static void CollectTree(BSTNode* node, int depth, int parent, TreeNodeInfo* list, int& count, int& xIndex)
{
    if (node == nullptr || count >= MAX_EVENTS)
    {
        return;
    }

    int me = count++;
    list[me].id = node->data.id;
    list[me].depth = depth;
    list[me].parent = parent;
    CollectTree(node->left, depth + 1, me, list, count, xIndex);  // left subtree first
    list[me].xIndex = xIndex++;  // then this node
    CollectTree(node->right, depth + 1, me, list, count, xIndex);  // then right subtree
}

static void DrawBstView(HDC hdc, RECT panel)
{
    TreeNodeInfo nodes[MAX_EVENTS];
    int count = 0;
    int xIndex = 0;
    CollectTree(events.getRoot(), 0, -1, nodes, count, xIndex);
    if (count == 0)
    {
        DrawEmptyText(hdc, panel, "No events yet");
        return;
    }

    int maxDepth = 0;
    for (int i = 0; i < count; i++)
    {
        if (nodes[i].depth > maxDepth)
        {
            maxDepth = nodes[i].depth;
        }
    }

    int left = panel.left + 26;
    int right = panel.right - 26;
    int top = panel.top + 64;
    int bottom = panel.bottom - 28;
    int levelGap = (maxDepth > 0) ? (bottom - top) / maxDepth : 0;
    if (levelGap > 62)
    {
        levelGap = 62;
    }

    int radius = 15;  // smaller circles when there are many events
    if (count > 1 && (right - left) / count < 2 * radius + 2)
    {
        radius = ((right - left) / count - 2) / 2;
    }
    if (radius < 6)
    {
        radius = 6;
    }

    int x[MAX_EVENTS];
    int y[MAX_EVENTS];
    for (int i = 0; i < count; i++)
    {
        x[i] = (count == 1) ? (left + right) / 2 : left + nodes[i].xIndex * (right - left) / (count - 1);
        y[i] = top + nodes[i].depth * levelGap;
    }

    // lines first, circles on top
    for (int i = 0; i < count; i++)
    {
        if (nodes[i].parent >= 0)
        {
            Line(hdc, x[nodes[i].parent], y[nodes[i].parent], x[i], y[i], COL_LINE, 2);
        }
    }

    for (int i = 0; i < count; i++)
    {
        bool found = (nodes[i].id == highlightId);
        Circle(hdc, x[i], y[i], radius + (found ? 2 : 0), found ? COL_AMBER : COL_PRIMARY, COL_WHITE);
        if (radius >= 11)
        {
            char number[16];
            snprintf(number, sizeof(number), "%d", nodes[i].id);
            Label(hdc, number, x[i] - 20, y[i] - 10, 40, 20, fTiny, COL_WHITE, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        }
    }

    char info[120];
    snprintf(info, sizeof(info), "%d events  |  height %d  |  left < root < right", count, maxDepth + 1);
    Label(hdc, info, panel.left + 10, panel.bottom - 22, panel.right - panel.left - 20, 16, fTiny, COL_GRAY, DT_CENTER | DT_SINGLELINE);
}

// =====================================================================
//  Hash table: one row per bucket, chained boxes
// =====================================================================
static void DrawHashView(HDC hdc, RECT panel)
{
    Facility items[MAX_FACILITIES];
    int bucketOf[MAX_FACILITIES];
    int total = facilities.copyToArray(items, bucketOf, MAX_FACILITIES);

    int rowHeight = (panel.bottom - panel.top - 54) / TABLE_SIZE;
    if (rowHeight > 26)
    {
        rowHeight = 26;
    }
    if (rowHeight < 13)
    {
        rowHeight = 13;
    }

    for (int bucket = 0; bucket < TABLE_SIZE; bucket++)
    {
        int y = panel.top + 44 + bucket * rowHeight;

        char name[16];
        snprintf(name, sizeof(name), "[%d]", bucket);
        Label(hdc, name, panel.left + 10, y, 34, rowHeight - 2, fTiny, COL_GRAY, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        Box(hdc, panel.left + 44, y + rowHeight - 2, panel.right - 10, y + rowHeight - 1, COL_BORDER);

        int x = panel.left + 46;
        int inBucket = 0;
        for (int i = 0; i < total; i++)
        {
            if (bucketOf[i] != bucket)
            {
                continue;
            }
            inBucket++;
            if (x + 54 > panel.right - 10)
            {
                Label(hdc, "...", x, y, 24, rowHeight - 2, fTiny, COL_GRAY, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
                break;
            }

            bool found = (items[i].id == highlightId);
            COLORREF color = found ? COL_AMBER : CategoryColor(items[i].category);
            RoundBox(hdc, x, y + 1, x + 52, y + rowHeight - 3, color, color, 8);
            char idText[16];
            snprintf(idText, sizeof(idText), "%d", items[i].id);
            Label(hdc, idText, x, y + 1, 52, rowHeight - 4, fTiny, COL_WHITE, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            x += 52;

            // small line to the next box of the same chain
            bool hasNext = false;
            for (int j = i + 1; j < total; j++)
            {
                if (bucketOf[j] == bucket)
                {
                    hasNext = true;
                    break;
                }
            }
            if (hasNext)
            {
                Line(hdc, x + 1, y + rowHeight / 2 - 1, x + 11, y + rowHeight / 2 - 1, COL_GRAY, 2);
                x += 12;
            }
        }
        if (inBucket == 0)
        {
            Label(hdc, "empty", x, y, 60, rowHeight - 2, fTiny, COL_LINE, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        }
    }
}

// =====================================================================
//  Recommendation card
// =====================================================================
static void DrawRecommendView(HDC hdc, RECT panel)
{
    Facility* f = (recoFacilityId >= 0) ? facilities.search(recoFacilityId) : nullptr;
    if (f == nullptr)
    {
        Label(hdc, "Click Study, Food, Medical, Sports or Administration\r\nto get a recommendation.",
              panel.left + 20, panel.top + 80, panel.right - panel.left - 40, 60, fNormal, COL_GRAY, DT_CENTER | DT_WORDBREAK);
        return;
    }

    COLORREF color = CategoryColor(f->category);
    int cardLeft = panel.left + 20;
    int cardRight = panel.right - 20;
    int cardTop = panel.top + 52;

    RoundBox(hdc, cardLeft, cardTop, cardRight, cardTop + 150, Mix(color, COL_WHITE, 88), color, 16);
    Circle(hdc, cardLeft + 44, cardTop + 44, 28, color, color);
    char letter[2] = { f->category[0], '\0' };
    Label(hdc, letter, cardLeft + 16, cardTop + 16, 56, 56, fTitle, COL_WHITE, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    Label(hdc, f->category, cardLeft + 84, cardTop + 18, cardRight - cardLeft - 94, 20, fBold, color, DT_LEFT | DT_SINGLELINE);
    Label(hdc, f->name, cardLeft + 84, cardTop + 40, cardRight - cardLeft - 94, 60, fTitle, COL_TEXT, DT_LEFT | DT_WORDBREAK | DT_END_ELLIPSIS);

    char line[160];
    snprintf(line, sizeof(line), "Location:  %s", f->location);
    Label(hdc, line, cardLeft + 16, cardTop + 104, cardRight - cardLeft - 32, 20, fNormal, COL_TEXT, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
    snprintf(line, sizeof(line), "Facility ID: %d   |   Hash bucket: %d", f->id, facilities.getBucketIndex(f->id));
    Label(hdc, line, cardLeft + 16, cardTop + 124, cardRight - cardLeft - 32, 20, fSmall, COL_GRAY, DT_LEFT | DT_SINGLELINE);

    Label(hdc, "Found using a hash table lookup.", cardLeft, cardTop + 162, cardRight - cardLeft, 20, fSmall, COL_GRAY, DT_CENTER | DT_SINGLELINE);
}

// Panel on the right side of the table + the picture of the current page
void PaintPageView(HDC hdc)
{
    CardFrame(hdc, vizRect.left, vizRect.top, vizRect.right, vizRect.bottom);
    Label(hdc, pages[currentPage].vizTitle, vizRect.left + 14, vizRect.top + 8, vizRect.right - vizRect.left - 28, 22,
          fBold, COL_TEXT, DT_LEFT | DT_SINGLELINE);
    Box(hdc, vizRect.left + 14, vizRect.top + 32, vizRect.left + 54, vizRect.top + 35, COL_PRIMARY);

    if (currentPage == PAGE_GRAPH)
    {
        DrawGraphView(hdc, vizRect);
    }
    else if (currentPage == PAGE_QUEUE)
    {
        DrawQueueView(hdc, vizRect);
    }
    else if (currentPage == PAGE_BST)
    {
        DrawBstView(hdc, vizRect);
    }
    else if (currentPage == PAGE_HASH)
    {
        DrawHashView(hdc, vizRect);
    }
    else if (currentPage == PAGE_RECO)
    {
        DrawRecommendView(hdc, vizRect);
    }
}

// =====================================================================
//  Dashboard
// =====================================================================
// A white panel with a title and a few text rows
static void DrawListPanel(HDC hdc, int left, int top, int right, int bottom, const char* title, COLORREF accent,
                          char rows[][140], int rowCount, const char* emptyText)
{
    CardFrame(hdc, left, top, right, bottom);
    Label(hdc, title, left + 18, top + 10, right - left - 36, 20, fBold, COL_TEXT, DT_LEFT | DT_SINGLELINE);
    Box(hdc, left + 18, top + 34, left + 54, top + 37, accent);

    if (rowCount == 0)
    {
        Label(hdc, emptyText, left + 18, top + 50, right - left - 36, 20, fNormal, COL_GRAY, DT_LEFT | DT_SINGLELINE);
        return;
    }
    int maxRows = (bottom - top - 54) / 24;
    for (int i = 0; i < rowCount && i < maxRows; i++)
    {
        int y = top + 48 + i * 24;
        Circle(hdc, left + 26, y + 11, 3, accent, accent);
        Label(hdc, rows[i], left + 38, y, right - left - 54, 22, fNormal, COL_TEXT,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }
}

void PaintDashboard(HDC hdc, int clientHeight, int contentLeft, int contentWidth)
{
    static const char* dayNames[7] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
    static const char* monthNames[12] = { "January", "February", "March", "April", "May", "June", "July",
                                          "August", "September", "October", "November", "December" };
    char number[16];

    // ---- welcome banner ----
    int bannerTop = 84;
    int bannerHeight = 80;
    Gradient(hdc, contentLeft, bannerTop, contentLeft + contentWidth, bannerTop + bannerHeight, COL_PRIMARY_DOWN, COL_SKY);

    SYSTEMTIME now;
    GetLocalTime(&now);
    const char* greeting;
    if (now.wHour < 12)
    {
        greeting = "Good morning!";
    }
    else if (now.wHour < 17)
    {
        greeting = "Good afternoon!";
    }
    else
    {
        greeting = "Good evening!";
    }

    char date[80];
    snprintf(date, sizeof(date), "%s, %d %s %d", dayNames[now.wDayOfWeek % 7], now.wDay,
             monthNames[(now.wMonth + 11) % 12], now.wYear);
    Label(hdc, greeting, contentLeft + 26, bannerTop + 10, contentWidth / 2, 30, fTitle, COL_WHITE, DT_LEFT | DT_SINGLELINE);
    Label(hdc, date, contentLeft + 26, bannerTop + 46, contentWidth / 2, 20, fNormal, COL_BANNER_TEXT, DT_LEFT | DT_SINGLELINE);

    snprintf(number, sizeof(number), "%d", processedCount);
    Label(hdc, number, contentLeft + contentWidth - 200, bannerTop + 8, 170, 40, fBig, COL_WHITE, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    Label(hdc, "Requests processed", contentLeft + contentWidth - 260, bannerTop + 50, 230, 20, fNormal, COL_BANNER_TEXT, DT_RIGHT | DT_SINGLELINE);

    // ---- four cards (each one also says which data structure stores the data) ----
    int values[4] = { campusGraph.getLocationCount(), facilities.getFacilityCount(), events.getEventCount(), requests.size() };
    const char* names[4] = { "Campus Locations", "Facilities", "Events", "Pending Requests" };
    const char* structures[4] = { "stored in a Graph", "stored in a Hash Table", "stored in a BST", "stored in a Queue" };
    const char* icons[4] = { "G", "H", "T", "Q" };  // Graph, Hash, Tree, Queue
    COLORREF colors[4] = { COL_SKY, COL_GREEN, COL_AMBER, COL_ROSE };

    int gap = 16;
    int cardWidth = (contentWidth - 3 * gap) / 4;
    int cardTop = 184;
    for (int i = 0; i < 4; i++)
    {
        int cx = contentLeft + i * (cardWidth + gap);
        CardFrame(hdc, cx, cardTop, cx + cardWidth, cardTop + 104);
        Box(hdc, cx + 1, cardTop + 1, cx + cardWidth - 1, cardTop + 6, colors[i]);
        Label(hdc, names[i], cx + 16, cardTop + 14, cardWidth - 28, 20, fNormal, COL_GRAY, DT_LEFT | DT_SINGLELINE);

        snprintf(number, sizeof(number), "%d", values[i]);
        Label(hdc, number, cx + 16, cardTop + 34, cardWidth - 80, 40, fBig, colors[i], DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        Label(hdc, structures[i], cx + 16, cardTop + 80, cardWidth - 28, 16, fTiny, COL_GRAY, DT_LEFT | DT_SINGLELINE);

        COLORREF tint = Mix(colors[i], COL_WHITE, 82);
        Circle(hdc, cx + cardWidth - 34, cardTop + 54, 18, tint, tint);
        Label(hdc, icons[i], cx + cardWidth - 52, cardTop + 36, 36, 36, fBold, colors[i], DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

    // ---- two panels: next requests, events ----
    int panelTop = 304;
    int panelBottom = clientHeight - 104;
    if (panelBottom < panelTop + 100)
    {
        panelBottom = panelTop + 100;
    }
    int half = (contentWidth - gap) / 2;

    char requestRows[4][140];
    int requestCount = 0;
    for (RequestNode* node = requests.getFront(); node != nullptr && requestCount < 4; node = node->next)
    {
        snprintf(requestRows[requestCount], sizeof(requestRows[requestCount]), "#%d  %s - %s",
                 node->data.id, node->data.student, node->data.text);
        requestCount++;
    }
    DrawListPanel(hdc, contentLeft, panelTop, contentLeft + half, panelBottom, "Next in the request queue", COL_ROSE,
                  requestRows, requestCount, "No pending requests");

    Event firstEvents[4];
    int eventCount = events.inorderToArray(firstEvents, 4);
    char eventRows[4][140];
    for (int i = 0; i < eventCount; i++)
    {
        snprintf(eventRows[i], sizeof(eventRows[i]), "%d  %s  (%s)", firstEvents[i].id, firstEvents[i].name, firstEvents[i].date);
    }
    DrawListPanel(hdc, contentLeft + half + gap, panelTop, contentLeft + contentWidth, panelBottom, "Events (lowest ID first)", COL_AMBER,
                  eventRows, eventCount, "No events yet");

    Label(hdc, "Quick access", contentLeft, clientHeight - 92, contentWidth, 20, fBold, COL_TEXT, DT_LEFT | DT_SINGLELINE);
}
