#include "LinkedList.h"
#include "Folder.h"
#include "File.h"
#include <iostream>

using namespace std;

LinkedList::LinkedList()
{
    head = nullptr;
    tail = nullptr;
}

LinkedList::~LinkedList()
{
    Node *current = head;
    while (current != nullptr)
    {
        Node *next = current->getNext();
        delete current;
        current = next;
    }
}

void LinkedList::insert(Node *newNode, Folder *currentParent)
{
    if (newNode == nullptr || checkDuplicate(newNode->getName()))
        return;

    newNode->setParent(currentParent);
    newNode->setNext(nullptr);
    newNode->setPrevious(nullptr);

    if (head == nullptr)
    {
        head = tail = newNode;
    }
    else
    {
        tail->setNext(newNode);
        newNode->setPrevious(tail);
        tail = newNode;
    }
}

bool LinkedList::validName(const string &name, const char *command)
{
    if (name.empty() || name == "." || name == ".." || name.find('/') != string::npos)
    {
        cout << command << ": invalid name '" << name << "'" << endl;
        return false;
    }
    return true;
}

bool LinkedList::mkdir(string name, Folder *currentParent)
{
    if (!validName(name, "mkdir"))
        return false;
    if (checkDuplicate(name))
    {
        cout << "mkdir: cannot create directory '" << name << "': File exists" << endl;
        return false;
    }

    Folder *newFolder = new Folder(name, currentParent);
    insert(newFolder, currentParent);
    return true;
}

bool LinkedList::touch(string name, Folder *currentParent)
{
    if (!validName(name, "touch"))
        return false;
    if (checkDuplicate(name))
        return false;

    File *newFile = new File(name, currentParent);
    insert(newFile, currentParent);
    return true;
}

bool LinkedList::checkDuplicate(string name)
{
    return find(name) != nullptr;
}

Node *LinkedList::find(string name) const
{
    for (Node *current = head; current != nullptr; current = current->getNext())
    {
        if (current->getName() == name)
            return current;
    }
    return nullptr;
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

Node *LinkedList::detach(string name)
{
    Node *current = find(name);
    if (current == nullptr)
        return nullptr;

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

    current->setNext(nullptr);
    current->setPrevious(nullptr);
    return current;
}

Node *LinkedList::remove(string name)
{
    Node *current = find(name);
    if (current == nullptr)
    {
        cout << "rm: cannot remove '" << name << "': No such file or directory" << endl;
        return nullptr;
    }

    if (current->getIsFolder() == true)
    {
        Folder *folder = dynamic_cast<Folder *>(current);
        if (folder == nullptr)
        {
            cerr << "Error: node is marked as a folder but is not a Folder object." << endl;
            return nullptr;
        }

        cout << "This folder contains:" << endl;
        folder->children.ls();
        cout << "Are you sure you want to delete? (y/N): ";
        string answer;
        getline(cin, answer);
        if (answer != "y" && answer != "Y")
            return nullptr;
    }

    return detach(name);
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
    if (head != nullptr)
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

    while (fast != nullptr)
    {
        fast = fast->getNext();
        if (fast != nullptr)
        {
            slow = slow->getNext();
            fast = fast->getNext();
        }
    }

    *frontRef = source;
    *backRef = slow->getNext();
    slow->setNext(nullptr);
    if (*backRef != nullptr)
        (*backRef)->setPrevious(nullptr);
}

Node *LinkedList::mergeSort(Node *nodeHead, bool (LinkedList::*compare)(Node *, Node *))
{
    if (nodeHead == nullptr || nodeHead->getNext() == nullptr)
    {
        return nodeHead;
    }

    Node *a;
    Node *b;

    split(nodeHead, &a, &b);

    a = mergeSort(a, compare);
    b = mergeSort(b, compare);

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

Node *LinkedList::getHead() const
{
    return head;
}

bool LinkedList::rename(string oldName, string newName)
{
    Node *target = find(oldName);
    if (target == nullptr)
    {
        cout << "mv: cannot stat '" << oldName << "': No such file or directory" << endl;
        return false;
    }

    if (!validName(newName, "mv"))
        return false;
    if (oldName == newName)
    {
        cout << "mv: '" << oldName << "' and '" << newName << "' are the same file" << endl;
        return false;
    }

    Node *existing = find(newName);
    if (existing != nullptr && existing != target)
    {
        cout << "mv: cannot rename '" << oldName << "' to '" << newName << "': File exists" << endl;
        return false;
    }

    target->setName(newName);
    return true;
}

bool LinkedList::copy(string name, string newName)
{
    Node *source = find(name);
    if (source == nullptr)
    {
        cout << "cp: cannot stat '" << name << "': No such file or directory" << endl;
        return false;
    }
    if (!validName(newName, "cp"))
        return false;
    if (checkDuplicate(newName))
    {
        cout << "cp: cannot create '" << newName << "': File exists" << endl;
        return false;
    }

    Folder *parent = source->getParent();
    Node *clone = nullptr;
    if (Folder *sourceFolder = dynamic_cast<Folder *>(source))
        clone = new Folder(*sourceFolder);
    else if (File *sourceFile = dynamic_cast<File *>(source))
        clone = new File(*sourceFile);
    if (clone == nullptr)
        return false;

    clone->setName(newName);
    insert(clone, parent);
    return true;
}

void LinkedList::cat(string name) const
{
    Node *target = find(name);
    if (target == nullptr)
    {
        cout << "cat: " << name << ": No such file or directory" << endl;
        return;
    }
    File *file = dynamic_cast<File *>(target);
    if (file == nullptr)
    {
        cout << "cat: " << name << ": Is a directory" << endl;
        return;
    }
    cout << file->getContent() << endl;
}

bool LinkedList::write(string name, string content) const
{
    Node *target = find(name);
    if (target == nullptr)
    {
        cout << "write: " << name << ": No such file or directory" << endl;
        return false;
    }
    File *file = dynamic_cast<File *>(target);
    if (file == nullptr)
    {
        cout << "write: " << name << ": Is a directory" << endl;
        return false;
    }
    file->setContent(content);
    return true;
}

bool LinkedList::append(string name, string content) const
{
    Node *target = find(name);
    if (target == nullptr)
    {
        cout << "append: " << name << ": No such file or directory" << endl;
        return false;
    }
    File *file = dynamic_cast<File *>(target);
    if (file == nullptr)
    {
        cout << "append: " << name << ": Is a directory" << endl;
        return false;
    }
    file->setContent(file->getContent() + content);
    return true;
}
