cmake_minimum_required(VERSION 3.16)
project(FileSystemSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_library(fscore STATIC
    Shell.cpp
    Node.cpp
    File.cpp
    Folder.cpp
    LinkedList.cpp
    Tree.cpp
    ActionRecord.cpp
    ActionStack.cpp
    StackNode.cpp
    RecycleBin.cpp
    BinEntry.cpp
    Search.cpp
    Session.cpp
)

add_executable(filesystem_cli main.cpp)
target_link_libraries(filesystem_cli PRIVATE fscore)

qt_add_executable(filesystem
    gui_main.cpp
    MainWindow.cpp
)
target_link_libraries(filesystem PRIVATE fscore Qt6::Widgets)
