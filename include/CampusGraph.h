#pragma once

#include "Types.h"

#include <string>
#include <vector>

namespace swu {

// 西南大学中心校区无向带权图（邻接矩阵 + 景点顺序表）
class CampusGraph {
public:
    CampusGraph() = default;

    // 清空整张图
    void clear();

    // 基础访问器
    int spotCount() const { return static_cast<int>(spots_.size()); }
    int roadCount() const;
    const std::vector<Spot>& spots() const { return spots_; }
    const Edge& getEdge(int u, int v) const { return adj_[u][v]; }

    const std::string& defaultGateCode() const { return defaultGateCode_; }
    bool setDefaultGateCode(const std::string& code);

    // ==================== 景点维护（增、删、改） ====================
    bool addSpot(const Spot& spot);
    bool removeSpotByCode(const std::string& code);
    bool updateSpotByCode(const std::string& code, const Spot& updated);

    // ==================== 道路维护（增、删、改） ====================
    bool setRoad(const std::string& codeA, const std::string& codeB, int distance, int timeMin);
    bool removeRoad(const std::string& codeA, const std::string& codeB);

    // ==================== 多种查找方式 ====================
    // 1. 按代号精确查找（基于排序索引的二分查找）
    int findIndexByCode(const std::string& code) const;
    // 2. 按名称精确查找（顺序查找）
    int findIndexByName(const std::string& name) const;
    // 3. 按关键词模糊查找（匹配名称、位置、简介）
    std::vector<int> searchByKeyword(const std::string& keyword) const;

    // ==================== 问路查询（最短路径算法） ====================
    // 单源最短路径：Dijkstra（主权值：距离最短；距离相等时优先耗时更短）
    PathResult shortestPathDijkstra(int srcIdx, int dstIdx) const;

    // 多源最短路径：Floyd-Warshall（支持任意两点间查询）
    PathResult shortestPathFloyd(int srcIdx, int dstIdx) const;

    // 校门口 -> 任意景点
    PathResult pathFromGate(const std::string& dstCode) const;

    // 任意两点间最短路径（可指定使用 Dijkstra 或 Floyd）
    PathResult pathBetween(const std::string& srcCode, const std::string& dstCode, bool useFloyd = false) const;

    // 扩展功能：DFS 列出两点间所有简单路径（限制最大路径数，便于验证多路径不等长）
    std::vector<PathResult> findAllSimplePaths(int srcIdx, int dstIdx, int maxPaths = 10) const;

private:
    std::vector<Spot> spots_;                 // 景点顺序表
    std::vector<std::vector<Edge>> adj_;      // 邻接矩阵
    std::string defaultGateCode_ = "S01";     // 默认校门口代号

    void dfsSimplePaths(int cur, int dst, std::vector<bool>& visited,
                        std::vector<int>& curPath, int curDist, int curTime,
                        std::vector<PathResult>& results, int maxPaths) const;
};

}  // namespace swu
