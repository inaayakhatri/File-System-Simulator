#pragma once
#include "Node.h"

class File : public Node
{
    string content;

public:
    File(string n, Folder *p = nullptr, string c = "");

    string getContent() const;
    void setContent(string c);

    int getSize() const override { return content.size(); }
};