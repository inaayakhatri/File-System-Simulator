#pragma once
#include <string>

using namespace std;

class Node;

enum ActionType
{
    ACT_MKDIR,
    ACT_TOUCH,
    ACT_RM,
    ACT_RENAME,
    ACT_WRITE,
    ACT_APPEND,
    ACT_CP
};

class ActionRecord
{
public:
    ActionType type;

    string parentPath;
    string name;
    string oldName;
    string oldContent;
    string newContent;

    Node *removedNode;

    ActionRecord() : type(ACT_MKDIR), removedNode(nullptr) {}

    void release();
};
