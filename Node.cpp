#include "Node.h"

Node::Node(string n, bool folder, Folder *p)
{
    name = n;
    next = nullptr;
    previous = nullptr;
    parent = p;
    isFolder = folder;
}

void Node::setName(string n) { name = n; }
void Node::setNext(Node *n) { next = n; }
void Node::setPrevious(Node *p) { previous = p; }
void Node::setParent(Folder *p) { parent = p; }
void Node::setIsFolder(bool folder) { isFolder = folder; }

string Node::getName() const { return name; }
Node *Node::getNext() const { return next; }
Node *Node::getPrevious() const { return previous; }
Folder *Node::getParent() const { return parent; }
bool Node::getIsFolder() const { return isFolder; }