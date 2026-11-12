#include "LinkedList.h"
#include "Folder.h" // Full definition needed here to instantiate Folder in mkdir
#include "File.h"
#include <iostream>

using namespace std;

LinkedList::LinkedList()
{
    head = nullptr;
    tail = nullptr;
}

void LinkedList::insert(Node *newNode, Folder *currentParent)
{
    if (newNode == nullptr || checkDuplicate(newNode->getName()))
        return;

    newNode->setParent(currentParent);
    newNode->setNext(nullptr);
    newNode->setPrevious(nullptr);

    // If the list is empty
    if (head == nullptr)
    {
        head = tail = newNode;
    }
    else
    {
        // Attach to the current tail
        tail->setNext(newNode);
        newNode->setPrevious(tail);
        tail = newNode; // Update tail pointer to the new node
    }
}

void LinkedList::mkdir(string name, Folder *currentParent)
{
    if (checkDuplicate(name))
    {
        cout << "An item with that name already exists." << endl;
        return;
    }

    Folder *newFolder = new Folder(name, currentParent); // isFolder = true
    insert(newFolder, currentParent);                    // Uses shared logic
}

void LinkedList::touch(string name, Folder *currentParent)
{
    if (checkDuplicate(name))
    {
        cout << "An item with that name already exists." << endl;
        return;
    }

    File *newFile = new File(name, currentParent); // isFolder = false
    insert(newFile, currentParent);                // Uses shared logic
}

bool LinkedList::checkDuplicate(string name)
{
    for (Node *current = head; current != nullptr; current = current->getNext())
    {
        if (current->getName() == name)
            return true;
    }
    return false;
}

bool LinkedList::compareAlphabetical(Node *a, Node *b)
{
    return a->getName() < b->getName();
}

bool LinkedList::compareSize(Node *a, Node *b)
{
    File *fileA = dynamic_cast<File *>(a);
    File *fileB = dynamic_cast<File *>(b);
    const int sizeA = fileA == nullptr ? 0 : fileA->getSize();
    const int sizeB = fileB == nullptr ? 0 : fileB->getSize();

    if (sizeA != sizeB)
        return sizeA < sizeB;
    return compareAlphabetical(a, b);
}

void LinkedList::remove(string name)
{
    if (head == nullptr)
        return;

    Node *current = head;
    while (current != nullptr && current->getName() != name)
    {
        current = current->getNext();
    }

    if (current == nullptr)
        return;

    if (current->getIsFolder() == true)
    {
        Folder *folder = dynamic_cast<Folder *>(current);
        if (folder == nullptr)
        {
            cerr << "Error: node is marked as a folder but is not a Folder object." << endl;
            return;
        }

        char choice;
        cout << "This folder contains:" << endl;
        folder->children.ls();
        cout << "Are you sure you want to delete? (y/N): ";
        cin >> choice;
        if (choice == 'N')
        {
            return;
        }
    }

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

void LinkedList::ls()
{
    head = mergeSort(head, &LinkedList::compareAlphabetical);
    Node *current = head;
    tail = nullptr;
    while (current != nullptr)
    {
        if (current->getIsFolder())
        {
            cout << "[" << current->getName() << "]   ";
        }
        else
        {
            cout << current->getName() << "   ";
        }
        tail = current;
        current = current->getNext();
    }
    cout << endl;
}

Node *LinkedList::merge(Node *a, Node *b, bool (LinkedList::*compare)(Node *, Node *))
{
    if (!a)
        return b;
    if (!b)
        return a;

    Node *result = nullptr;

    if (!(this->*compare)(b, a))
    {
        result = a;
        result->setNext(merge(a->getNext(), b, compare));
    }
    else
    {
        result = b;
        result->setNext(merge(a, b->getNext(), compare));
    }
    if (result->getNext() != nullptr)
        result->getNext()->setPrevious(result);
    return result;
}

void LinkedList::split(Node *source, Node **frontRef, Node **backRef)
{
    Node *fast;
    Node *slow;

    if (source == nullptr || source->getNext() == nullptr)
    {
        *frontRef = source;
        *backRef = nullptr;
        return;
    }

    slow = source;
    fast = source->getNext();

    // 'fast' moves 2 steps, 'slow' moves 1 step
    while (fast != nullptr)
    {
        fast = fast->getNext();
        if (fast != nullptr)
        {
            slow = slow->getNext();
            fast = fast->getNext();
        }
    }

    // 'slow' is right before the midpoint, so split it there
    *frontRef = source;
    *backRef = slow->getNext();
    slow->setNext(nullptr);
    if (*backRef != nullptr)
        (*backRef)->setPrevious(nullptr);
}

Node *LinkedList::mergeSort(Node *nodeHead, bool (LinkedList::*compare)(Node *, Node *))
{
    // Base case: 0 or 1 item
    if (nodeHead == nullptr || nodeHead->getNext() == nullptr)
    {
        return nodeHead;
    }

    Node *a;
    Node *b;

    // Split the list into 'a' and 'b' halves
    split(nodeHead, &a, &b);

    // Recursively sort the sublists
    a = mergeSort(a, compare);
    b = mergeSort(b, compare);

    // Merge the sorted halves back together
    Node *sorted = merge(a, b, compare);
    if (sorted != nullptr)
        sorted->setPrevious(nullptr);
    return sorted;
}

void LinkedList::ls_size()
{
    head = mergeSort(head, &LinkedList::compareSize);
    tail = nullptr;
    for (Node *current = head; current != nullptr; current = current->getNext())
    {
        tail = current;
        if (current->getIsFolder())
            cout << "[" << current->getName() << "]   ";
        else
        {
            File *file = dynamic_cast<File *>(current);
            cout << current->getName() << " (" << (file == nullptr ? 0 : file->getSize())
                 << " bytes)   ";
        }
    }
    cout << endl;
}

Node * LinkedList::getHead()
{
    return head;
}
