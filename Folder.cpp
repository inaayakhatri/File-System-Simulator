#include "Folder.h"
#include "File.h"

Folder::Folder(string n, Folder *p) : Node(n, true, p) {}

Folder::Folder(const Folder &folder) : Node(folder)
{
    for (Node *n = folder.children.getHead(); n != nullptr; n = n->getNext())
    {
        if (Folder *childFolder = dynamic_cast<Folder *>(n))
            children.insert(new Folder(*childFolder), this);
        else if (File *childFile = dynamic_cast<File *>(n))
            children.insert(new File(*childFile), this);
    }
}

bool Folder::addFolder(string name, Folder *currentParent)
{
    return children.mkdir(name, currentParent);
}

bool Folder::addFile(string name, Folder *currentParent)
{
    return children.touch(name, currentParent);
}

int Folder::getSize() const
{
    int total = 0;
    for (Node *n = children.getHead(); n != nullptr; n = n->getNext())
        total += n->getSize();
    return total;
}
