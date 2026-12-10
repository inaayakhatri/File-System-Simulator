#pragma once
#include <string>
#include <iosfwd>
#include "Folder.h"

class File;

class Tree
{
    Folder *root;
    Folder *current;

    string buildPath(Folder *folder) const;
    void printSubtree(Node *node, int depth) const;

    static void writeNode(ostream &out, Node *node);
    static bool readChildren(istream &in, Folder *folder);
    static File *readFile(istream &in, const string &rest);

    public:
        ~Tree();
        Tree(const Tree &) = delete;
        Tree &operator=(const Tree &) = delete;

        void cd(string path);
        void cd();

        Tree(string name);
        void tree();
        string pwd() const;
        Folder *getCurrent() const;
        Folder *getRoot() const;
        Folder *resolve(string path) const;
        void resetToRoot();
        bool saveToFile(string path) const;
        void adopt(Folder *newRoot);
        static void writeSubtree(ostream &out, Node *node);
        static Node *readSubtree(istream &in);
        bool loadFromFile(string path);
};
