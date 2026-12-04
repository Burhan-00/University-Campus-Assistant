// =====================================================================
//  DATA STRUCTURE: HASH TABLE  (array + linked-list chaining)
//  Used for : campus facilities, the key is the Facility ID
//  Idea     : bucket = ID mod TABLE_SIZE; facilities in the same bucket are
//             linked in a list (chaining)
//  Time     : insert / search / delete O(1) on average, O(n) worst case
// =====================================================================

#ifndef HASHTABLE_H
#define HASHTABLE_H

const int TABLE_SIZE = 11;          // number of buckets
const int MAX_FACILITIES = 200;

struct Facility
{
    int id;                 // key of the table
    char name[40];
    char category[20];      // Study, Food, Medical, Sports or Administration
    char location[40];
};

// One facility in the chain of a bucket
struct FacilityNode
{
    Facility data;
    FacilityNode* next;
};

class HashTable
{
private:
    FacilityNode* buckets[TABLE_SIZE];      // first facility of every bucket
    int facilityCount;

public:
    HashTable();
    ~HashTable();

    int getBucketIndex(int id) const;       // the hash function: id mod TABLE_SIZE

    bool insert(const Facility& newFacility);       // false if the ID exists or the table is full
    Facility* search(int id);                       // nullptr if not found
    bool remove(int id);                            // false if not found
    Facility* findByCategory(const char* category); // first facility of that category, or nullptr

    int getFacilityCount() const;

    // for the GUI
    int copyToArray(Facility* list, int* bucketOfFacility, int maxCount);    // returns how many were copied
    void writeBucketDiagram(char* resultText, int resultSize);               // "[0] -> ... (one line per bucket)"
};

#endif
