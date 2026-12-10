#include "StackNode.h"

StackNode::StackNode(const ActionRecord &r, StackNode *n) : record(r), next(n) {}
