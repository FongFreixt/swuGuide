#include "CampusGraph.h"
#include "FileStorage.h"
#include "MenuUI.h"

#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    swu::CampusGraph graph;
    std::string errMsg;
    swu::FileStorage::loadFromFile("data/campus_data.txt", graph, errMsg);

    swu::MenuUI ui(graph, "data/campus_data.txt");
    ui.run();
    return 0;
}
