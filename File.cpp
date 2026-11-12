#include "File.h"

File::File(string n, Folder *p, string c, int s) : Node(n, false, p)
{
    content = c;
    size = s;
}

string File::getContent() const { return content; }
void File::setContent(string c) { content = c; }
int File::getSize() const { return size; }
void File::setSize(int s) { size = s; }