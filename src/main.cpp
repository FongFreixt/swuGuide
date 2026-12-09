#include "core/CampusGraph.h"
#include "core/FileStorage.h"
#include "server/HttpServer.h"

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

    const std::string dataPath = "data/campus_data.txt";
    swu::CampusGraph graph;
    std::string errMsg;

    if (!swu::FileStorage::loadFromFile(dataPath, graph, errMsg)) {
        std::cout << "[提示] " << errMsg << "\n";
    }

    swu::HttpServer server(graph, dataPath, "web");
    server.start("127.0.0.1", 8080);
    return 0;
}
