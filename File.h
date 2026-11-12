#pragma once
#include "Node.h"

class File : public Node
{
    string content;
    int size;

public:
    File(string n, Folder *p = nullptr, string c = "", int s = 0);

    string getContent() const;
    void setContent(string c);
    int getSize() const;
    void setSize(int s);

    File()
};