#pragma once
#include "Node.h"
#include "LinkedList.h"

class Folder : public Node
{
public:
    LinkedList children;

    Folder(string n = "", Folder *p = nullptr) : Node(n, true, p) {}

    void addFolder(string name, Folder* currentParent)
    {
        children.mkdir(name, currentParent);
    }

    void addFile(string name, Folder* currentParent)
    {
        children.touch(name, currentParent);
    }

    Folder(Folder &folder)
    {
        children = new folder.children;
    }
};