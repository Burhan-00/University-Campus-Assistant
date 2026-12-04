#include "Graph.h"
#include "Queue.h"
#include <string.h>




static void appendToText(char* resultText, int resultSize, const char* textToAdd)
{
    int length = (int)strlen(resultText);
    int i = 0;

    while (textToAdd[i] != '\0' && length + i < resultSize - 1)
    {
        resultText[length + i] = textToAdd[i];
        i++;
    }
    resultText[length + i] = '\0';
}


static void appendToPath(char* path, int pathSize, const char* locationName)
{
    if (path[0] != '\0')
    {
        appendToText(path, pathSize, " -> ");
    }
    appendToText(path, pathSize, locationName);
}

static bool isSameName(const char* first, const char* second)
{
    while (*first != '\0' && *second != '\0')
    {
        char a = *first;
        char b = *second;

        if (a >= 'A' && a <= 'Z')
        {
            a = (char)(a + 32);
        }
        if (b >= 'A' && b <= 'Z')
        {
            b = (char)(b + 32);
        }
        if (a != b)
        {
            return false;
        }

        first++;
        second++;
    }

    return *first == *second;
}


Graph::Graph()
{
    locationCount = 0;
    visitOrderCount = 0;

    for (int i = 0; i < MAX_LOCATIONS; i++)
    {
        neighbours[i] = nullptr;
        locationNames[i][0] = '\0';
    }
}

Graph::~Graph()
{
    for (int location = 0; location < MAX_LOCATIONS; location++)
    {
        EdgeNode* edge = neighbours[location];

        while (edge != nullptr)
        {
            EdgeNode* nextEdge = edge->next;
            delete edge;
            edge = nextEdge;
        }
    }
}


int Graph::addLocation(const char* name)
{
    if (locationCount >= MAX_LOCATIONS)
    {
        return -1;
    }
    if (findLocation(name) >= 0)
    {
        return -2;
    }

    strncpy(locationNames[locationCount], name, LOCATION_NAME_SIZE - 1);
    locationNames[locationCount][LOCATION_NAME_SIZE - 1] = '\0';
    neighbours[locationCount] = nullptr;
    locationCount++;

    return locationCount - 1;
}

void Graph::appendNeighbour(int location, int neighbour)
{
    EdgeNode* newEdge = new EdgeNode;
    newEdge->toLocation = neighbour;
    newEdge->next = nullptr;

    if (neighbours[location] == nullptr)
    {
        neighbours[location] = newEdge;
        return;
    }

    EdgeNode* lastEdge = neighbours[location];
    while (lastEdge->next != nullptr)
    {
        lastEdge = lastEdge->next;
    }
    lastEdge->next = newEdge;
}

bool Graph::addConnection(int locationA, int locationB)
{
    bool bothExist = locationA >= 0 && locationB >= 0 &&
                     locationA < locationCount && locationB < locationCount;

    if (!bothExist)
    {
        return false;
    }
    if (locationA == locationB)
    {
        return false;
    }
    if (hasConnection(locationA, locationB))
    {
        return false;
    }

  
    appendNeighbour(locationA, locationB);
    appendNeighbour(locationB, locationA);
    return true;
}



int Graph::findLocation(const char* name) const
{
    for (int location = 0; location < locationCount; location++)
    {
        if (isSameName(locationNames[location], name))
        {
            return location;
        }
    }

    return -1;
}

bool Graph::hasConnection(int locationA, int locationB) const
{
    bool bothExist = locationA >= 0 && locationB >= 0 &&
                     locationA < locationCount && locationB < locationCount;

    if (!bothExist)
    {
        return false;
    }

    for (EdgeNode* edge = neighbours[locationA]; edge != nullptr; edge = edge->next)
    {
        if (edge->toLocation == locationB)
        {
            return true;
        }
    }

    return false;
}

int Graph::getLocationCount() const
{
    return locationCount;
}

const char* Graph::getLocationName(int location) const
{
    return locationNames[location];
}


void Graph::getConnectionsText(int location, char* resultText, int resultSize) const
{
    resultText[0] = '\0';

    for (EdgeNode* edge = neighbours[location]; edge != nullptr; edge = edge->next)
    {
        if (resultText[0] != '\0')
        {
            appendToText(resultText, resultSize, ", ");
        }
        appendToText(resultText, resultSize, locationNames[edge->toLocation]);
    }

    if (resultText[0] == '\0')
    {
        appendToText(resultText, resultSize, "(no connections)");
    }
}


