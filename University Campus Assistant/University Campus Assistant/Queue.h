// =====================================================================
//  DATA STRUCTURE: QUEUE  (linked list, first in - first out)
//  Two queues live in this file:
//    IntQueue      - used by BFS in the Graph (stores location numbers)
//    RequestQueue  - used for the student requests (stores Request records)
//  Idea : add at the REAR, remove from the FRONT; both ends are remembered
//  Time : enqueue O(1), dequeue O(1)
// =====================================================================

#ifndef QUEUE_H
#define QUEUE_H

// ---------------------------------------------------------------------
//  Queue of integers
// ---------------------------------------------------------------------
struct IntNode
{
    int value;
    IntNode* next;
};

class IntQueue
{
private:
    IntNode* front;
    IntNode* rear;

public:
    IntQueue();
    ~IntQueue();

    void enqueue(int value);    // add at the rear
    int dequeue();              // remove from the front (returns -1 if the queue is empty)
    bool isEmpty() const;
};

// ---------------------------------------------------------------------
//  Queue of student requests
// ---------------------------------------------------------------------
struct Request
{
    int id;
    char student[40];
    char text[80];
};

struct RequestNode
{
    Request data;
    RequestNode* next;
};

class RequestQueue
{
private:
    RequestNode* front;
    RequestNode* rear;
    int requestCount;

public:
    RequestQueue();
    ~RequestQueue();

    void enqueue(const Request& newRequest);    // add at the rear
    bool dequeue(Request& removedRequest);      // remove from the front (false if empty)
    bool isEmpty() const;
    int size() const;

    RequestNode* getFront() const;
    RequestNode* getRear() const;
};

#endif
