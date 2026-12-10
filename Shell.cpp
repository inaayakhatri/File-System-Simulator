#include "Shell.h"
#include "Folder.h"
#include "File.h"
#include "Search.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <iterator>

Shell::Shell(string rootName)
    : tree(rootName), username(rootName), running(true), historyCount(0) {}

string Shell::prompt() const
{
    return username + ":" + tree.pwd() + "$ ";
}

bool Shell::isRunning() const
{
    return running;
}

Tree &Shell::getTree()
{
    return tree;
}

void Shell::run()
{
    running = true;
    string line;
    while (running)
    {
        cout << prompt();
        if (!getline(cin, line))
            break;
        execute(line);
    }
}

void Shell::execute(const string &line)
{
    size_t i = 0;
    size_t length = line.size();

    while (i < length && line[i] == ' ')
        i++;
    size_t start = i;
    while (i < length && line[i] != ' ')
        i++;
    string command = line.substr(start, i - start);

    if (command.empty())
        return;

    addToHistory(line);

    size_t afterCommand = i;

    string args[MAX_ARGS];
    int argCount = 0;
    while (argCount < MAX_ARGS)
    {
        while (i < length && line[i] == ' ')
            i++;
        if (i >= length)
            break;
        start = i;
        while (i < length && line[i] != ' ')
            i++;
        args[argCount++] = line.substr(start, i - start);
    }

    string rest;
    {
        size_t k = afterCommand;
        while (k < length && line[k] == ' ')
            k++;
        while (k < length && line[k] != ' ')
            k++;
        while (k < length && line[k] == ' ')
            k++;
        rest = line.substr(k);
    }

    dispatch(command, args, argCount, rest);
    autosave();
}

