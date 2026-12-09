#include "server/HttpServer.h"

#include "core/FileStorage.h"

#include <iostream>

// TODO: 将单头文件 httplib.h（及可选 json.hpp）放入 third_party/ 后取消注释：
// #include "httplib.h"
// #include "json.hpp"

namespace swu {

HttpServer::HttpServer(CampusGraph& graph, std::string dataPath, std::string webRoot)
    : graph_(graph), dataPath_(std::move(dataPath)), webRoot_(std::move(webRoot)) {}

bool HttpServer::start(const std::string& host, int port) {
    // TODO:
    // 1. 创建 httplib::Server svr;
    // 2. 挂载静态前端目录: svr.set_mount_point("/", webRoot_);
    // 3. 注册 /api/spots、/api/roads、/api/route、/api/file/* 等 REST 接口
    // 4. 调用 svr.listen(host, port);
    std::cout << "[HttpServer 骨架] 计划监听 http://" << host << ":" << port
              << " （静态目录: " << webRoot_ << "，数据文件: " << dataPath_ << "）\n";
    std::cout << "[TODO] 请在 third_party/ 放入 httplib.h 后完善 HttpServer::start()。\n";
    return true;
}

}  // namespace swu
