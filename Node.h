#pragma once
#include <string>

using namespace std;

class Folder; // Forward declaration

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

    void setName(string n); //renaming
    void setNext(Node *n);
    void setPrevious(Node *p);
    void setParent(Folder *p);
    void setIsFolder(bool folder);

    string getName() const;
    Node *getNext() const;
    Node *getPrevious() const;
    Folder *getParent() const;
    bool getIsFolder() const;
};