#include "Search.h"
#include <iostream>

NodeQueue::NodeQueue() : head(nullptr), tail(nullptr) {}

NodeQueue::~NodeQueue()
{
    while (!empty())
        dequeue();
}

void NodeQueue::enqueue(Node *node)
{
    Cell *cell = new Cell{node, nullptr};
    if (tail == nullptr)
        head = tail = cell;
    else
    {
        tail->next = cell;
        tail = cell;
    }
}

Node *NodeQueue::dequeue()
{
    if (head == nullptr)
        return nullptr;
    Cell *cell = head;
    Node *node = cell->node;
    head = head->next;
    if (head == nullptr)
        tail = nullptr;
    delete cell;
    return node;
}

bool NodeQueue::empty() const { return head == nullptr; }

NodeStack::NodeStack() : top(nullptr) {}

NodeStack::~NodeStack()
{
    while (!empty())
        pop();
}

void NodeStack::push(Node *node)
{
    top = new Cell{node, top};
}

Node *NodeStack::pop()
{
    if (top == nullptr)
        return nullptr;
    Cell *cell = top;
    Node *node = cell->node;
    top = top->next;
    delete cell;
    return node;
}

bool NodeStack::empty() const { return top == nullptr; }

string pathOf(const Node *node)
{
    if (node->getParent() == nullptr)
        return "/";
    string parent = pathOf(node->getParent());
    return (parent == "/" ? "" : parent) + "/" + node->getName();
}

static void report(Node *node)
{
    cout << pathOf(node) << (node->getIsFolder() ? "/" : "") << endl;
}

int findBfs(Folder *start, const string &name)
{
    int matches = 0;
    NodeQueue queue;
    queue.enqueue(start);
    while (!queue.empty())
    {
        Folder *folder = static_cast<Folder *>(queue.dequeue());
        for (Node *child = folder->children.getHead(); child != nullptr; child = child->getNext())
        {
            if (child->getName() == name)
            {
                report(child);
                matches++;
            }
            if (child->getIsFolder())
                queue.enqueue(child);
        }
    }
    return matches;
}

int findDfs(Folder *start, const string &name)
{
    int matches = 0;
    NodeStack stack;
    stack.push(start);
    while (!stack.empty())
    {
        Node *node = stack.pop();
        if (node != start && node->getName() == name)
        {
            report(node);
            matches++;
        }
        if (!node->getIsFolder())
            continue;
        Node *child = static_cast<Folder *>(node)->children.getHead();
        if (child == nullptr)
            continue;
        while (child->getNext() != nullptr)
            child = child->getNext();
        for (; child != nullptr; child = child->getPrevious())
            stack.push(child);
    }
    return matches;
}
