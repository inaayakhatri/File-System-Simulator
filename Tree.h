#pragma once
#include <string>
#include "Folder.h"

class Tree
{
    Folder *root;
    Folder *current;

    public:
        void cd(string name);
        void cd();

        void cd2dots();
        Tree(string name);
        void tree();
};