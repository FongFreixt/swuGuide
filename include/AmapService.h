#pragma once

#include "CampusGraph.h"

#include <string>

namespace swu {

// 高德地图 API 辅助服务（可选联网增强 + 本地 HTML 可视化）
class AmapService {
public:
    // 在线调用高德 POI 接口 (/v3/place/text) 查询经纬度
    static bool fetchPoiLocation(const std::string& webServiceKey,
                                 const std::string& keyword,
                                 double& outLng, double& outLat);

    // 在线调用高德步行路径规划 (/v3/direction/walking) 核验两点真实步行距离与耗时
    static bool fetchWalkingRoute(const std::string& webServiceKey,
                                  double lng1, double lat1,
                                  double lng2, double lat2,
                                  int& outDistMeters, int& outTimeMinutes);

    // 将计算出的最短路径导出为本地 HTML 文件（支持高德 JS API 交互地图或离线 SVG 示意图）
    static bool exportRouteHtml(const CampusGraph& graph,
                                const PathResult& result,
                                const std::string& htmlPath,
                                const std::string& jsApiKey = "",
                                const std::string& securityJsCode = "");
};

}  // namespace swu