void Graph::breadthFirstSearch(int startLocation, char* resultText, int resultSize)
{
    resultText[0] = '\0';
    visitOrderCount = 0;

    if (startLocation < 0 || startLocation >= locationCount)
    {
        return;
    }

    bool visited[MAX_LOCATIONS];
    for (int i = 0; i < MAX_LOCATIONS; i++)
    {
        visited[i] = false;
    }

    IntQueue waiting;
    waiting.enqueue(startLocation);
    visited[startLocation] = true;

    while (!waiting.isEmpty())
    {
        int current = waiting.dequeue();

        visitOrder[visitOrderCount] = current;
        visitOrderCount++;
        appendToPath(resultText, resultSize, locationNames[current]);

       
        for (EdgeNode* edge = neighbours[current]; edge != nullptr; edge = edge->next)
        {
            int neighbour = edge->toLocation;

            if (!visited[neighbour])
            {
                visited[neighbour] = true;
                waiting.enqueue(neighbour);
            }
        }
    }
}


void Graph::depthFirstSearch(int startLocation, char* resultText, int resultSize)
{
    resultText[0] = '\0';
    visitOrderCount = 0;

    if (startLocation < 0 || startLocation >= locationCount)
    {
        return;
    }

    bool visited[MAX_LOCATIONS];
    for (int i = 0; i < MAX_LOCATIONS; i++)
    {
        visited[i] = false;
    }

    depthFirstVisit(startLocation, visited, resultText, resultSize);
}

void Graph::depthFirstVisit(int location, bool visited[], char* resultText, int resultSize)
{
    visited[location] = true;

    visitOrder[visitOrderCount] = location;
    visitOrderCount++;
    appendToPath(resultText, resultSize, locationNames[location]);

    for (EdgeNode* edge = neighbours[location]; edge != nullptr; edge = edge->next)
    {
        if (!visited[edge->toLocation])
        {
            depthFirstVisit(edge->toLocation, visited, resultText, resultSize);
        }
    }
}


int Graph::findShortestRoute(int fromLocation, int toLocation, char* resultText, int resultSize)
{
    resultText[0] = '\0';
    visitOrderCount = 0;

    bool bothExist = fromLocation >= 0 && toLocation >= 0 &&
                     fromLocation < locationCount && toLocation < locationCount;

    if (!bothExist)
    {
        return -1;
    }

    bool visited[MAX_LOCATIONS];
    int cameFrom[MAX_LOCATIONS];        
    for (int i = 0; i < MAX_LOCATIONS; i++)
    {
        visited[i] = false;
        cameFrom[i] = -1;
    }

    IntQueue waiting;
    waiting.enqueue(fromLocation);
    visited[fromLocation] = true;
    bool routeFound = false;

    while (!waiting.isEmpty())
    {
        int current = waiting.dequeue();

        if (current == toLocation)
        {
            routeFound = true;
            break;
        }

        for (EdgeNode* edge = neighbours[current]; edge != nullptr; edge = edge->next)
        {
            int neighbour = edge->toLocation;

            if (!visited[neighbour])
            {
                visited[neighbour] = true;
                cameFrom[neighbour] = current;
                waiting.enqueue(neighbour);
            }
        }
    }

    if (!routeFound)
    {
        return -1;
    }

    
    int backwardPath[MAX_LOCATIONS];
    int pathLength = 0;

    for (int location = toLocation; location != -1; location = cameFrom[location])
    {
        backwardPath[pathLength] = location;
        pathLength++;
    }

  
    for (int i = pathLength - 1; i >= 0; i--)
    {
        visitOrder[visitOrderCount] = backwardPath[i];
        visitOrderCount++;
        appendToPath(resultText, resultSize, locationNames[backwardPath[i]]);
    }

    return pathLength - 1;
}


int Graph::getVisitedCount() const
{
    return visitOrderCount;
}

int Graph::getVisitedLocation(int position) const
{
    return visitOrder[position];
}

void Graph::clearVisitedOrder()
{
    visitOrderCount = 0;
}
