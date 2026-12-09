#pragma once

#include "core/CampusGraph.h"

#include <string>

namespace swu {

// 本地 HTTP 服务层：负责托管 web/ 前端页面，并对外暴露 JSON REST API
class HttpServer {
public:
    HttpServer(CampusGraph& graph,
               std::string dataPath = "data/campus_data.txt",
               std::string webRoot = "web");

    // 启动本地监听服务（例如 http://127.0.0.1:8080）
    bool start(const std::string& host = "127.0.0.1", int port = 8080);

private:
    CampusGraph& graph_;
    std::string dataPath_;
    std::string webRoot_;

    // 预留 REST 路由注册（引入 third_party/httplib.h 后在此绑定路由）：
    //   GET  /api/spots                  -> 获取全部景点列表
    //   GET  /api/spots/search?q=...     -> 查询景点（代号/名称/关键词）
    //   POST /api/spots                  -> 添加景点
    //   PUT  /api/spots/:code            -> 修改景点
    //   DELETE /api/spots/:code          -> 删除景点
    //   GET  /api/roads                  -> 获取全部道路列表
    //   POST /api/roads                  -> 添加或修改道路
    //   DELETE /api/roads                -> 删除道路
    //   GET  /api/route/gate?to=S008     -> 校门口 -> 目标景点最短路径
    //   GET  /api/route?from=...&to=...  -> 任意两点最短路径（Dijkstra / Floyd）
    //   GET  /api/route/all?from=...&to= -> 两点间多条简单路径（DFS）
    //   POST /api/file/save              -> 保存数据到 data/campus_data.txt
    //   POST /api/file/reload            -> 从文件重新导入数据
};

}  // namespace swu
