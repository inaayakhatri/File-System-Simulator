#pragma once
#include <string>
#include "BinEntry.h"

using namespace std;

const int BIN_CAPACITY = 5;

class RecycleBin
{
    BinEntry items[BIN_CAPACITY];
    int front;
    int count;

    int slot(int logicalIndex) const { return (front + logicalIndex) % BIN_CAPACITY; }

public:
    RecycleBin();
    ~RecycleBin();
    RecycleBin(const RecycleBin &) = delete;
    RecycleBin &operator=(const RecycleBin &) = delete;

    Node *enqueue(Node *node, const string &originalPath, const string &name);

    bool peekByName(const string &name, BinEntry &out) const;
    bool contains(const Node *node) const;
    bool extract(const Node *node, BinEntry &out);

    void clear();
    int size() const { return count; }
    const BinEntry &at(int oldestFirst) const { return items[slot(oldestFirst)]; }
    int indexOf(const Node *node) const;
    void swap(RecycleBin &other);
    void list() const;
};
