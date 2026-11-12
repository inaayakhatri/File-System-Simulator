#pragma once
#include "Node.h"

class Folder; // Forward declaration

class LinkedList
{
    Node *head;
    Node *tail;

    Node *merge(Node *a, Node *b, bool (LinkedList::*compare)(Node *, Node *));
    Node *mergeSort(Node *nodeHead, bool (LinkedList::*compare)(Node *, Node *));
    void split(Node *source, Node **frontRef, Node **backRef);

    bool compareAlphabetical(Node *a, Node *b);
    bool compareSize(Node *a, Node *b);
    bool checkDuplicate(string name);

public:
    LinkedList();
    Node *getHead();
    void insert(Node *newNode, Folder *currentParent);
    void remove(string name);
    void ls();
    void mkdir(string name, Folder *currentParent);
    void touch(string name, Folder *currentParent);
    void ls_size();

};