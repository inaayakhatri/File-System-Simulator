#include "Tree.h"
#include <iostream>
#include <fstream>
#include "File.h"
#include "Folder.h"

Tree::Tree(string name)
{
    root = new Folder(name);
    current = root;
}

Tree::~Tree()
{
    delete root;
}

Folder *Tree::getCurrent() const
{
    return current;
}

Folder *Tree::getRoot() const
{
    return root;
}

void Tree::cd()
{
    current = root;
}

void Tree::cd(string path)
{
    Folder *target = (!path.empty() && path[0] == '/') ? root : current;

    size_t i = (!path.empty() && path[0] == '/') ? 1 : 0;
    size_t length = path.size();

    while (i < length)
    {
        while (i < length && path[i] == '/')
            i++;
        size_t start = i;
        while (i < length && path[i] != '/')
            i++;
        string segment = path.substr(start, i - start);

        if (segment.empty() || segment == ".")
            continue;

        if (segment == "..")
        {
            if (target->getParent() != nullptr)
                target = target->getParent();
            continue;
        }

        Node *match = target->children.find(segment);
        if (match == nullptr)
        {
            cout << "cd: " << segment << ": No such file or directory" << endl;
            return;
        }

        Folder *matchFolder = dynamic_cast<Folder *>(match);
        if (matchFolder == nullptr)
        {
            cout << "cd: " << segment << ": Not a directory" << endl;
            return;
        }

        target = matchFolder;
    }

    current = target;
}

Folder *Tree::resolve(string path) const
{
    Folder *target = (!path.empty() && path[0] == '/') ? root : current;

    size_t i = (!path.empty() && path[0] == '/') ? 1 : 0;
    size_t length = path.size();

    while (i < length)
    {
        while (i < length && path[i] == '/')
            i++;
        size_t start = i;
        while (i < length && path[i] != '/')
            i++;
        string segment = path.substr(start, i - start);

        if (segment.empty() || segment == ".")
            continue;

        if (segment == "..")
        {
            if (target->getParent() != nullptr)
                target = target->getParent();
            continue;
        }

        Folder *matchFolder = dynamic_cast<Folder *>(target->children.find(segment));
        if (matchFolder == nullptr)
            return nullptr;

        target = matchFolder;
    }

    return target;
}

void Tree::resetToRoot()
{
    current = root;
}

string Tree::buildPath(Folder *folder) const
{
    if (folder == root)
        return "/";

    string parentPath = buildPath(folder->getParent());
    if (parentPath == "/")
        return "/" + folder->getName();
    return parentPath + "/" + folder->getName();
}

string Tree::pwd() const
{
    return buildPath(current);
}

void Tree::printSubtree(Node *node, int depth) const
{
    for (int i = 0; i < depth; i++)
        cout << "  ";
    cout << (node->getIsFolder() ? "[" + node->getName() + "]" : node->getName()) << endl;

    Folder *folder = dynamic_cast<Folder *>(node);
    if (folder != nullptr)
        for (Node *child = folder->children.getHead(); child != nullptr; child = child->getNext())
            printSubtree(child, depth + 1);
}

void Tree::tree()
{
    printSubtree(root, 0);
}

void Tree::writeNode(ostream &out, Node *node)
{
    if (Folder *folder = dynamic_cast<Folder *>(node))
    {
        out << "D " << folder->getName() << "\n";
        for (Node *child = folder->children.getHead(); child != nullptr; child = child->getNext())
            writeNode(out, child);
        out << "E\n";
    }
    else if (File *file = dynamic_cast<File *>(node))
    {
        const string content = file->getContent();
        out << "F " << file->getName() << " " << content.size() << "\n";
        out << content << "\n";
    }
}

bool Tree::saveToFile(string path) const
{
    ofstream out(path, ios::binary | ios::trunc);
    if (!out)
        return false;

    out << "DSFS1\n";
    writeNode(out, root);
    out.flush();
    return static_cast<bool>(out);
}

File *Tree::readFile(istream &in, const string &rest)
{
    size_t split = rest.rfind(' ');
    if (split == string::npos || split == 0)
        return nullptr;

    string name = rest.substr(0, split);
    size_t length;
    try
    {
        length = stoul(rest.substr(split + 1));
    }
    catch (...)
    {
        return nullptr;
    }
    if (name.find('/') != string::npos || length > (1u << 28))
        return nullptr;

    string content(length, '\0');
    in.read(&content[0], length);
    if (static_cast<size_t>(in.gcount()) != length || in.get() != '\n')
        return nullptr;

    return new File(name, nullptr, content);
}

void Tree::writeSubtree(ostream &out, Node *node)
{
    writeNode(out, node);
}

Node *Tree::readSubtree(istream &in)
{
    string line;
    if (!getline(in, line) || line.size() < 3 || line[1] != ' ')
        return nullptr;
    string rest = line.substr(2);

    if (line[0] == 'D')
    {
        if (rest.empty() || rest.find('/') != string::npos)
            return nullptr;
        Folder *folder = new Folder(rest);
        if (!readChildren(in, folder))
        {
            delete folder;
            return nullptr;
        }
        return folder;
    }
    if (line[0] == 'F')
        return readFile(in, rest);
    return nullptr;
}

void Tree::adopt(Folder *newRoot)
{
    delete root;
    root = newRoot;
    current = root;
}

bool Tree::readChildren(istream &in, Folder *folder)
{
    string line;
    while (getline(in, line))
    {
        if (line == "E")
            return true;
        if (line.size() < 3 || line[1] != ' ')
            return false;

        char type = line[0];
        string rest = line.substr(2);

        if (type == 'D')
        {
            if (rest.empty() || rest.find('/') != string::npos || folder->children.find(rest) != nullptr)
                return false;
            Folder *child = new Folder(rest, folder);
            folder->children.insert(child, folder);
            if (!readChildren(in, child))
                return false;
        }
        else if (type == 'F')
        {
            File *file = readFile(in, rest);
            if (file == nullptr)
                return false;
            if (folder->children.find(file->getName()) != nullptr)
            {
                delete file;
                return false;
            }
            folder->children.insert(file, folder);
        }
        else
            return false;
    }
    return false;
}

bool Tree::loadFromFile(string path)
{
    ifstream in(path, ios::binary);
    if (!in)
        return false;

    string line;
    if (!getline(in, line) || line != "DSFS1")
        return false;
    if (!getline(in, line) || line.size() < 3 || line.substr(0, 2) != "D ")
        return false;

    Folder *newRoot = new Folder(root->getName());
    if (!readChildren(in, newRoot))
    {
        delete newRoot;
        return false;
    }

    delete root;
    root = newRoot;
    current = root;
    return true;
}
