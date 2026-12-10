#pragma once
#include <string>
#include "Tree.h"
#include "ActionStack.h"
#include "RecycleBin.h"

using namespace std;

const int MAX_ARGS = 8;
const int MAX_HISTORY = 50;

class Shell
{
    Tree tree;
    string username;
    bool running;
    string history[MAX_HISTORY];
    int historyCount;

    ActionStack undoStack;
    ActionStack redoStack;

    void dispatch(string command, string args[], int argCount, string rest);
    void help() const;
    void addToHistory(const string &line);
    void showHistory() const;

    void recordAction(const ActionRecord &record);
    void pushUndo(const ActionRecord &record);
    void clearRedoStack();
    void undo();
    void redo();
    void leaveIfInside(Node *detached);

    RecycleBin bin;
    void sendToBin(Node *node, const string &parentPath, const string &name);
    void restore(const string &name);

    void importFile(const string &realPath, const string &name);
    void exportFile(const string &name, const string &realPath);
    static string describe(const ActionRecord &record);

    string autosavePath;
    bool saveSession(const string &path) const;
    bool loadSession(const string &path);

public:
    Shell(string rootName);

    void run();
    void execute(const string &line);
    string prompt() const;
    bool isRunning() const;
    Tree &getTree();

    void enableAutosave(const string &path);
    void autosave();

    bool saveTree(const string &path);
    bool loadTree(const string &path);
};
