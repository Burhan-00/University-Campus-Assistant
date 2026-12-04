// Actions.cpp - what happens when a button is clicked.
// Every button calls one small function that uses one of the data structures.
//
// WHICH DATA STRUCTURE IS USED WHERE
//   Campus Navigation -> GRAPH (adjacency list)   object: campusGraph   file: Graph.cpp
//                        (BFS and Find Route use a QUEUE: IntQueue in Queue.cpp)
//   Student Requests  -> QUEUE (linked list)      object: requests      file: Queue.cpp
//   Campus Events     -> BINARY SEARCH TREE       object: events        file: BST.cpp
//   Campus Facilities -> HASH TABLE (chaining)    object: facilities    file: HashTable.cpp
//   Recommendations   -> if / else + HASH TABLE lookup
// Comments that start with "GRAPH:", "QUEUE:", "BST:" or "HASH:" mark the exact line where a data structure is used.

#include "Gui.h"
#include "AppData.h"
#include "Utils.h"
#include <stdio.h>
#include <string.h>

typedef char Inputs[4][128];  // text of the four input fields

static bool Confirm(const char* question)
{
    return MessageBox(hMain, question, "Please confirm", MB_YESNO | MB_ICONQUESTION) == IDYES;
}

// Reads a positive ID from text; shows an error message if it is not valid
static bool ReadId(const char* text, const char* what, int& id)
{
    if (ReadPositiveInt(text, id))
    {
        return true;
    }
    char msg[100];
    snprintf(msg, sizeof(msg), "%s must be a positive whole number.", what);
    SetOutput(msg, MSG_ERR);
    return false;
}

// Select the row of an event / facility in the table and highlight it in the picture
static void ShowRow(int column, int id)
{
    highlightId = id;
    RefreshList();
    char key[16];
    snprintf(key, sizeof(key), "%d", id);
    SelectRow(column, key);
}

// =====================================================================
//  Campus Navigation  -  Graph
// =====================================================================
static void GraphAddLocation(const char* name)
{
    if (name[0] == '\0')
    {
        SetOutput("Please type a location name first.", MSG_ERR);
        return;
    }

    int result = campusGraph.addLocation(name);  // GRAPH: add a vertex
    if (result == -1)
    {
        SetOutput("The graph is full (maximum 30 locations).", MSG_ERR);
    }
    else if (result == -2)
    {
        SetOutput("That location already exists.", MSG_ERR);
    }
    else
    {
        char msg[200];
        snprintf(msg, sizeof(msg), "Location \"%s\" added with ID %d.", name, result);
        SetOutput(msg, MSG_OK);
        ClearFields();
    }
}

static void GraphAddConnection(const char* from, const char* to)
{
    int a = campusGraph.findLocation(from);
    int b = campusGraph.findLocation(to);
    if (a < 0 || b < 0)
    {
        SetOutput("Both locations must exist.\r\nType (or click) the first one in the first field and the second one in the second field.", MSG_ERR);
        return;
    }
    if (!campusGraph.addConnection(a, b))  // GRAPH: add an edge (both directions)
    {
        SetOutput("Cannot connect: the locations are the same or already connected.", MSG_ERR);
        return;
    }
    char msg[200];
    snprintf(msg, sizeof(msg), "Connected %s <-> %s.", campusGraph.getLocationName(a), campusGraph.getLocationName(b));
    SetOutput(msg, MSG_OK);
    ClearFields();
}

// BFS (useBfs = true) or DFS from the given location
static void GraphTraverse(bool useBfs, const char* startName)
{
    if (campusGraph.getLocationCount() == 0)
    {
        SetOutput("The graph is empty.", MSG_ERR);
        return;
    }

    int start = 0;  // default: first location
    if (startName[0] != '\0')
    {
        start = campusGraph.findLocation(startName);
        if (start < 0)
        {
            SetOutput("Start location not found.", MSG_ERR);
            return;
        }
    }

    char path[1100];
    if (useBfs)
    {
        campusGraph.breadthFirstSearch(start, path, sizeof(path));  // GRAPH + QUEUE: breadth-first search
    }
    else
    {
        campusGraph.depthFirstSearch(start, path, sizeof(path));  // GRAPH: depth-first search (recursion)
    }

    char msg[1300];
    snprintf(msg, sizeof(msg), "%s starting from %s:\r\n%s",
             useBfs ? "BFS (breadth-first)" : "DFS (depth-first)", campusGraph.getLocationName(start), path);
    SetOutput(msg, MSG_OK);
}

