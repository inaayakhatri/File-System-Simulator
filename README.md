# 🌸 File System Simulator

A small file system built from scratch in C++, with both a terminal shell and a graphical (Qt) interface. You can create folders and files, move around, search, delete, restore, undo and redo, and everything is saved between sessions.

I built it as my Data Structures and Algorithms project, to use the concepts from the course in one program and to practise designing its structure.

## ✨ Features

- Create, rename, copy and delete files and folders
- View, write and append file contents
- Navigate with relative or absolute paths, and print the whole folder tree
- List contents alphabetically or by size
- Search by exact name using BFS or DFS
- Recycle bin with restore
- Undo and redo
- Save and load the file system, with autosave
- Import real files from disk and export them back
- Command history

## 🧠 Data structures and algorithms

| Concept | Where it's used | Why |
|---|---|---|
| **Tree** | The file system itself | Folders hold files and more folders, which is a natural hierarchy |
| **Doubly linked list** | The contents of each folder | Items can be added and removed without shifting the others |
| **Merge sort** | Sorting a folder by name or size | O(n log n), and it sorts a linked list by relinking nodes |
| **Breadth-first search** | `find` (default) | Searches level by level, using a queue |
| **Depth-first search** | `find -dfs` | Follows one branch to the bottom before trying the next |
| **Two stacks** | Undo and redo | The most recent change is reversed first |
| **Circular queue** | Recycle bin | Holds 5 items; when full, the oldest is permanently deleted |
| **Circular array** | Command history | Keeps the last 50 commands in fixed space |

### How it fits together

I started by sketching the structure as a tree in a drawing app:

![Hand-drawn sketch of the folder tree](structure.png)

## 🚀 Getting started

### Requirements

- A C++17 compiler
- CMake 3.16 or newer
- Qt 6 (Widgets)

The project was built on Linux.

```bash
# Fedora
sudo dnf install gcc-c++ cmake qt6-qtbase-devel

# Ubuntu / Debian
sudo apt install g++ cmake qt6-base-dev
```

Qt 6 is required to configure the project, even if you only want the terminal version.

### Build

From the project folder:

```bash
cmake -S . -B build
cmake --build build -j
```

### Run

```bash
./build/filesystem        # graphical app
./build/filesystem_cli    # terminal shell
```

The graphical app can also open a tree you saved earlier:

```bash
./build/filesystem my_tree.txt
```

## 💻 Commands

These work in the terminal shell and in the graphical app's console.

| Command | What it does |
|---|---|
| `mkdir <name>` | Create a folder |
| `touch <name>` | Create an empty file |
| `ls` / `ls -s` | List contents / list sorted by size |
| `cd <path>` | Move to a folder (`a/b/c`, `..`, `.`, or `/absolute`) |
| `cd` | Go back to the root |
| `pwd` | Print the current path |
| `tree` | Print the folder tree |
| `find <name> [-bfs\|-dfs] [folder]` | Search for a file or folder |
| `cat <name>` | Print a file's contents |
| `write <name> <text>` | Replace a file's contents |
| `append <name> <text>` | Add text to a file |
| `rename <old> <new>` / `mv <old> <new>` | Rename a file or folder |
| `cp <name> <newname>` | Copy a file or folder |
| `rm <name>` | Move to the recycle bin |
| `restore [name]` | Restore an item (the latest if no name is given) |
| `bin` | Show the recycle bin |
| `undo` / `redo` | Undo or redo a change |
| `save <file>` / `load <file>` | Save the tree / load a saved tree (loading clears undo, redo and the bin) |
| `import <path> [name]` | Copy a real file into the current folder |
| `export <name> <path>` | Write a file out to disk (won't overwrite) |
| `history` | Show previous commands |
| `help` | List all commands |
| `exit` / `quit` | Leave the terminal shell |

### Example

```text
mkdir uni
cd uni
touch notes.txt
write notes.txt binary trees are cool
cat notes.txt
rm notes.txt
restore
```

## ⌨️ Keyboard shortcuts (graphical app)

| Shortcut | Action |
|---|---|
| `Ctrl+N` / `Ctrl+Shift+N` | New file / new folder |
| `F2` | Rename |
| `Ctrl+D` | Duplicate |
| `Delete` | Move to the recycle bin |
| `Ctrl+Z` / `Ctrl+Y` | Undo / redo |
| `Ctrl+F` | Find |
| `Alt+Up` / `Alt+Home` | Parent folder / root |
| `Ctrl+L` | Clear the console |
| `↑` / `↓` / `Tab` | In the console: previous command, next command, autocomplete |

## 💾 Saving

The session (tree, current folder, recycle bin, undo and redo stacks, and history) is saved automatically to `filesystem.txt` in the folder above the executable. With the build steps above, that is the project folder. Delete that file to start fresh.

## 📁 Project structure

| Files | Responsibility |
|---|---|
| `Node`, `File`, `Folder` | Items in the file system |
| `LinkedList` | Folder contents and sorting |
| `Tree` | Navigation, paths, saving and loading trees |
| `Search` | BFS and DFS |
| `ActionRecord`, `ActionStack`, `StackNode` | Undo and redo |
| `RecycleBin`, `BinEntry` | Recycle bin |
| `Shell`, `Session` | Commands and session saving |
| `main.cpp` | Terminal entry point |
| `MainWindow`, `gui_main.cpp` | Graphical interface |

## ⚠️ Limitations

- The file system is simulated: it only touches real files when you save, load, import, export or autosave.
- Names can't contain spaces or `/`.
- The recycle bin holds only 5 items.
