#ifndef APPDATA_H
#define APPDATA_H

// The four data structures of the project and the sample data.

#include "Graph.h"
#include "Queue.h"
#include "BST.h"
#include "HashTable.h"

extern Graph campusGraph;       // campus locations      (Graph)
extern RequestQueue requests;   // student requests      (Queue)
extern BST events;              // campus events         (Binary Search Tree)
extern HashTable facilities;    // campus facilities     (Hash Table)

extern int nextRequestId;       // id given to the next new request
extern int processedCount;      // how many requests were processed

void AddRequestData(const char* student, const char* text);
void AddEventData(int id, const char* name, const char* date, const char* venue);
void AddFacilityData(int id, const char* name, const char* category, const char* location);
void LoadSampleData();

#endif
