#include "File.h"

File::File(string n, Folder *p, string c) : Node(n, false, p)
{
    content = c;
}

string File::getContent() const { return content; }
void File::setContent(string c) { content = c; }