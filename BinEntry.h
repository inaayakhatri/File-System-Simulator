#pragma once
#include <string>
#include "Node.h"

using namespace std;

class BinEntry
{
public:
    Node *node;
    string originalPath;
    string name;

    BinEntry();
};
