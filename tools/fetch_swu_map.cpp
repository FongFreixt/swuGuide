#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#define POPEN _popen
#define PCLOSE _pclose
#else
#define POPEN popen
#define PCLOSE pclose
#endif

// 西南大学中心校区（重庆北碚）经纬度范围（GCJ-02）
constexpr double SWU_MIN_LNG = 106.4050;
constexpr double SWU_MAX_LNG = 106.4385;
constexpr double SWU_MIN_LAT = 29.8120;
constexpr double SWU_MAX_LAT = 29.8405;
constexpr double PI = 3.14159265358979323846;

struct CrawledSpot {
    std::string poiId;
    std::string code;
    std::string name;
    std::string location;  // 地址/区域
    std::string intro;     // 类别与补充说明
    double lng = 0.0;
    double lat = 0.0;
};

struct CrawledRoad {
    int u = 0;
    int v = 0;
    int dist = 0;     // 距离（米）
    int timeMin = 0;  // 步行时间（分钟）
};

// 并查集：保证自动生成的校园路网全图连通
struct DSU {
    std::vector<int> parent;
    explicit DSU(int n) : parent(n) { std::iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        parent[a] = b;
        return true;
    }
};

// URL 编码（UTF-8）
std::string urlEncode(const std::string& value) {
    std::ostringstream escaped;
    escaped.fill('0');
    escaped << std::hex;
    for (unsigned char c : value) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~' || c == ',' || c == ';') {
            escaped << c;
        } else {
            escaped << std::uppercase << '%' << std::setw(2) << static_cast<int>(c) << std::nouppercase;
        }
    }
    return escaped.str();
}

// 清理文本中的 '|' 和换行符，避免破坏管道符分隔格式
std::string sanitizeField(std::string s) {
    for (char& c : s) {
        if (c == '|' || c == '\r' || c == '\n') c = ' ';
    }
    return s;
}

// 使用系统 curl.exe 发起 HTTPS GET
std::string httpGet(const std::string& url) {
    std::string cmd = "curl -s --max-time 12 \"" + url + "\"";
    FILE* pipe = POPEN(cmd.c_str(), "r");
    if (!pipe) return "";

    std::string result;
    char buffer[8192];
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        result += buffer;
    }
    PCLOSE(pipe);
    return result;
}

// 在单个 JSON 对象字符串中提取 "key":"value"（兼容转义字符；若字段值为 [] 返回空）
std::string extractJsonString(const std::string& obj, const std::string& key, size_t startPos = 0) {
    std::string pattern = "\"" + key + "\":";
    size_t pos = obj.find(pattern, startPos);
    if (pos == std::string::npos) return "";
    pos += pattern.size();
    while (pos < obj.size() && (obj[pos] == ' ' || obj[pos] == '\t')) ++pos;
    if (pos >= obj.size() || obj[pos] != '"') return "";  // 非字符串（如 [] 或 null）
    ++pos;

    std::string out;
    while (pos < obj.size()) {
        char c = obj[pos++];
        if (c == '\\' && pos < obj.size()) {
            char next = obj[pos++];
            if (next == '"' || next == '\\' || next == '/') out.push_back(next);
            else if (next == 'n' || next == 'r' || next == 't') out.push_back(' ');
            else out.push_back(next);
        } else if (c == '"') {
            break;
        } else {
            out.push_back(c);
        }
    }
    return out;
}

// 从响应的 "pois":[ {...}, {...} ] 中切分出顶层每个 POI 对象字符串
std::vector<std::string> splitPoiObjects(const std::string& resp) {
    std::vector<std::string> objects;
    size_t poisPos = resp.find("\"pois\":[");
    if (poisPos == std::string::npos) return objects;
    size_t i = resp.find('[', poisPos);
    if (i == std::string::npos) return objects;
    ++i;

    bool inStr = false;
    int braceDepth = 0;
    size_t objStart = std::string::npos;

    for (; i < resp.size(); ++i) {
        char c = resp[i];
        if (inStr) {
            if (c == '\\') {
                ++i;
            } else if (c == '"') {
                inStr = false;
            }
            continue;
        }
        if (c == '"') {
            inStr = true;
        } else if (c == '{') {
            if (braceDepth == 0) objStart = i;
            ++braceDepth;
        } else if (c == '}') {
            --braceDepth;
            if (braceDepth == 0 && objStart != std::string::npos) {
                objects.push_back(resp.substr(objStart, i - objStart + 1));
                objStart = std::string::npos;
            }
        } else if (c == ']' && braceDepth == 0) {
            break;
        }
    }
    return objects;
}

