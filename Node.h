#pragma once
#include <string>

using namespace std;

class Folder;

class Node
{
    string name;
    Node *next;
    Node *previous;
    Folder *parent;
    bool isFolder;

public:
    Node(string n = "", bool folder = false, Folder *p = nullptr);
    virtual ~Node() {}

    virtual int getSize() const = 0;

    void setName(string n);
    void setNext(Node *n);
    void setPrevious(Node *p);
    void setParent(Folder *p);

    string getName() const;
    Node *getNext() const;
    Node *getPrevious() const;
    Folder *getParent() const;
    bool getIsFolder() const;
};