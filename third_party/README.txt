此目录用于存放轻量级单头文件 C++ 第三方库（无需安装复杂依赖）：

1. cpp-httplib（用于 C++ 启动本地 HTTP 服务）
   下载 httplib.h 放到本目录：
   https://github.com/yhirose/cpp-httplib

2. nlohmann/json（可选，用于优雅拼装/解析 JSON）
   下载 json.hpp 放到本目录：
   https://github.com/nlohmann/json

注意：Windows MinGW 编译 cpp-httplib 时，需在链接参数加上 -lws2_32（build.bat 与 CMakeLists.txt 已为你预留）。
