#pragma once

#include "CampusGraph.h"

#include <string>

namespace swu {

// 文件导入/导出模块
class FileStorage {
public:
    // 从文本文件加载景点与道路数据（格式见 data/campus_data.txt）
    static bool loadFromFile(const std::string& filePath, CampusGraph& graph, std::string& errMsg);

    // 将当前图数据保存到文本文件
    static bool saveToFile(const std::string& filePath, const CampusGraph& graph, std::string& errMsg);
};

}  // namespace swu
