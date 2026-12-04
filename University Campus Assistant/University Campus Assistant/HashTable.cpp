#include "HashTable.h"
#include <string.h>
#include <stdio.h>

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


HashTable::HashTable()
{
    facilityCount = 0;

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        buckets[i] = nullptr;
    }
}

HashTable::~HashTable()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        FacilityNode* current = buckets[i];

        while (current != nullptr)
        {
            FacilityNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }
}


int HashTable::getBucketIndex(int id) const
{
    int index = id % TABLE_SIZE;

    if (index < 0)
    {
        index = -index;
    }

    return index;
}


bool HashTable::insert(const Facility& newFacility)
{
    if (facilityCount >= MAX_FACILITIES)
    {
        return false;
    }
    if (search(newFacility.id) != nullptr)
    {
        return false;       
    }

    FacilityNode* newNode = new FacilityNode;
    newNode->data = newFacility;
    newNode->next = nullptr;

    int bucket = getBucketIndex(newFacility.id);

    if (buckets[bucket] == nullptr)
    {
        buckets[bucket] = newNode;
    }
    else
    {
        // chaining: the bucket is already used, so add at the end of its list
        FacilityNode* lastNode = buckets[bucket];

        while (lastNode->next != nullptr)
        {
            lastNode = lastNode->next;
        }
        lastNode->next = newNode;
    }

    facilityCount++;
    return true;
}


Facility* HashTable::search(int id)
{
    FacilityNode* current = buckets[getBucketIndex(id)];

    while (current != nullptr)
    {
        if (current->data.id == id)
        {
            return &current->data;
        }
        current = current->next;
    }

    return nullptr;
}


Facility* HashTable::findByCategory(const char* category)
{
    for (int bucket = 0; bucket < TABLE_SIZE; bucket++)
    {
        for (FacilityNode* current = buckets[bucket]; current != nullptr; current = current->next)
        {
            if (strcmp(current->data.category, category) == 0)
            {
                return &current->data;
            }
        }
    }

    return nullptr;
}


bool HashTable::remove(int id)
{
    int bucket = getBucketIndex(id);
    FacilityNode* current = buckets[bucket];
    FacilityNode* previous = nullptr;

    while (current != nullptr)
    {
        if (current->data.id == id)
        {
            if (previous == nullptr)
            {
                buckets[bucket] = current->next;        // it was the first node of the bucket
            }
            else
            {
                previous->next = current->next;
            }

            delete current;
            facilityCount--;
            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}


//  Information for the GUI

int HashTable::getFacilityCount() const
{
    return facilityCount;
}


int HashTable::copyToArray(Facility* list, int* bucketOfFacility, int maxCount)
{
    int copied = 0;

    for (int bucket = 0; bucket < TABLE_SIZE; bucket++)
    {
        for (FacilityNode* current = buckets[bucket]; current != nullptr && copied < maxCount; current = current->next)
        {
            list[copied] = current->data;
            bucketOfFacility[copied] = bucket;
            copied++;
        }
    }

    return copied;
}


void HashTable::writeBucketDiagram(char* resultText, int resultSize)
{
    resultText[0] = '\0';
    char piece[160];

    for (int bucket = 0; bucket < TABLE_SIZE; bucket++)
    {
        snprintf(piece, sizeof(piece), "[%d]", bucket);
        appendToText(resultText, resultSize, piece);

        if (buckets[bucket] == nullptr)
        {
            appendToText(resultText, resultSize, "  (empty)");
        }

        for (FacilityNode* current = buckets[bucket]; current != nullptr; current = current->next)
        {
            snprintf(piece, sizeof(piece), "  ->  %s (ID %d)", current->data.name, current->data.id);
            appendToText(resultText, resultSize, piece);
        }

        if (bucket < TABLE_SIZE - 1)
        {
            appendToText(resultText, resultSize, "\r\n");
        }
    }
}