// Shortest route = BFS that remembers parents
static void GraphFindRoute(const char* from, const char* to)
{
    int a = campusGraph.findLocation(from);
    int b = campusGraph.findLocation(to);
    if (a < 0 || b < 0)
    {
        SetOutput("Enter the starting location in the first field and the destination in the second field.", MSG_ERR);
        return;
    }

    char path[1100];
    int steps = campusGraph.findShortestRoute(a, b, path, sizeof(path));  // GRAPH + QUEUE: BFS with parents
    if (steps < 0)
    {
        SetOutput("No route exists between these two locations.", MSG_ERR);
    }
    else if (steps == 0)
    {
        SetOutput("You are already at that location.", MSG_INFO);
    }
    else
    {
        routeMode = true;
        char msg[1300];
        snprintf(msg, sizeof(msg), "Shortest route (%d step%s):\r\n%s", steps, steps == 1 ? "" : "s", path);
        SetOutput(msg, MSG_OK);
    }
}

static void ActionGraph(int button, Inputs fields)
{
    campusGraph.clearVisitedOrder();
    routeMode = false;

    if (button == 0)
    {
        GraphAddLocation(fields[0]);
    }
    else if (button == 1)
    {
        GraphAddConnection(fields[0], fields[1]);
    }
    else if (button == 2)
    {
        GraphTraverse(true, fields[0]);
    }
    else if (button == 3)
    {
        GraphTraverse(false, fields[0]);
    }
    else
    {
        GraphFindRoute(fields[0], fields[1]);
    }
    RefreshList();
}

// =====================================================================
//  Student Requests  -  Queue (FIFO)
// =====================================================================
void AppendQueueStatus(char* message, int size)
{
    char text[400];
    RequestNode* front = requests.getFront();
    RequestNode* rear = requests.getRear();

    if (front == nullptr)
    {
        snprintf(text, sizeof(text), "\r\nQueue is empty (Front: none, Rear: none).  Processed so far: %d", processedCount);
    }
    else
    {
        snprintf(text, sizeof(text), "\r\nPending: %d  |  Front: #%d (%s)  |  Rear: #%d (%s)  |  Processed so far: %d",
                 requests.size(), front->data.id, front->data.student, rear->data.id, rear->data.student, processedCount);
    }
    strncat(message, text, size - strlen(message) - 1);
}

static void QueueAdd(const char* student, const char* text)
{
    if (student[0] == '\0' || text[0] == '\0')
    {
        SetOutput("Please enter the student name and the request description.", MSG_ERR);
        return;
    }
    AddRequestData(student, text);  // QUEUE: enqueue at the rear

    char msg[600];
    snprintf(msg, sizeof(msg), "Request #%d added to the rear of the queue.", nextRequestId - 1);
    AppendQueueStatus(msg, sizeof(msg));
    SetOutput(msg, MSG_OK);
    ClearFields();
}

static void QueueProcessNext()
{
    char msg[600];
    Request r;
    int kind = MSG_OK;

    if (requests.dequeue(r))  // QUEUE: dequeue from the front
    {
        processedCount++;
        snprintf(msg, sizeof(msg), "Processed request #%d from %s: %s", r.id, r.student, r.text);
    }
    else
    {
        snprintf(msg, sizeof(msg), "There are no pending requests.");
        kind = MSG_ERR;
    }
    AppendQueueStatus(msg, sizeof(msg));
    SetOutput(msg, kind);
}

