#include "HashTable.h"
#include <iostream>
using namespace std;

int hashFunction(string key, int capacity)
{
    int sum = 0;
    for (size_t i = 0; i < key.length(); i++)
    {
        sum += (unsigned char)key[i];
    }
    return sum % capacity;
}

bool IsDuplicate(HashTable &ht, string MSSV)
{
    return searchStudent(ht, MSSV) != nullptr;
}

void insert(HashTable &ht, Student s)
{
    if (!IsDuplicate(ht, s.MSSV))
    {
        int hash = hashFunction(s.MSSV, ht.capacity);
        StudentNode *p = new StudentNode;
        p->data = s;
        p->next = ht.buckets[hash];
        ht.buckets[hash] = p;
    }
}

StudentNode *searchStudent(HashTable &ht, string MSSV)
{
    if (ht.capacity <= 0 || ht.buckets == nullptr)
        return nullptr;
    int hash = hashFunction(MSSV, ht.capacity);
    StudentNode *p = ht.buckets[hash];
    while (p != nullptr && p->data.MSSV != MSSV)
    {
        p = p->next;
    }

    return p;
}

bool deleteStudent(HashTable &ht, string MSSV)
{
    if (ht.capacity <= 0 || ht.buckets == nullptr)
        return false;
    int hash = hashFunction(MSSV, ht.capacity);
    StudentNode *p = ht.buckets[hash];
    StudentNode *prev = nullptr;

    while (p != nullptr && p->data.MSSV != MSSV)
    {
        prev = p;
        p = p->next;
    }

    if (p == nullptr)
        return false;

    if (p == ht.buckets[hash])
    {
        ht.buckets[hash] = p->next;
        delete p;
        return true;
    }

    prev->next = p->next;
    delete p;
    return true;
}

void initHashTable(HashTable &ht, int capacity)
{
    ht.capacity = capacity;
    ht.buckets = new StudentNode *[capacity];
    for (int i = 0; i < capacity; i++)
    {
        ht.buckets[i] = nullptr;
    }
}

void printHashTable(HashTable &ht)
{
    for (int i = 0; i < ht.capacity; i++)
    {
        StudentNode *p = ht.buckets[i];

        cout << "Buckets " << i << ": ";

        while (p != nullptr)
        {
            cout << p->data.MSSV << " - "
                 << p->data.FullName << " - "
                 << p->data.SchoolYears << " -> ";

            p = p->next;
        }

        cout << "NULL" << endl;
    }
}

void destroyHashTable(HashTable &ht)
{
    if (ht.buckets == nullptr)
        return;
    for (int i = 0; i < ht.capacity; i++)
    {
        StudentNode *p = ht.buckets[i];
        while (p != nullptr)
        {
            StudentNode *temp = p;
            p = p->next;
            delete temp;
        }
        ht.buckets[i] = nullptr;
    }
    delete[] ht.buckets;
    ht.buckets = nullptr;
    ht.capacity = 0;
}
