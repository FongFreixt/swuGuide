#include "core/AmapService.h"

namespace swu {

bool AmapService::fetchPoiLocation(const std::string& webServiceKey,
                                   const std::string& keyword,
                                   double& outLng, double& outLat) {
    // TODO: 调用高德 /v3/place/text 接口获取经纬度
    (void)webServiceKey;
    (void)keyword;
    (void)outLng;
    (void)outLat;
    return false;
}

bool AmapService::fetchWalkingRoute(const std::string& webServiceKey,
                                    double lng1, double lat1,
                                    double lng2, double lat2,
                                    int& outDistMeters, int& outTimeMinutes) {
    // TODO: 调用高德 /v3/direction/walking 接口获取步行距离与耗时
    (void)webServiceKey;
    (void)lng1;
    (void)lat1;
    (void)lng2;
    (void)lat2;
    (void)outDistMeters;
    (void)outTimeMinutes;
    return false;
}

bool AmapService::exportRouteHtml(const CampusGraph& graph,
                                  const PathResult& result,
                                  const std::string& htmlPath,
                                  const std::string& jsApiKey,
                                  const std::string& securityJsCode) {
    // TODO: 生成包含高德 JS API 路线折线的本地 HTML 文件
    (void)graph;
    (void)result;
    (void)htmlPath;
    (void)jsApiKey;
    (void)securityJsCode;
    return false;
}

}  // namespace swu
