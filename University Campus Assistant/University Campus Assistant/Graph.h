// =====================================================================
//  DATA STRUCTURE: GRAPH  (adjacency list)
//  Used for   : campus locations (vertices) and the paths between them (edges)
//  Idea       : every location keeps a linked list of the locations next to it
//  Algorithms : BFS (uses a Queue), DFS (recursion), shortest route (BFS)
//  Time       : add location O(1), add connection O(degree), BFS / DFS O(V + E)
// =====================================================================

#ifndef GRAPH_H
#define GRAPH_H

const int MAX_LOCATIONS = 30;
const int LOCATION_NAME_SIZE = 40;

// One neighbour in the linked list of a location
struct EdgeNode
{
    int toLocation;     // index of the neighbouring location
    EdgeNode* next;
};

class Graph
{
private:
    char locationNames[MAX_LOCATIONS][LOCATION_NAME_SIZE];
    EdgeNode* neighbours[MAX_LOCATIONS];    // first neighbour of every location
    int locationCount;

    // Locations of the last BFS / DFS / route, in visiting order (the GUI highlights them)
    int visitOrder[MAX_LOCATIONS];
    int visitOrderCount;

    void appendNeighbour(int location, int neighbour);
    void depthFirstVisit(int location, bool visited[], char* resultText, int resultSize);

public:
    Graph();
    ~Graph();

    // ----- building the graph -----
    int addLocation(const char* name);                      // new index, -1 = graph full, -2 = name exists
    bool addConnection(int locationA, int locationB);       // two-way path

    // ----- looking things up -----
    int findLocation(const char* name) const;               // -1 if not found
    bool hasConnection(int locationA, int locationB) const;
    int getLocationCount() const;
    const char* getLocationName(int location) const;
    void getConnectionsText(int location, char* resultText, int resultSize) const;

    // ----- algorithms (resultText gets "A -> B -> C") -----
    void breadthFirstSearch(int startLocation, char* resultText, int resultSize);
    void depthFirstSearch(int startLocation, char* resultText, int resultSize);
    int findShortestRoute(int fromLocation, int toLocation, char* resultText, int resultSize);  // steps, -1 = no route

    // ----- order of the last traversal / route -----
    int getVisitedCount() const;
    int getVisitedLocation(int position) const;
    void clearVisitedOrder();
};

#endif
