#include "Shell.h"
#include <iostream>
#include <string>
#include <filesystem>

using namespace std;

int main()
{
    string username;
    cout << "Enter your username: ";
    getline(cin, username);

    Shell shell(username);

    std::error_code ec;
    std::filesystem::path exe = std::filesystem::read_symlink("/proc/self/exe", ec);
    if (!ec)
        shell.enableAutosave((exe.parent_path() / ".." / "filesystem.txt").lexically_normal().string());

    shell.run();
}