static void ActionQueue(int button, Inputs fields)
{
    if (button == 0)
    {
        QueueAdd(fields[0], fields[1]);
    }
    else
    {
        QueueProcessNext();
    }
    RefreshList();
}

// =====================================================================
//  Campus Events  -  Binary Search Tree (key = Event ID)
// =====================================================================
static void BstInsert(Inputs fields)
{
    int id;
    if (!ReadId(fields[0], "Event ID", id))
    {
        return;
    }
    if (fields[1][0] == '\0')
    {
        SetOutput("Please enter an event name.", MSG_ERR);
        return;
    }
    if (events.search(id) != nullptr)  // BST: search by key
    {
        SetOutput("An event with this ID already exists. Use Update Event to change it.", MSG_ERR);
        return;
    }

    Event e;
    e.id = id;
    CopyText(e.name, fields[1], 40);
    CopyText(e.date, fields[2][0] ? fields[2] : "TBA", 20);
    CopyText(e.venue, fields[3][0] ? fields[3] : "TBA", 40);
    if (!events.insert(e))  // BST: insert
    {
        SetOutput("The event list is full.", MSG_ERR);
        return;
    }

    char msg[200];
    snprintf(msg, sizeof(msg), "Event %d (%s) inserted into the BST.", id, e.name);
    SetOutput(msg, MSG_OK);
    ClearFields();
    ShowRow(0, id);
}

static void BstSearch(Inputs fields)
{
    int id;
    if (!ReadId(fields[0], "Event ID", id))
    {
        return;
    }

    int steps = 0;
    Event* e = events.search(id, &steps);  // BST: search (steps = comparisons)
    char msg[300];
    if (e != nullptr)
    {
        snprintf(msg, sizeof(msg), "Found after %d comparison%s: ID %d | %s | %s | %s",
                 steps, steps == 1 ? "" : "s", e->id, e->name, e->date, e->venue);
        SetOutput(msg, MSG_OK);
        ShowRow(0, id);
    }
    else
    {
        snprintf(msg, sizeof(msg), "No event with ID %d was found (%d comparisons).", id, steps);
        SetOutput(msg, MSG_ERR);
        highlightId = -1;
    }
}

static void BstUpdate(Inputs fields)
{
    int id;
    if (!ReadId(fields[0], "Event ID", id))
    {
        return;
    }

    Event* e = events.search(id);  // BST: search by key
    if (e == nullptr)
    {
        SetOutput("No event with this ID was found.", MSG_ERR);
        return;
    }
    if (fields[1][0] == '\0' && fields[2][0] == '\0' && fields[3][0] == '\0')
    {
        SetOutput("Type the new name, date or venue you want to change.", MSG_ERR);
        return;
    }
    if (fields[1][0])
    {
        CopyText(e->name, fields[1], 40);
    }
    if (fields[2][0])
    {
        CopyText(e->date, fields[2], 20);
    }
    if (fields[3][0])
    {
        CopyText(e->venue, fields[3], 40);
    }

    char msg[100];
    snprintf(msg, sizeof(msg), "Event %d updated.", id);
    SetOutput(msg, MSG_OK);
    ShowRow(0, id);
}

static void BstDelete(Inputs fields)
{
    int id;
    if (!ReadId(fields[0], "Event ID", id))
    {
        return;
    }

    Event* e = events.search(id);  // BST: search by key
    char msg[200];
    if (e == nullptr)
    {
        snprintf(msg, sizeof(msg), "No event with ID %d was found.", id);
        SetOutput(msg, MSG_ERR);
        return;
    }
    snprintf(msg, sizeof(msg), "Delete event %d (%s)?", id, e->name);
    if (!Confirm(msg))
    {
        return;
    }

    events.remove(id);  // BST: delete
    highlightId = -1;
    snprintf(msg, sizeof(msg), "Event %d deleted from the BST.", id);
    SetOutput(msg, MSG_OK);
    ClearFields();
}

