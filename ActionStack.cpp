#include "ActionStack.h"

ActionStack::ActionStack() : head(nullptr), count(0) {}

ActionStack::~ActionStack()
{
    clear();
}

void ActionStack::push(const ActionRecord &record)
{
    head = new StackNode(record, head);
    count++;
}

ActionRecord ActionStack::pop()
{
    StackNode *top = head;
    ActionRecord record = top->record;
    head = top->next;
    delete top;
    count--;
    return record;
}

bool ActionStack::isEmpty() const
{
    return head == nullptr;
}

int ActionStack::size() const
{
    return count;
}

const ActionRecord &ActionStack::at(int indexFromTop) const
{
    StackNode *n = head;
    for (int i = 0; i < indexFromTop; i++)
        n = n->next;
    return n->record;
}

void ActionStack::swap(ActionStack &other)
{
    StackNode *h = head;
    head = other.head;
    other.head = h;
    int c = count;
    count = other.count;
    other.count = c;
}

void ActionStack::forgetNode(Node *node)
{
    for (StackNode *n = head; n != nullptr; n = n->next)
        if (n->record.type == ACT_RM && n->record.removedNode == node)
            n->record.removedNode = nullptr;
}

void ActionStack::clear()
{
    while (head != nullptr)
    {
        StackNode *next = head->next;
        head->record.release();
        delete head;
        head = next;
    }
    count = 0;
}
