#include "Tree.h"
#include <iostream>
#include "File.h"
#include "Folder.h"

Tree::Tree(string name)
{
    root = new Folder(name);
}

void Tree::cd()
{
    current = root;
}

void Tree::cd2dots()
{
    if (current->getParent() != nullptr)
        current = current->getParent();
}

void Tree::cd(string name)
{
    LinkedList L = current->children;
    Node *temp = L.getHead();

    while (temp != nullptr)
    {
        if (temp->getName() == name)
            current = dynamic_cast<Folder *>(temp);
        temp = temp->getNext();
    }
}

void Tree::tree() // command level order traversal??
{

}