static void BstShowAll()
{
    highlightId = -1;
    char msg[200];
    snprintf(msg, sizeof(msg), "%d event(s) shown using inorder traversal (smallest Event ID first).", events.getEventCount());
    SetOutput(msg, MSG_INFO);
}

static void ActionBst(int button, Inputs fields)
{
    if (button == 4)
    {
        BstShowAll();
        RefreshList();
        return;
    }

    if ((button == 0 || button == 2) && fields[2][0] != '\0' && !IsValidDate(fields[2]))
    {
        SetOutput("Date must look like 2026-12-31 (YYYY-MM-DD).", MSG_ERR);
        return;
    }

    if (button == 0)
    {
        BstInsert(fields);
    }
    else if (button == 1)
    {
        BstSearch(fields);
    }
    else if (button == 2)
    {
        BstUpdate(fields);
    }
    else
    {
        BstDelete(fields);
    }
    RefreshList();
}

// =====================================================================
//  Campus Facilities  -  Hash Table (key = Facility ID)
// =====================================================================
static void HashAdd(Inputs fields)
{
    int id;
    if (!ReadId(fields[0], "Facility ID", id))
    {
        return;
    }
    if (fields[1][0] == '\0')
    {
        SetOutput("Please enter a facility name.", MSG_ERR);
        return;
    }

    const char* category = FindCategoryName(fields[2]);
    if (category == nullptr)
    {
        SetOutput("Category must be one of: Study, Food, Medical, Sports, Administration.", MSG_ERR);
        return;
    }
    if (facilities.search(id) != nullptr)  // HASH: search by key
    {
        SetOutput("A facility with this ID already exists. Use Update Facility to change it.", MSG_ERR);
        return;
    }

    Facility f;
    f.id = id;
    CopyText(f.name, fields[1], 40);
    CopyText(f.category, category, 20);
    CopyText(f.location, fields[3][0] ? fields[3] : "Campus", 40);
    if (!facilities.insert(f))  // HASH: insert (into a bucket)
    {
        SetOutput("The facility table is full.", MSG_ERR);
        return;
    }

    char msg[200];
    snprintf(msg, sizeof(msg), "Facility %d (%s) added to bucket %d.", id, f.name, facilities.getBucketIndex(id));
    SetOutput(msg, MSG_OK);
    ClearFields();
    ShowRow(1, id);
}

static void HashSearch(Inputs fields)
{
    int id;
    if (!ReadId(fields[0], "Facility ID", id))
    {
        return;
    }

    Facility* f = facilities.search(id);  // HASH: search by key
    char msg[300];
    if (f != nullptr)
    {
        snprintf(msg, sizeof(msg), "Found in bucket %d: ID %d | %s | %s | %s",
                 facilities.getBucketIndex(id), f->id, f->name, f->category, f->location);
        SetOutput(msg, MSG_OK);
        ShowRow(1, id);
    }
    else
    {
        snprintf(msg, sizeof(msg), "No facility with ID %d was found (checked bucket %d).", id, facilities.getBucketIndex(id));
        SetOutput(msg, MSG_ERR);
        highlightId = -1;
    }
}

static void HashUpdate(Inputs fields)
{
    int id;
    if (!ReadId(fields[0], "Facility ID", id))
    {
        return;
    }

    Facility* f = facilities.search(id);  // HASH: search by key
    if (f == nullptr)
    {
        SetOutput("No facility with this ID was found.", MSG_ERR);
        return;
    }

    const char* category = nullptr;
    if (fields[2][0] != '\0')
    {
        category = FindCategoryName(fields[2]);
        if (category == nullptr)
        {
            SetOutput("Category must be one of: Study, Food, Medical, Sports, Administration.", MSG_ERR);
            return;
        }
    }
    if (fields[1][0] == '\0' && category == nullptr && fields[3][0] == '\0')
    {
        SetOutput("Type the new name, category or location you want to change.", MSG_ERR);
        return;
    }
    if (fields[1][0])
    {
        CopyText(f->name, fields[1], 40);
    }
    if (category)
    {
        CopyText(f->category, category, 20);
    }
    if (fields[3][0])
    {
        CopyText(f->location, fields[3], 40);
    }

    char msg[100];
    snprintf(msg, sizeof(msg), "Facility %d updated.", id);
    SetOutput(msg, MSG_OK);
    ShowRow(1, id);
}

