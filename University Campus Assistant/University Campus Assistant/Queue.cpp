#include "Queue.h"


IntQueue::IntQueue()
{
    front = nullptr;
    rear = nullptr;
}

IntQueue::~IntQueue()
{
    while (!isEmpty())
    {
        dequeue();
    }
}

void IntQueue::enqueue(int value)
{
    IntNode* newNode = new IntNode;
    newNode->value = value;
    newNode->next = nullptr;

    if (rear == nullptr)
    {
       
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }
}

int IntQueue::dequeue()
{
    if (front == nullptr)
    {
        return -1;
    }

    IntNode* oldFront = front;
    int value = oldFront->value;

    front = front->next;
    if (front == nullptr)
    {
        rear = nullptr;
    }

    delete oldFront;
    return value;
}

bool IntQueue::isEmpty() const
{
    return front == nullptr;
}

//  RequestQueue

RequestQueue::RequestQueue()
{
    front = nullptr;
    rear = nullptr;
    requestCount = 0;
}

RequestQueue::~RequestQueue()
{
    Request removedRequest;

    while (dequeue(removedRequest))
    {
        // keep removing until the queue is empty
    }
}

void RequestQueue::enqueue(const Request& newRequest)
{
    RequestNode* newNode = new RequestNode;
    newNode->data = newRequest;
    newNode->next = nullptr;

    if (rear == nullptr)
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    requestCount++;
}

bool RequestQueue::dequeue(Request& removedRequest)
{
    if (front == nullptr)
    {
        return false;
    }

    RequestNode* oldFront = front;
    removedRequest = oldFront->data;

    front = front->next;
    if (front == nullptr)
    {
        rear = nullptr;
    }

    delete oldFront;
    requestCount--;
    return true;
}

bool RequestQueue::isEmpty() const
{
    return front == nullptr;
}

int RequestQueue::size() const
{
    return requestCount;
}

RequestNode* RequestQueue::getFront() const
{
    return front;
}

RequestNode* RequestQueue::getRear() const
{
    return rear;
}
