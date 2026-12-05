# University Campus Assistant (64-bit)

A beginner-friendly C++ desktop application (native Win32 API, no external libraries)
for a Data Structures course project. The project is **x64 only** (64-bit).

## Folder layout (standard Visual Studio layout)
``
University Campus Assistant/                       <- solution folder
  University Campus Assistant.sln                  <- open this file
  README.md
  University Campus Assistant/                     <- project folder
    University Campus Assistant.vcxproj
    University Campus Assistant.vcxproj.filters    <- groups the files in Solution Explorer (Data Structures / GUI)
    University Campus Assistant.vcxproj.user
    *.cpp, *.h                                   <- all source files
```
`University Campus Assistant.vcxproj.filters` and `.user` are already included, so Visual Studio does not have to create or change any
project file. When you press F5, Visual Studio only adds its own build output (`x64\Debug\` folders) and the hidden `.vs` folder.

## How to run
1. Install Visual Studio 2022 with the **Desktop development with C++** workload (this is Visual Studio, not VS Code).
2. Extract the zip and open `University Campus Assistant.sln`.
3. The toolbar shows **Debug | x64** - keep it.
4. Press **F5**.

If Visual Studio offers to retarget the Windows SDK or platform toolset, accept the default.
The title bar and the sidebar show "64-bit" / "x64" so you can see that the 64-bit build is running.

## Which data structure is used where

| Section | Data structure | Object (AppData.cpp) | File | Main operations (time) |
|---|---|---|---|---|
| Campus Navigation | **Graph** (adjacency list) | `campusGraph` | `Graph.cpp` | add O(1), BFS / DFS O(V+E) |
| BFS / Find Route | **Queue** (`IntQueue`) | used inside `Graph::breadthFirstSearch` | `Queue.cpp` | enqueue / dequeue O(1) |
| Student Requests | **Queue** (linked list, FIFO) | `requests` | `Queue.cpp` | enqueue / dequeue O(1) |
| Campus Events | **Binary Search Tree** | `events` | `BST.cpp` | insert / search / delete O(h), inorder O(n) |
| Campus Facilities | **Hash Table** (chaining) | `facilities` | `HashTable.cpp` | O(1) average |
| Recommendations | **Hash Table** + if / else | `facilities` | `Actions.cpp` | lookup O(1) average |

The same table is inside the program: click **Data Structures** in the sidebar, then click a row to read how it works.
In `Actions.cpp`, comments that start with `GRAPH:`, `QUEUE:`, `BST:` or `HASH:` mark the exact line where a data structure is used.
No STL containers are used for these structures.

## Files

**Data structures (the part that is graded)**

| File | Content |
|---|---|
| `Graph.h/.cpp` | Graph, BFS, DFS, shortest route |
| `Queue.h/.cpp` | `IntQueue` (for BFS) and `RequestQueue` (student requests) |
| `BST.h/.cpp` | Binary Search Tree of events |
| `HashTable.h/.cpp` | Hash table of facilities |

**Window and drawing (only needed to show the data structures)**

| File | Job |
|---|---|
| `main.cpp` | Window, buttons, input fields, table, page texts |
| `Actions.cpp` | What every button does (calls the data structures) |
| `Views.cpp` | Pictures: dashboard, graph map, queue, tree, hash table, recommendation card |
| `Draw.h/.cpp` | Colour theme (all colours in one place), fonts, DPI scaling, drawing helpers |
| `AppData.h/.cpp` | The four data-structure objects and the sample data |
| `Gui.h`, `Utils.h` | Shared declarations and small text helpers |

## Using the application
Every page has input fields, buttons, a table (left) and a live picture of the data structure (right).
A coloured tag in the page header tells which data structure the page uses.
**Enter** runs the main button, **Tab** moves between fields, clicking a table row copies it into the fields,
and buttons light up when the mouse is over them.

- **Campus Navigation:** Add Location / Add Connection, BFS, DFS, Find Route (shortest route).
- **Student Requests:** *Add Request* = enqueue at the rear, *Process Next Request* = dequeue from the front.
- **Campus Events:** Insert / Search (shows the number of comparisons) / Update / Delete. The table is the inorder traversal.
- **Campus Facilities:** Add / Search / Update / Delete and *Display Hash Table* (bucket = ID mod 11).
- **Recommendations:** an if/else chooses a preferred facility ID and it is looked up in the hash table.
- **Data Structures:** overview of the table above, with an explanation for every row.

## Code style
- One statement per line; every `if`, `else`, `for` and `while` has its own brackets `{ }`.
- `nullptr` is used instead of `NULL`.
- Names say what happens: `breadthFirstSearch`, `findShortestRoute`, `insertIntoSubtree`, `deleteFromSubtree`,
  `getBucketIndex`, `copyToArray`, `IsValidDate`, `ReadPositiveInt`, ...
- Comments are short and only explain the idea, not every line.

## Display quality
The program is DPI-aware, so text and shapes stay sharp on 125% / 150% screens.

## Sample data
8 locations, 8 facilities (IDs 101 and 112 share a bucket to show chaining), 6 events, 4 pending requests.