static void HashDelete(Inputs fields)
{
    int id;
    if (!ReadId(fields[0], "Facility ID", id))
    {
        return;
    }

    Facility* f = facilities.search(id);  // HASH: search by key
    char msg[200];
    if (f == nullptr)
    {
        snprintf(msg, sizeof(msg), "No facility with ID %d was found.", id);
        SetOutput(msg, MSG_ERR);
        return;
    }
    snprintf(msg, sizeof(msg), "Delete facility %d (%s)?", id, f->name);
    if (!Confirm(msg))
    {
        return;
    }

    facilities.remove(id);  // HASH: delete
    highlightId = -1;
    snprintf(msg, sizeof(msg), "Facility %d deleted from the hash table.", id);
    SetOutput(msg, MSG_OK);
    ClearFields();
}

// Shows every bucket with its chain, and a few statistics
static void HashDisplay()
{
    char diagram[2500];
    facilities.writeBucketDiagram(diagram, sizeof(diagram));

    Facility items[MAX_FACILITIES];
    int bucketOf[MAX_FACILITIES];
    int total = facilities.copyToArray(items, bucketOf, MAX_FACILITIES);

    int chainLength[TABLE_SIZE];
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        chainLength[i] = 0;
    }
    for (int i = 0; i < total; i++)
    {
        chainLength[bucketOf[i]]++;
    }

    int used = 0;
    int longest = 0;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        if (chainLength[i] > 0)
        {
            used++;
        }
        if (chainLength[i] > longest)
        {
            longest = chainLength[i];
        }
    }

    char text[2800];
    snprintf(text, sizeof(text), "%s\r\n\r\nItems: %d | Buckets used: %d/%d | Longest chain: %d | Load factor: %.2f",
             diagram, total, used, TABLE_SIZE, longest, (double)total / TABLE_SIZE);
    highlightId = -1;
    SetOutput(text, MSG_INFO);
}

static void ActionHash(int button, Inputs fields)
{
    if (button == 4)
    {
        HashDisplay();
        RefreshList();
        return;
    }

    if (button == 0)
    {
        HashAdd(fields);
    }
    else if (button == 1)
    {
        HashSearch(fields);
    }
    else if (button == 2)
    {
        HashUpdate(fields);
    }
    else
    {
        HashDelete(fields);
    }
    RefreshList();
}

// =====================================================================
//  Recommendations  -  simple if / else + hash table lookup
// =====================================================================
static void ActionRecommend(int button)
{
    const char* category = CATEGORIES[button];

    // 1) choose a preferred facility ID with if / else
    int preferredId;
    if (button == 0)
    {
        preferredId = 101;  // Study
    }
    else if (button == 1)
    {
        preferredId = 102;  // Food
    }
    else if (button == 2)
    {
        preferredId = 103;  // Medical
    }
    else if (button == 3)
    {
        preferredId = 104;  // Sports
    }
    else
    {
        preferredId = 105;  // Administration
    }

    // 2) look it up in the hash table; if it was deleted, take any facility of that category
    Facility* best = facilities.search(preferredId);  // HASH: lookup by key
    if (best == nullptr || strcmp(best->category, category) != 0)
    {
        best = facilities.findByCategory(category);
    }

    ListView_DeleteAllItems(hList);
    char msg[500];
    if (best == nullptr)
    {
        recoFacilityId = -1;
        snprintf(msg, sizeof(msg), "No %s facility is available right now.", category);
        SetOutput(msg, MSG_ERR);
        RepaintAll();
        return;
    }
    recoFacilityId = best->id;

    // 3) table: best match first, then the other facilities of the same category
    char idText[32];
    snprintf(idText, sizeof(idText), "%d", best->id);
    AddRow(idText, best->name, best->category, best->location);

    Facility items[MAX_FACILITIES];
    int bucketOf[MAX_FACILITIES];
    int total = facilities.copyToArray(items, bucketOf, MAX_FACILITIES);
    int others = 0;
    for (int i = 0; i < total; i++)
    {
        if (items[i].id != best->id && strcmp(items[i].category, category) == 0)
        {
            snprintf(idText, sizeof(idText), "%d", items[i].id);
            AddRow(idText, items[i].name, items[i].category, items[i].location);
            others++;
        }
    }
    snprintf(msg, sizeof(msg), "For \"%s\" we recommend: %s\r\nLocation: %s (Facility ID %d). Other %s options: %d",
             category, best->name, best->location, best->id, category, others);
    SetOutput(msg, MSG_OK);
    RepaintAll();
}

