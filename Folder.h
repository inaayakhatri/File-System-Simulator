#pragma once
#include "Node.h"
#include "LinkedList.h"

class Folder : public Node
{
public:
    LinkedList children;

    Folder(string n = "", Folder *p = nullptr);
    Folder(const Folder &folder);

    bool addFolder(string name, Folder *currentParent);
    bool addFile(string name, Folder *currentParent);

    int getSize() const override;
};
