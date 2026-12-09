#include "core/FileStorage.h"

namespace swu {

bool FileStorage::loadFromFile(const std::string& filePath, CampusGraph& graph, std::string& errMsg) {
    // TODO: 按 '|' 分隔解析 data/campus_data.txt 并填充 graph
    (void)filePath;
    (void)graph;
    errMsg = "FileStorage::loadFromFile 尚未实现";
    return false;
}

bool FileStorage::saveToFile(const std::string& filePath, const CampusGraph& graph, std::string& errMsg) {
    // TODO: 将 graph 中的景点与无向边写回文本文件
    (void)filePath;
    (void)graph;
    errMsg = "FileStorage::saveToFile 尚未实现";
    return false;
}

}  // namespace swu
