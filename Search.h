#pragma once
#include <string>
#include "Folder.h"
#include "File.h"

using namespace std;

class NodeQueue
{
    struct Cell
    {
        Node *node;
        Cell *next;
    };
    Cell *head;
    Cell *tail;

public:
    NodeQueue();
    ~NodeQueue();
    NodeQueue(const NodeQueue &) = delete;
    NodeQueue &operator=(const NodeQueue &) = delete;

    void enqueue(Node *node);
    Node *dequeue();
    bool empty() const;
};

class NodeStack
{
    struct Cell
    {
        Node *node;
        Cell *next;
    };
    Cell *top;

public:
    NodeStack();
    ~NodeStack();
    NodeStack(const NodeStack &) = delete;
    NodeStack &operator=(const NodeStack &) = delete;

    void push(Node *node);
    Node *pop();
    bool empty() const;
};

string pathOf(const Node *node);

int findBfs(Folder *start, const string &name);
int findDfs(Folder *start, const string &name);