// 计算两点球面直线距离（米）
double haversineMeters(double lng1, double lat1, double lng2, double lat2) {
    constexpr double R = 6371000.0;
    double dLat = (lat2 - lat1) * PI / 180.0;
    double dLng = (lng2 - lng1) * PI / 180.0;
    double a = std::sin(dLat / 2) * std::sin(dLat / 2) +
               std::cos(lat1 * PI / 180.0) * std::cos(lat2 * PI / 180.0) *
                   std::sin(dLng / 2) * std::sin(dLng / 2);
    return 2.0 * R * std::atan2(std::sqrt(a), std::sqrt(1.0 - a));
}

// 调用高德步行路径规划 API 获取真实步行距离（米）和耗时（分钟）
bool fetchWalkingRoute(const std::string& apiKey,
                       double lng1, double lat1,
                       double lng2, double lat2,
                       int& outDistMeters, int& outTimeMinutes) {
    std::ostringstream origin, dest;
    origin << std::fixed << std::setprecision(6) << lng1 << "," << lat1;
    dest << std::fixed << std::setprecision(6) << lng2 << "," << lat2;

    std::string url = "https://restapi.amap.com/v3/direction/walking?key=" + urlEncode(apiKey) +
                      "&origin=" + origin.str() +
                      "&destination=" + dest.str();

    std::string resp = httpGet(url);
    if (resp.empty() || extractJsonString(resp, "status") != "1") return false;

    size_t pathsPos = resp.find("\"paths\":[");
    if (pathsPos == std::string::npos) return false;

    std::string distStr = extractJsonString(resp, "distance", pathsPos);
    std::string durStr = extractJsonString(resp, "duration", pathsPos);
    if (distStr.empty() || durStr.empty()) return false;

    try {
        outDistMeters = std::max(1, std::stoi(distStr));
        int durSec = std::stoi(durStr);
        outTimeMinutes = std::max(1, (durSec + 30) / 60);
        return true;
    } catch (...) {
        return false;
    }
}

// 解析一页 POI 并去重加入 spots
int parseAndAddPois(const std::string& resp,
                    std::vector<CrawledSpot>& spots,
                    std::unordered_set<std::string>& seenIds,
                    std::unordered_set<std::string>& seenNames) {
    if (resp.empty() || extractJsonString(resp, "status") != "1") return -1;

    auto objs = splitPoiObjects(resp);
    int added = 0;
    for (const auto& obj : objs) {
        std::string id = extractJsonString(obj, "id");
        std::string name = sanitizeField(extractJsonString(obj, "name"));
        std::string loc = extractJsonString(obj, "location");
        std::string addr = sanitizeField(extractJsonString(obj, "address"));
        std::string type = sanitizeField(extractJsonString(obj, "type"));

        if (id.empty() || name.empty() || loc.empty()) continue;
        if (seenIds.count(id) || seenNames.count(name)) continue;

        size_t comma = loc.find(',');
        if (comma == std::string::npos) continue;

        double lng = 0.0, lat = 0.0;
        try {
            lng = std::stod(loc.substr(0, comma));
            lat = std::stod(loc.substr(comma + 1));
        } catch (...) {
            continue;
        }

        // 严格过滤在西南大学北碚中心校区范围内
        if (lng < SWU_MIN_LNG || lng > SWU_MAX_LNG || lat < SWU_MIN_LAT || lat > SWU_MAX_LAT) {
            continue;
        }

        CrawledSpot s;
        s.poiId = id;
        s.name = name;
        s.location = addr.empty() ? "西南大学中心校区" : addr;
        s.intro = type.empty() ? "西南大学中心校区地点" : ("类别：" + type);
        s.lng = lng;
        s.lat = lat;

        seenIds.insert(id);
        seenNames.insert(name);
        spots.push_back(std::move(s));
        ++added;
    }
    return static_cast<int>(objs.size());
}

