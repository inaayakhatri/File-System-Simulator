#pragma once
#include "Node.h"

class Folder;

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
    static bool validName(const string &name, const char *command);

public:
    LinkedList();
    ~LinkedList();
    LinkedList(const LinkedList &) = delete;
    LinkedList &operator=(const LinkedList &) = delete;

    Node *getHead() const;
    Node *find(string name) const;
    void insert(Node *newNode, Folder *currentParent);
    Node *remove(string name);
    Node *detach(string name);
    void ls();
    bool mkdir(string name, Folder *currentParent);
    bool touch(string name, Folder *currentParent);
    void ls_size();

    bool rename(string oldName, string newName);
    bool copy(string name, string newName);
    void cat(string name) const;
    bool write(string name, string content) const;
    bool append(string name, string content) const;

};