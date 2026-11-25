#include "Queue.h"
#include <iostream>
using namespace std;

void initQueue(Queue &q)
{
    q.front = nullptr;
    q.rear = nullptr;
}

bool isEmpty(Queue &q)
{
    return q.front == nullptr;
}

bool enqueue(Queue &q, string x)
{
    WaitNode *p = new WaitNode;
    if (p == nullptr)
        return false;
    p->MSSV = x;
    p->next = nullptr;

    if (q.front == nullptr)
    {
        q.front = q.rear = p;
        return true;
    }
    else
    {
        q.rear->next = p;
        q.rear = p;
        return true;
    }
}

bool dequeue(Queue &q)
{
    if (q.front == nullptr)
        return false;
    WaitNode *p = q.front;
    q.front = p->next;
    delete p;
    if (q.front == nullptr)
        q.rear = nullptr;
    return true;
}

bool getFront(Queue &q, string &result)
{
    if (isEmpty(q))
    {
        return false;
    }

    result = q.front->MSSV;
    return true;
}

void printQueue(Queue &q)
{
    WaitNode *p = q.front;
    while (p != nullptr)
    {
        cout << p->MSSV << " ";
        p = p->next;
    }
    cout << "\n";
}

void destroyQueue(Queue &q)
{
    WaitNode *p = q.front;
    while (p != nullptr)
    {
        q.front = p->next;
        delete p;
        p = q.front;
    }
    q.front = nullptr;
    q.rear = nullptr;
}
