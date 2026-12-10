#include "RecycleBin.h"
#include <iostream>

RecycleBin::RecycleBin() : front(0), count(0) {}

RecycleBin::~RecycleBin()
{
    clear();
}

void RecycleBin::clear()
{
    for (int i = 0; i < count; i++)
    {
        delete items[slot(i)].node;
        items[slot(i)].node = nullptr;
    }
    front = 0;
    count = 0;
}

Node *RecycleBin::enqueue(Node *node, const string &originalPath, const string &name)
{
    Node *evicted = nullptr;
    if (count == BIN_CAPACITY)
    {
        evicted = items[front].node;
        front = (front + 1) % BIN_CAPACITY;
        count--;
    }

    BinEntry &entry = items[slot(count)];
    entry.node = node;
    entry.originalPath = originalPath;
    entry.name = name;
    count++;
    return evicted;
}

bool RecycleBin::peekByName(const string &name, BinEntry &out) const
{
    for (int i = count - 1; i >= 0; i--)
    {
        const BinEntry &entry = items[slot(i)];
        if (name.empty() || entry.name == name)
        {
            out = entry;
            return true;
        }
    }
    return false;
}

int RecycleBin::indexOf(const Node *node) const
{
    for (int i = 0; i < count; i++)
        if (items[slot(i)].node == node)
            return i;
    return -1;
}

void RecycleBin::swap(RecycleBin &other)
{
    for (int i = 0; i < BIN_CAPACITY; i++)
    {
        BinEntry t = items[i];
        items[i] = other.items[i];
        other.items[i] = t;
    }
    int f = front;
    front = other.front;
    other.front = f;
    int c = count;
    count = other.count;
    other.count = c;
}

bool RecycleBin::contains(const Node *node) const
{
    for (int i = 0; i < count; i++)
        if (items[slot(i)].node == node)
            return true;
    return false;
}

bool RecycleBin::extract(const Node *node, BinEntry &out)
{
    for (int i = 0; i < count; i++)
    {
        if (items[slot(i)].node != node)
            continue;

        out = items[slot(i)];
        for (int j = i + 1; j < count; j++)
            items[slot(j - 1)] = items[slot(j)];
        count--;
        return true;
    }
    return false;
}

void RecycleBin::list() const
{
    if (count == 0)
    {
        cout << "bin is empty" << endl;
        return;
    }
    cout << "Recycle bin (" << count << "/" << BIN_CAPACITY << ", oldest first):" << endl;
    for (int i = 0; i < count; i++)
    {
        const BinEntry &entry = items[slot(i)];
        cout << "  " << (entry.node->getIsFolder() ? "[" + entry.name + "]" : entry.name)
             << "   from " << entry.originalPath << endl;
    }
}
