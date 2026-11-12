#include "Folder.h"
#include <iostream>
#include <string>

using namespace std;

int main()
{
    string username;
    cout << "Enter your username: ";
    cin >> username;
    Folder root(username, nullptr);

    Folder *current = &root;

    cout << current->getName() << " ---" << endl;

    current->children.mkdir("documents", current);
    current->children.mkdir("downloads", current);
    current->children.touch("readme.txt", current);

    // cout << "Contents of '" << current->getName() << "':" << endl;
    // current->children.ls();
}