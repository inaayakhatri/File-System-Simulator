#include "Shell.h"
#include "Folder.h"
#include <fstream>
#include <filesystem>
#include <iostream>

static void writeString(ostream &out, const string &s)
{
    out << s.size() << ' ' << s << '\n';
}

static bool readString(istream &in, string &s)
{
    size_t length;
    if (!(in >> length) || length > 268435456 || in.get() != ' ')
        return false;
    s.assign(length, '\0');
    in.read(&s[0], length);
    if (static_cast<size_t>(in.gcount()) != length)
        return false;
    return in.get() == '\n';
}

static bool readHeader(istream &in, const char *word, size_t &count)
{
    string w;
    if (!(in >> w >> count) || w != word)
        return false;
    return in.get() == '\n';
}

static void writeStack(ostream &out, const char *word, const ActionStack &stack, const RecycleBin &bin)
{
    out << word << ' ' << stack.size() << '\n';

    for (int i = stack.size() - 1; i >= 0; i--)
    {
        const ActionRecord &r = stack.at(i);

        int link = -1;
        if (r.type == ACT_RM)
            link = bin.indexOf(r.removedNode);
        else if (r.removedNode != nullptr)
            link = -2;

        out << "R " << (int)r.type << ' ' << link << '\n';
        writeString(out, r.parentPath);
        writeString(out, r.name);
        writeString(out, r.oldName);
        writeString(out, r.oldContent);
        writeString(out, r.newContent);
        if (link == -2)
            Tree::writeSubtree(out, r.removedNode);
    }
}

static bool readStack(istream &in, const char *word, ActionStack &stack, const RecycleBin &bin)
{
    size_t count;
    if (!readHeader(in, word, count) || count > 1000000)
        return false;

    for (size_t i = 0; i < count; i++)
    {
        string r;
        int type, link;
        if (!(in >> r >> type >> link) || r != "R" || in.get() != '\n')
            return false;
        if (type < 0 || type > ACT_CP)
            return false;

        ActionRecord record;
        record.type = (ActionType)type;
        if (!readString(in, record.parentPath) || !readString(in, record.name) ||
            !readString(in, record.oldName) || !readString(in, record.oldContent) ||
            !readString(in, record.newContent))
            return false;

        if (link == -2)
        {
            record.removedNode = Tree::readSubtree(in);
            if (record.removedNode == nullptr)
                return false;
        }
        else if (link >= 0)
        {
            if (link >= bin.size())
                return false;
            record.removedNode = bin.at(link).node;
        }
        stack.push(record);
    }
    return true;
}

bool Shell::saveSession(const string &path) const
{
    ofstream out(path, ios::binary | ios::trunc);
    if (!out)
        return false;

    out << "DSSESSION1\n";
    writeString(out, tree.pwd());

    out << "TREE\n";
    Tree::writeSubtree(out, tree.getRoot());

    out << "BIN " << bin.size() << '\n';
    for (int i = 0; i < bin.size(); i++)
    {
        const BinEntry &entry = bin.at(i);
        writeString(out, entry.originalPath);
        writeString(out, entry.name);
        Tree::writeSubtree(out, entry.node);
    }

    writeStack(out, "UNDO", undoStack, bin);
    writeStack(out, "REDO", redoStack, bin);

    int shown = historyCount;
    if (shown > MAX_HISTORY)
        shown = MAX_HISTORY;
    out << "HISTORY " << shown << '\n';
    for (int i = 0; i < shown; i++)
        writeString(out, history[(historyCount - shown + i) % MAX_HISTORY]);

    out.flush();
    return (bool)out;
}

bool Shell::loadSession(const string &path)
{
    ifstream in(path, ios::binary);
    if (!in)
        return false;

    string first;
    getline(in, first);

    if (first == "DSFS1")
    {
        in.close();
        if (!tree.loadFromFile(path))
            return false;
        undoStack.clear();
        redoStack.clear();
        bin.clear();
        return true;
    }
    if (first != "DSSESSION1")
        return false;

    string cwd, word;
    if (!readString(in, cwd) || !(in >> word) || word != "TREE" || in.get() != '\n')
        return false;

    Node *rootNode = Tree::readSubtree(in);
    Folder *newRoot = dynamic_cast<Folder *>(rootNode);
    if (newRoot == nullptr)
    {
        delete rootNode;
        return false;
    }

    RecycleBin newBin;
    ActionStack newUndo, newRedo;
    string newHistory[MAX_HISTORY];
    size_t count = 0;

    bool ok = readHeader(in, "BIN", count) && count <= (size_t)BIN_CAPACITY;
    for (size_t i = 0; ok && i < count; i++)
    {
        string originalPath, name;
        ok = readString(in, originalPath) && readString(in, name);
        if (!ok)
            break;
        Node *node = Tree::readSubtree(in);
        if (node == nullptr)
            ok = false;
        else
            newBin.enqueue(node, originalPath, name);
    }

    ok = ok && readStack(in, "UNDO", newUndo, newBin);
    ok = ok && readStack(in, "REDO", newRedo, newBin);

    ok = ok && readHeader(in, "HISTORY", count) && count <= (size_t)MAX_HISTORY;
    for (size_t i = 0; ok && i < count; i++)
        ok = readString(in, newHistory[i]);

    if (!ok)
    {
        delete newRoot;
        return false;
    }

    tree.adopt(newRoot);
    bin.swap(newBin);
    undoStack.swap(newUndo);
    redoStack.swap(newRedo);

    historyCount = 0;
    for (size_t i = 0; i < count; i++)
        addToHistory(newHistory[i]);

    if (tree.resolve(cwd) != nullptr)
        tree.cd(cwd);
    return true;
}

void Shell::enableAutosave(const string &path)
{
    autosavePath = path;

    error_code ec;
    if (!filesystem::exists(path, ec))
        return;

    if (loadSession(path))
    {
        cout << "restored your previous session" << endl;
        return;
    }

    filesystem::rename(path, path + ".bad", ec);
    cout << "autosave: could not read " << path << ", moved it to " << path << ".bad" << endl;
}

void Shell::autosave()
{
    if (autosavePath.empty())
        return;

    string temp = autosavePath + ".tmp";
    error_code ec;
    if (!saveSession(temp))
    {
        filesystem::remove(temp, ec);
        return;
    }
    filesystem::rename(temp, autosavePath, ec);
}
