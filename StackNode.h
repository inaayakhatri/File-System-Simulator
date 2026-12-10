#pragma once
#include "ActionRecord.h"

class StackNode
{
public:
    ActionRecord record;
    StackNode *next;

    StackNode(const ActionRecord &r, StackNode *n);
};
