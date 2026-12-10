#include "ActionRecord.h"
#include "Node.h"

void ActionRecord::release()
{
    if (removedNode != nullptr && type != ACT_RM)
    {
        delete removedNode;
    }
    removedNode = nullptr;
}
