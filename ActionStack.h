#pragma once
#include "StackNode.h"

class ActionStack
{
    StackNode *head;
    int count;

public:
    ActionStack();
    ~ActionStack();
    ActionStack(const ActionStack &) = delete;
    ActionStack &operator=(const ActionStack &) = delete;

    void push(const ActionRecord &record);
    ActionRecord pop();
    bool isEmpty() const;
    int size() const;
    void clear();
    const ActionRecord &at(int indexFromTop) const;
    void swap(ActionStack &other);
    void forgetNode(Node *node);
};