void Shell::dispatch(string command, string args[], int argCount, string rest)
{
    Folder *current = tree.getCurrent();

    if (command == "exit" || command == "quit")
    {
        running = false;
    }
    else if (command == "mkdir")
    {
        if (argCount >= 1)
        {
            if (current->addFolder(args[0], current))
            {
                ActionRecord record;
                record.type = ACT_MKDIR;
                record.parentPath = tree.pwd();
                record.name = args[0];
                recordAction(record);
            }
        }
        else
            cout << "mkdir: missing folder name" << endl;
    }
    else if (command == "touch")
    {
        if (argCount >= 1)
        {
            if (current->addFile(args[0], current))
            {
                ActionRecord record;
                record.type = ACT_TOUCH;
                record.parentPath = tree.pwd();
                record.name = args[0];
                recordAction(record);
            }
        }
        else
            cout << "touch: missing file name" << endl;
    }
    else if (command == "ls")
    {
        if (argCount >= 1 && args[0] == "-s")
            current->children.ls_size();
        else
            current->children.ls();
    }
    else if (command == "cd")
    {
        if (argCount >= 1)
            tree.cd(args[0]);
        else
            tree.cd();
    }
    else if (command == "cat")
    {
        if (argCount >= 1)
            current->children.cat(args[0]);
        else
            cout << "cat: missing operand" << endl;
    }
    else if (command == "write")
    {
        if (argCount >= 1)
        {
            File *file = dynamic_cast<File *>(current->children.find(args[0]));
            string before = (file != nullptr) ? file->getContent() : "";

            if (current->children.write(args[0], rest))
            {
                ActionRecord record;
                record.type = ACT_WRITE;
                record.parentPath = tree.pwd();
                record.name = args[0];
                record.oldContent = before;
                record.newContent = rest;
                recordAction(record);
            }
        }
        else
            cout << "write: missing operand" << endl;
    }
    else if (command == "append")
    {
        if (argCount >= 1)
        {
            File *file = dynamic_cast<File *>(current->children.find(args[0]));
            string before = (file != nullptr) ? file->getContent() : "";

            if (current->children.append(args[0], rest))
            {
                ActionRecord record;
                record.type = ACT_APPEND;
                record.parentPath = tree.pwd();
                record.name = args[0];
                record.oldContent = before;
                record.newContent = rest;
                recordAction(record);
            }
        }
        else
            cout << "append: missing operand" << endl;
    }
    else if (command == "rm")
    {
        if (argCount >= 1)
        {
            Node *removed = current->children.remove(args[0]);
            if (removed != nullptr)
            {
                sendToBin(removed, tree.pwd(), args[0]);

                ActionRecord record;
                record.type = ACT_RM;
                record.parentPath = tree.pwd();
                record.name = args[0];
                record.removedNode = removed;
                recordAction(record);
            }
        }
        else
            cout << "rm: missing operand" << endl;
    }
    else if (command == "rename" || command == "mv")
    {
        if (argCount >= 2)
        {
            if (current->children.rename(args[0], args[1]))
            {
                ActionRecord record;
                record.type = ACT_RENAME;
                record.parentPath = tree.pwd();
                record.oldName = args[0];
                record.name = args[1];
                recordAction(record);
            }
        }
        else
            cout << command << ": missing operand" << endl;
    }
    else if (command == "cp")
    {
        if (argCount >= 2)
        {
            if (current->children.copy(args[0], args[1]))
            {
                ActionRecord record;
                record.type = ACT_CP;
                record.parentPath = tree.pwd();
                record.oldName = args[0];
                record.name = args[1];
                recordAction(record);
            }
        }
        else
            cout << "cp: missing operand" << endl;
    }
    else if (command == "find")
    {
        string name, mode = "-bfs", where;
        for (int i = 0; i < argCount; i++)
        {
            if (args[i] == "-bfs" || args[i] == "-dfs")
                mode = args[i];
            else if (name.empty())
                name = args[i];
            else
                where = args[i];
        }
        Folder *start = where.empty() ? current : tree.resolve(where);
        if (name.empty())
            cout << "find: usage: find <name> [-bfs|-dfs] [folder]" << endl;
        else if (start == nullptr)
            cout << "find: no such folder: " << where << endl;
        else if ((mode == "-dfs" ? findDfs(start, name) : findBfs(start, name)) == 0)
            cout << "find: no matches for '" << name << "'" << endl;
    }
    else if (command == "pwd")
    {
        cout << tree.pwd() << endl;
    }
    else if (command == "tree")
    {
        tree.tree();
    }
    else if (command == "save")
    {
        if (argCount >= 1)
            saveTree(args[0]);
        else
            cout << "save: missing file name" << endl;
    }
    else if (command == "load")
    {
        if (argCount >= 1)
            loadTree(args[0]);
        else
            cout << "load: missing file name" << endl;
    }
    else if (command == "import")
    {
        if (argCount >= 1)
            importFile(args[0], argCount >= 2 ? args[1] : "");
        else
            cout << "import: missing disk file path" << endl;
    }
    else if (command == "export")
    {
        if (argCount >= 2)
            exportFile(args[0], args[1]);
        else
            cout << "export: usage: export <name> <disk path>" << endl;
    }
    else if (command == "restore")
    {
        restore(argCount >= 1 ? args[0] : "");
    }
    else if (command == "bin")
    {
        bin.list();
    }
    else if (command == "undo")
    {
        undo();
    }
    else if (command == "redo")
    {
        redo();
    }
    else if (command == "history")
    {
        showHistory();
    }
    else if (command == "help")
    {
        help();
    }
    else
    {
        cout << "Unknown command: " << command << endl;
    }
}

void Shell::recordAction(const ActionRecord &record)
{
    pushUndo(record);
    clearRedoStack();
}

void Shell::pushUndo(const ActionRecord &record)
{
    undoStack.push(record);
}

void Shell::clearRedoStack()
{
    redoStack.clear();
}

void Shell::sendToBin(Node *node, const string &parentPath, const string &name)
{
    Node *evicted = bin.enqueue(node, parentPath, name);
    if (evicted != nullptr)
    {
        cout << "(bin full: '" << evicted->getName() << "' permanently deleted)" << endl;
        undoStack.forgetNode(evicted);
        redoStack.forgetNode(evicted);
        delete evicted;
    }
}

bool Shell::saveTree(const string &path)
{
    if (!tree.saveToFile(path))
    {
        cout << "save: cannot write '" << path << "'" << endl;
        return false;
    }
    cout << "saved tree to " << path << endl;
    return true;
}

bool Shell::loadTree(const string &path)
{
    if (!tree.loadFromFile(path))
    {
        cout << "load: cannot load '" << path << "' (missing or not a valid save file)" << endl;
        return false;
    }

    undoStack.clear();
    redoStack.clear();
    bin.clear();
    cout << "loaded tree from " << path << endl;
    autosave();
    return true;
}

