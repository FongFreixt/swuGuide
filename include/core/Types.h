#pragma once

#include <limits>
#include <string>
#include <vector>

namespace swu {

constexpr int INF = std::numeric_limits<int>::max() / 4;

// 校园景点（建筑）信息
struct Spot {
    std::string code;      // 景点代号（唯一，如 S01）
    std::string name;      // 景点名称（如 中心图书馆）
    std::string location;  // 所在位置（如 中区·核心）
    std::string intro;     // 景点简介
    double lng = 0.0;      // 经度 (GCJ-02，可选用于高德 API 与地图可视化)
    double lat = 0.0;      // 纬度 (GCJ-02)
};

// 景点间道路信息（无向边权值）
struct Edge {
    int distance = INF;  // 两点距离（米），INF 表示无直达道路
    int timeMin = INF;   // 步行所需时间（分钟）

    bool exists() const { return distance < INF; }
};

// 问路查询结果
struct PathResult {
    bool reachable = false;
    int totalDistance = INF;     // 总距离（米）
    int totalTime = INF;         // 总预计耗时（分钟）
    std::vector<int> pathIdx;    // 途径景点的顺序表下标序列
};

}  // namespace swu