// 构建连通且含多路径环路的校园路网（K 近邻 + 并查集连通桥接）
std::vector<CrawledRoad> buildRoadNetwork(const std::vector<CrawledSpot>& spots, int kNearest = 3) {
    int n = static_cast<int>(spots.size());
    std::set<std::pair<int, int>> edgeSet;
    DSU dsu(n);

    // 1. 每个地点连接最近的 kNearest 个邻居
    for (int i = 0; i < n; ++i) {
        std::vector<std::pair<double, int>> dists;
        dists.reserve(n - 1);
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            double d = haversineMeters(spots[i].lng, spots[i].lat, spots[j].lng, spots[j].lat);
            dists.emplace_back(d, j);
        }
        int take = std::min(kNearest, static_cast<int>(dists.size()));
        std::partial_sort(dists.begin(), dists.begin() + take, dists.end());
        for (int t = 0; t < take; ++t) {
            int j = dists[t].second;
            int a = std::min(i, j), b = std::max(i, j);
            edgeSet.emplace(a, b);
            dsu.unite(a, b);
        }
    }

    // 2. 若仍存在多个连通分量，用最近跨分量边桥接（保证全图连通）
    while (true) {
        int root0 = dsu.find(0);
        bool allConnected = true;
        for (int i = 1; i < n; ++i) {
            if (dsu.find(i) != root0) {
                allConnected = false;
                break;
            }
        }
        if (allConnected) break;

        double bestDist = 1e18;
        int bestU = -1, bestV = -1;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (dsu.find(i) == dsu.find(j)) continue;
                double d = haversineMeters(spots[i].lng, spots[i].lat, spots[j].lng, spots[j].lat);
                if (d < bestDist) {
                    bestDist = d;
                    bestU = i;
                    bestV = j;
                }
            }
        }
        if (bestU == -1) break;
        edgeSet.emplace(bestU, bestV);
        dsu.unite(bestU, bestV);
    }

    // 3. 转换为道路列表（默认用山城步行迂回系数 1.25 估算距离，75m/min 估算耗时）
    std::vector<CrawledRoad> roads;
    roads.reserve(edgeSet.size());
    for (const auto& [u, v] : edgeSet) {
        double straight = haversineMeters(spots[u].lng, spots[u].lat, spots[v].lng, spots[v].lat);
        int walkDist = std::max(20, static_cast<int>(std::round(straight * 1.25)));
        int walkTime = std::max(1, static_cast<int>(std::round(walkDist / 75.0)));
        roads.push_back({u, v, walkDist, walkTime});
    }
    return roads;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    std::cout << "==========================================================\n";
    std::cout << "  西南大学中心校区【全量地图 POI】抓取工具 (高德 Web API)\n";
    std::cout << "==========================================================\n\n";

    std::string apiKey;
    if (const char* envKey = std::getenv("AMAP_KEY")) {
        apiKey = envKey;
        std::cout << "[INFO] 已从环境变量 AMAP_KEY 读取 API Key。\n";
    } else {
        std::cout << "请输入高德开放平台【Web服务】API Key：\n> ";
        std::getline(std::cin, apiKey);
    }

    if (apiKey.empty()) {
        std::cerr << "[ERROR] 未提供高德 Web服务 API Key，无法联网抓取全量 POI。\n";
        return 1;
    }

    std::cout << "\n请选择道路距离获取方式：\n"
              << "  1. 快速模式（推荐）：基于真实经纬度 + 山城步行系数计算路网距离（不额外消耗路径规划额度）\n"
              << "  2. 精准模式：对每条道路逐一调用高德步行路径规划 API（较慢，约 0.4 秒/条边）\n"
              << "请输入 1 或 2（默认 1）: ";
    std::string modeLine;
    std::getline(std::cin, modeLine);
    bool useWalkingApi = (!modeLine.empty() && modeLine[0] == '2');

    std::vector<CrawledSpot> spots;
    std::unordered_set<std::string> seenIds;
    std::unordered_set<std::string> seenNames;

    // 1. 按 2x2 网格切分西南大学中心校区，对核心关键词进行多边形分页抓取
    const int gridRows = 2, gridCols = 2;
    const double dLng = (SWU_MAX_LNG - SWU_MIN_LNG) / gridCols;
    const double dLat = (SWU_MAX_LAT - SWU_MIN_LAT) / gridRows;

    // 覆盖校园内所有常见建筑与地标类型
    std::vector<std::string> keywords = {
        "西南大学", "教学楼", "学院", "图书馆", "门", "园", "湖", "广场", "体育", "食堂", "礼堂", "楼"
    };

    std::cout << "\n[STEP 1/3] 正在按区域网格分页抓取西南大学中心校区全部地点...\n";
    for (const auto& kw : keywords) {
        size_t beforeCount = spots.size();
        for (int r = 0; r < gridRows; ++r) {
            for (int c = 0; c < gridCols; ++c) {
                double x1 = SWU_MIN_LNG + c * dLng;
                double y1 = SWU_MIN_LAT + r * dLat;
                double x2 = x1 + dLng;
                double y2 = y1 + dLat;

                std::ostringstream poly;
                poly << std::fixed << std::setprecision(6) << x1 << "," << y1 << "|" << x2 << "," << y2;

                for (int page = 1; page <= 10; ++page) {
                    std::string url = "https://restapi.amap.com/v3/place/polygon?key=" + urlEncode(apiKey) +
                                      "&polygon=" + urlEncode(poly.str()) +
                                      "&keywords=" + urlEncode(kw) +
                                      "&offset=25&page=" + std::to_string(page) +
                                      "&extensions=base";

                    std::string resp = httpGet(url);
                    int pageRawCount = parseAndAddPois(resp, spots, seenIds, seenNames);
                    std::this_thread::sleep_for(std::chrono::milliseconds(350));

                    if (pageRawCount < 25) break;  // 已到末页或请求出错
                }
            }
        }
        std::cout << "  关键词 [" << kw << "] 完成，新增 " << (spots.size() - beforeCount)
                  << " 个地点（累计 " << spots.size() << " 个）\n";
    }

    if (spots.empty()) {
        std::cerr << "\n[ERROR] 未抓取到任何地点，请检查网络或确认 API Key 为【Web服务】类型。\n";
        return 1;
    }

    // 按名称排序并分配统一代号 S001 ~ SNNN
    std::sort(spots.begin(), spots.end(), [](const CrawledSpot& a, const CrawledSpot& b) {
        return a.name < b.name;
    });

    std::string gateCode = "S001";
    for (size_t i = 0; i < spots.size(); ++i) {
        std::ostringstream oss;
        oss << "S" << std::setw(3) << std::setfill('0') << (i + 1);
        spots[i].code = oss.str();
        if (spots[i].name.find("一号门") != std::string::npos) {
            gateCode = spots[i].code;
        }
    }

    // 2. 构建连通无向校园路网
    std::cout << "\n[STEP 2/3] 正在为 " << spots.size() << " 个地点构建连通校园路网（K=3 近邻 + 连通桥接）...\n";
    auto roads = buildRoadNetwork(spots, 3);
    std::cout << "  已生成 " << roads.size() << " 条无向道路。\n";

    if (useWalkingApi) {
        std::cout << "\n[STEP 2.5/3] 正在调用高德步行路径规划 API 校准道路距离与耗时...\n";
        int okCnt = 0;
        for (size_t i = 0; i < roads.size(); ++i) {
            auto& rd = roads[i];
            int d = 0, t = 0;
            if (fetchWalkingRoute(apiKey, spots[rd.u].lng, spots[rd.u].lat,
                                  spots[rd.v].lng, spots[rd.v].lat, d, t)) {
                rd.dist = d;
                rd.timeMin = t;
                ++okCnt;
            }
            if ((i + 1) % 20 == 0 || i + 1 == roads.size()) {
                std::cout << "  进度: " << (i + 1) << "/" << roads.size()
                          << " (API 成功 " << okCnt << ")\n";
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(350));
        }
    }

    // 3. 写入 data/campus_data.txt
    const std::string outPath = "data/campus_data.txt";
    std::ofstream ofs(outPath);
    if (!ofs.is_open()) {
        std::cerr << "[ERROR] 无法写入输出文件 " << outPath << "（请确认在 D:\\swuGuide 目录下运行）\n";
        return 1;
    }

    ofs << spots.size() << " " << roads.size() << " " << gateCode << "\n";
    ofs << std::fixed << std::setprecision(6);
    for (const auto& s : spots) {
        ofs << s.code << "|" << s.name << "|" << s.location << "|" << s.intro
            << "|" << s.lng << "|" << s.lat << "\n";
    }
    for (const auto& rd : roads) {
        ofs << spots[rd.u].code << "|" << spots[rd.v].code << "|"
            << rd.dist << "|" << rd.timeMin << "\n";
    }
    ofs.close();

    std::cout << "\n==========================================================\n";
    std::cout << "[STEP 3/3] 全量抓取完成！\n";
    std::cout << "  输出文件 : " << outPath << "\n";
    std::cout << "  地点总数 : " << spots.size() << " 个\n";
    std::cout << "  道路总数 : " << roads.size() << " 条\n";
    std::cout << "  默认校门 : " << gateCode << "\n";
    std::cout << "==========================================================\n";
    return 0;
}