void Shell::importFile(const string &realPath, const string &name)
{
    namespace fs = std::filesystem;

    error_code ec;
    if (!fs::is_regular_file(realPath, ec))
    {
        cout << "import: '" << realPath << "' is not a readable file" << endl;
        return;
    }

    string fileName = name.empty() ? fs::path(realPath).filename().string() : name;
    for (size_t i = 0; i < fileName.size(); i++)
        if (fileName[i] == ' ' || fileName[i] == '/')
            fileName[i] = '_';
    if (fileName.empty())
    {
        cout << "import: cannot work out a file name" << endl;
        return;
    }

    Folder *current = tree.getCurrent();
    if (current->children.find(fileName) != nullptr)
    {
        cout << "import: '" << fileName << "' already exists here" << endl;
        return;
    }

    ifstream in(realPath, ios::binary);
    if (!in)
    {
        cout << "import: cannot open '" << realPath << "'" << endl;
        return;
    }
    string content((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());

    current->children.insert(new File(fileName, current, content), current);

    ActionRecord record;
    record.type = ACT_TOUCH;
    record.parentPath = tree.pwd();
    record.name = fileName;
    recordAction(record);

    cout << "imported " << fileName << " (" << content.size() << " bytes)" << endl;
}

void Shell::exportFile(const string &name, const string &realPath)
{
    namespace fs = std::filesystem;

    File *file = dynamic_cast<File *>(tree.getCurrent()->children.find(name));
    if (file == nullptr)
    {
        cout << "export: '" << name << "' is not a file in this folder" << endl;
        return;
    }

    error_code ec;
    if (fs::exists(realPath, ec))
    {
        cout << "export: '" << realPath << "' already exists, refusing to overwrite" << endl;
        return;
    }

    ofstream out(realPath, ios::binary);
    if (!out)
    {
        cout << "export: cannot write '" << realPath << "'" << endl;
        return;
    }
    const string content = file->getContent();
    out.write(content.data(), content.size());
    if (!out)
    {
        cout << "export: failed while writing '" << realPath << "'" << endl;
        return;
    }
    cout << "exported " << name << " to " << realPath << " (" << content.size() << " bytes)" << endl;
}

void Shell::restore(const string &name)
{
    BinEntry entry;
    if (!bin.peekByName(name, entry))
    {
        cout << "restore: " << (name.empty() ? "bin is empty" : "'" + name + "' is not in the bin") << endl;
        return;
    }

    Folder *where = tree.resolve(entry.originalPath);
    if (where == nullptr)
    {
        cout << "restore: original folder " << entry.originalPath << " no longer exists" << endl;
        return;
    }
    if (where->children.find(entry.name) != nullptr)
    {
        cout << "restore: '" << entry.name << "' already exists in " << entry.originalPath << endl;
        return;
    }

    bin.extract(entry.node, entry);
    where->children.insert(entry.node, where);
    undoStack.forgetNode(entry.node);
    redoStack.forgetNode(entry.node);
    cout << "restored " << entry.name << " to " << entry.originalPath << endl;
}

void Shell::leaveIfInside(Node *detached)
{
    if (detached == nullptr)
        return;
    for (Node *walk = tree.getCurrent(); walk != nullptr; walk = walk->getParent())
    {
        if (walk == detached)
        {
            tree.resetToRoot();
            cout << "(current folder was removed, back to /)" << endl;
            return;
        }
    }
}

string Shell::describe(const ActionRecord &record)
{
    switch (record.type)
    {
    case ACT_MKDIR:
        return "mkdir " + record.name;
    case ACT_TOUCH:
        return "touch " + record.name;
    case ACT_RM:
        return "rm " + record.name;
    case ACT_RENAME:
        return "rename " + record.oldName + " -> " + record.name;
    case ACT_WRITE:
        return "write " + record.name;
    case ACT_APPEND:
        return "append " + record.name;
    case ACT_CP:
        return "cp " + record.oldName + " " + record.name;
    }
    return "?";
}

void Shell::undo()
{
    if (undoStack.isEmpty())
    {
        cout << "undo: nothing to undo" << endl;
        return;
    }

    ActionRecord record = undoStack.pop();

    Folder *where = tree.resolve(record.parentPath);
    if (where == nullptr)
    {
        cout << "undo: cannot find " << record.parentPath << endl;
        record.release();
        return;
    }

    switch (record.type)
    {
    case ACT_MKDIR:
    case ACT_TOUCH:
    case ACT_CP:
        record.removedNode = where->children.detach(record.name);
        leaveIfInside(record.removedNode);
        break;

    case ACT_RM:
    {
        if (record.removedNode == nullptr || !bin.contains(record.removedNode))
        {
            cout << "undo: '" << record.name << "' is no longer in the bin (deleted or restored)" << endl;
            return;
        }
        if (where->children.find(record.name) != nullptr)
        {
            cout << "undo: '" << record.name << "' already exists in " << record.parentPath << endl;
            undoStack.push(record);
            return;
        }
        BinEntry taken;
        bin.extract(record.removedNode, taken);
        where->children.insert(record.removedNode, where);
        break;
    }

    case ACT_RENAME:
        where->children.rename(record.name, record.oldName);
        break;

    case ACT_WRITE:
    case ACT_APPEND:
        where->children.write(record.name, record.oldContent);
        break;
    }

    redoStack.push(record);
    cout << "undone: " << describe(record) << endl;
}

void Shell::redo()
{
    if (redoStack.isEmpty())
    {
        cout << "redo: nothing to redo" << endl;
        return;
    }

    ActionRecord record = redoStack.pop();

    Folder *where = tree.resolve(record.parentPath);
    if (where == nullptr)
    {
        cout << "redo: cannot find " << record.parentPath << endl;
        record.release();
        return;
    }

    switch (record.type)
    {
    case ACT_MKDIR:
    case ACT_TOUCH:
    case ACT_CP:
        where->children.insert(record.removedNode, where);
        record.removedNode = nullptr;
        break;

    case ACT_RM:
        record.removedNode = where->children.detach(record.name);
        if (record.removedNode != nullptr)
        {
            leaveIfInside(record.removedNode);
            sendToBin(record.removedNode, record.parentPath, record.name);
        }
        break;

    case ACT_RENAME:
        where->children.rename(record.oldName, record.name);
        break;

    case ACT_WRITE:
        where->children.write(record.name, record.newContent);
        break;

    case ACT_APPEND:
        where->children.write(record.name, record.oldContent + record.newContent);
        break;
    }

    pushUndo(record);
    cout << "redone: " << describe(record) << endl;
}

void Shell::addToHistory(const string &line)
{
    history[historyCount % MAX_HISTORY] = line;
    historyCount++;
}

void Shell::showHistory() const
{
    int shown = historyCount < MAX_HISTORY ? historyCount : MAX_HISTORY;
    int startNumber = historyCount - shown + 1;
    int startIndex = (historyCount - shown) % MAX_HISTORY;
    for (int offset = 0; offset < shown; offset++)
    {
        int index = (startIndex + offset) % MAX_HISTORY;
        cout << "  " << (startNumber + offset) << "  " << history[index] << endl;
    }
}

void Shell::help() const
{
    cout << "Available commands:" << endl;
    cout << "  mkdir <name>          Create a new folder in the current directory" << endl;
    cout << "  touch <name>          Create a new empty file in the current directory" << endl;
    cout << "  ls                    List the contents of the current directory" << endl;
    cout << "  ls -s                 List the contents sorted by size" << endl;
    cout << "  cd <path>             Move into a folder (supports names, 'a/b/c', '..', '.', and absolute paths starting with '/')" << endl;
    cout << "  cd                    With no argument, move back to the root directory" << endl;
    cout << "  find <name> [-bfs|-dfs] [folder]  Search for a file or folder by its exact name below a folder (default: breadth-first)" << endl;
    cout << "  pwd                   Print the current folder's path" << endl;
    cout << "  tree                  Print the folder tree from the root" << endl;
    cout << "  cat <name>            Print a file's contents" << endl;
    cout << "  write <name> <text>   Replace a file's contents with text" << endl;
    cout << "  append <name> <text>  Append text to a file's contents" << endl;
    cout << "  rm <name>             Move a file or folder to the recycle bin (holds " << BIN_CAPACITY << "; the oldest is deleted for good when full)" << endl;
    cout << "  restore [name]        Restore an item from the bin (the latest one if no name)" << endl;
    cout << "  bin                   List the recycle bin" << endl;
    cout << "  rename <old> <new>    Rename a file or folder" << endl;
    cout << "  mv <old> <new>        Same as rename" << endl;
    cout << "  cp <name> <newname>   Copy a file or folder under a new name" << endl;
    cout << "  save <file>           Save the whole tree to a file on disk" << endl;
    cout << "  load <file>           Replace the tree with one saved earlier (clears undo/redo and the bin)" << endl;
    cout << "  import <path> [name]  Copy a real file from disk into the current folder" << endl;
    cout << "  export <name> <path>  Write a file from the current folder out to disk (won't overwrite)" << endl;
    cout << "  undo                  Reverse the last change" << endl;
    cout << "  redo                  Re-apply the last undone change" << endl;
    cout << "  history               Show previously entered commands" << endl;
    cout << "  help                  Show this list of commands" << endl;
    cout << "  exit, quit            Exit the program" << endl;
}