// =====================================================================
//  Entry points used by main.cpp
// =====================================================================
void OnAction(int button)
{
    if (currentPage == PAGE_DASH)
    {
        SwitchPage(button + 1);  // quick-access buttons
        return;
    }
    if (currentPage == PAGE_RECO)
    {
        ActionRecommend(button);
        return;
    }

    Inputs fields;
    for (int i = 0; i < 4; i++)
    {
        GetField(i, fields[i], sizeof(fields[i]));
    }

    if (currentPage == PAGE_GRAPH)
    {
        ActionGraph(button, fields);
    }
    else if (currentPage == PAGE_QUEUE)
    {
        ActionQueue(button, fields);
    }
    else if (currentPage == PAGE_BST)
    {
        ActionBst(button, fields);
    }
    else if (currentPage == PAGE_HASH)
    {
        ActionHash(button, fields);
    }
}

// Enter key: the first button, but on the graph page two names mean "Add Connection"
int PrimaryAction()
{
    if (currentPage == PAGE_GRAPH)
    {
        char second[128];
        GetField(1, second, sizeof(second));
        return second[0] ? 1 : 0;
    }
    return 0;
}

// Clicking a table row copies its values into the input fields
void OnRowSelected(int row)
{
    if (ignoreSelect || row < 0)
    {
        return;
    }

    if (currentPage == PAGE_GUIDE)  // Data Structures page: explain the clicked row
    {
        if (row < GUIDE_COUNT)
        {
            SetOutput(guideRows[row].note, MSG_INFO);
        }
        return;
    }

    char cell[5][128];
    for (int i = 0; i < 5; i++)
    {
        cell[i][0] = '\0';
    }
    for (int i = 0; i < pages[currentPage].colCount && i < 5; i++)
    {
        ListView_GetItemText(hList, row, i, cell[i], sizeof(cell[i]));
    }

    int id;
    if (currentPage == PAGE_GRAPH)
    {
        // 1st click -> first field, 2nd click -> second field, 3rd click starts again
        char first[128];
        char second[128];
        GetField(0, first, sizeof(first));
        GetField(1, second, sizeof(second));
        if (first[0] == '\0')
        {
            SetWindowText(hEdit[0], cell[1]);
        }
        else if (second[0] == '\0' && !IsSameText(first, cell[1]))
        {
            SetWindowText(hEdit[1], cell[1]);
        }
        else
        {
            SetWindowText(hEdit[0], cell[1]);
            SetWindowText(hEdit[1], "");
        }
    }
    else if (currentPage == PAGE_BST)
    {
        for (int i = 0; i < 4; i++)
        {
            SetWindowText(hEdit[i], cell[i]);
        }
        highlightId = ReadPositiveInt(cell[0], id) ? id : -1;
        RepaintRect(vizRect);
    }
    else if (currentPage == PAGE_HASH)
    {
        for (int i = 0; i < 4; i++)
        {
            SetWindowText(hEdit[i], cell[i + 1]);  // column 0 is the bucket
        }
        highlightId = ReadPositiveInt(cell[1], id) ? id : -1;
        RepaintRect(vizRect);
    }
}
