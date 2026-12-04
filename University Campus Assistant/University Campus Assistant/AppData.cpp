#include "AppData.h"
#include "Utils.h"

Graph campusGraph;
RequestQueue requests;
BST events;
HashTable facilities;

int nextRequestId = 1;
int processedCount = 0;

void AddRequestData(const char* student, const char* text)
{
    Request r;
    r.id = nextRequestId++;
    CopyText(r.student, student, 40);
    CopyText(r.text, text, 80);
    requests.enqueue(r);
}

void AddEventData(int id, const char* name, const char* date, const char* venue)
{
    Event e;
    e.id = id;
    CopyText(e.name, name, 40);
    CopyText(e.date, date, 20);
    CopyText(e.venue, venue, 40);
    events.insert(e);
}

void AddFacilityData(int id, const char* name, const char* category, const char* location)
{
    Facility f;
    f.id = id;
    CopyText(f.name, name, 40);
    CopyText(f.category, category, 20);
    CopyText(f.location, location, 40);
    facilities.insert(f);
}

void LoadSampleData()
{
    const char* places[8] = { "Main Gate", "Library", "Admin Block", "Cafeteria",
                              "Computer Lab", "Sports Complex", "Medical Center", "Auditorium" };
    for (int i = 0; i < 8; i++)
    {
        campusGraph.addLocation(places[i]);
    }

    const int paths[9][2] = { {0,1}, {0,2}, {1,4}, {1,3}, {2,7}, {3,5}, {3,6}, {4,7}, {5,6} };
    for (int i = 0; i < 9; i++)
    {
        campusGraph.addConnection(paths[i][0], paths[i][1]);
    }

   
    AddFacilityData(101, "Central Library", "Study",          "Block A");
    AddFacilityData(102, "Main Cafeteria",  "Food",           "Near Main Gate");
    AddFacilityData(103, "Health Center",   "Medical",        "Block C");
    AddFacilityData(104, "Sports Complex",  "Sports",         "East Campus");
    AddFacilityData(105, "Admin Office",    "Administration", "Admin Block");
    AddFacilityData(106, "Study Hall",      "Study",          "Block B");
    AddFacilityData(107, "Juice Corner",    "Food",           "Campus Garden");
    AddFacilityData(112, "Campus Pharmacy", "Medical",        "Block C");

  
    AddEventData(210, "Career Fair",     "2026-12-05", "Auditorium");
    AddEventData(205, "Tech Fest",       "2026-11-28", "Computer Lab");
    AddEventData(201, "Orientation Day", "2026-11-20", "Main Hall");
    AddEventData(220, "Sports Gala",     "2026-12-15", "Sports Complex");
    AddEventData(215, "Science Expo",    "2026-12-10", "Library Hall");
    AddEventData(230, "Convocation",     "2027-01-10", "Auditorium");

  
    AddRequestData("Ali Khan",    "Transcript request");
    AddRequestData("Sara Ahmed",  "Hostel room change");
    AddRequestData("Usman Raza",  "Library card renewal");
    AddRequestData("Ayesha Noor", "Fee challan correction");
}
