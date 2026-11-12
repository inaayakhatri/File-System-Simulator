#include <iostream>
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
    Node(string n = "", bool folder = false, Folder *p = nullptr)
    {
        name = n;
        next = nullptr;
        previous = nullptr;
        parent = p;
        isFolder = folder;
    }

    virtual ~Node() {}

    void setName(string n) { name = n; }
    void setNext(Node *n) { next = n; }
    void setPrevious(Node *p) { previous = p; }
    void setParent(Folder *p) { parent = p; }
    void setIsFolder(bool folder) { isFolder = folder; }

    string getName() const { return name; }
    Node *getNext() const { return next; }
    Node *getPrevious() const { return previous; }
    Folder *getParent() const { return parent; }
    bool getIsFolder() const { return isFolder; }
};

class File : public Node
{
    string content;
    int size;

public:
    File(string n, Folder *p = nullptr, string c = "", int s = 0) : Node(n, false, p)
    {
        content = c;
        size = s;
    }

    string getContent() const { return content; }
    void setContent(string c) { content = c; }
    int getSize() const { return size; }
    void setSize(int s) { size = s; }
};

class Folder : public Node
{
    // LinkedList will be defined below
};

class LinkedList
{
    Node *head;
    Node *tail;

    // Helper to insert a node in alphabetical order updating both next and previous
    void sortedInsert(Node *newNode, Folder *currentParent)
    {
        newNode->setParent(currentParent);

        // If list is empty
        if (head == nullptr)
        {
            head = tail = newNode;
            return;
        }

        // If it goes before the head
        if (head->getName() > newNode->getName())
        {
            newNode->setNext(head);
            head->setPrevious(newNode);
            head = newNode;
            return;
        }

        // Find the correct insertion point
        Node *current = head;
        while (current->getNext() != nullptr && current->getNext()->getName() < newNode->getName())
        {
            current = current->getNext();
        }

        // Insert between current and current->next
        newNode->setNext(current->getNext());
        newNode->setPrevious(current);

        if (current->getNext() != nullptr)
        {
            current->getNext()->setPrevious(newNode);
        }
        else
        {
            tail = newNode; // Updated tail if inserted at the end
        }
        current->setNext(newNode);
    }

public:
    LinkedList()
    {
        head = nullptr;
        tail = nullptr;
    }

    // Create a directory (Folder) in alphabetical order
    void mkdir(string name, Folder *currentParent)
    {
        Folder *newFolder = new Folder();
        newFolder->setName(name);
        newFolder->setIsFolder(true);
        sortedInsert(newFolder, currentParent);
    }

    // Add a file in alphabetical order
    void touch(string name, Folder *currentParent)
    {
        File *newFile = new File(name, currentParent);
        sortedInsert(newFile, currentParent);
    }

    // Remove a file or folder by name
    void rm(string name)
    {
        if (head == nullptr)
            return;

        Node *current = head;
        while (current != nullptr && current->getName() != name)
        {
            current = current->getNext();
        }

        if (current == nullptr)
            return; // Not found

        // Adjust pointers for deletion
        if (current == head)
        {
            head = head->getNext();
            if (head != nullptr)
                head->setPrevious(nullptr);
            else
                tail = nullptr;
        }
        else if (current == tail)
        {
            tail = tail->getPrevious();
            if (tail != nullptr)
                tail->setNext(nullptr);
        }
        else
        {
            current->getPrevious()->setNext(current->getNext());
            current->getNext()->setPrevious(current->getPrevious());
        }

        delete current;
    }

    void ls()
    {
        Node *current = head;
        while (current != nullptr)
        {
            if (current->getIsFolder())
            {
                cout << "[" << current->getName() << "]   "; // Differentiate folders with brackets
            }
            else
            {
                cout << current->getName() << "   ";
            }
            current = current->getNext();
        }
        cout << endl;
    }
};

class Tree
{
    Folder *root;
    Folder *current;
};