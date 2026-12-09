# 西南大学中心校区校园导游系统 (swuGuide)

## 目录结构

```text
D:\swuGuide\
├── CMakeLists.txt          # CMake 构建配置（CLion / VSCode 可直接打开）
├── build.bat               # Windows MinGW g++ 一键编译脚本
├── README.md               # 项目说明文档
├── data\
│   └── campus_data.txt     # 18 个西南大学中心校区景点 + 26 条道路数据
├── include\
│   ├── Types.h             # Spot、Edge、PathResult 等基础数据结构
│   ├── CampusGraph.h       # 无向带权图、查找、Dijkstra / Floyd / DFS 接口
│   ├── FileStorage.h       # 文件导入与保存接口
│   ├── AmapService.h       # 高德地图 API 调用与 HTML 路线可视化接口
│   └── MenuUI.h            # 控制台交互菜单接口
├── src\
│   ├── main.cpp            # 程序入口
│   ├── CampusGraph.cpp     # 图与最短路径实现（待填充 TODO）
│   ├── FileStorage.cpp     # 文件读写实现（待填充 TODO）
│   ├── AmapService.cpp     # 高德 API 实现（待填充 TODO）
│   └── MenuUI.cpp          # 控制台菜单实现（待填充 TODO）
└── tools\
    └── fetch_swu_map.cpp   # 独立工具：调用高德 Web服务 API 抓取真实坐标与步行距离
```

## 快速编译

```powershell
cd D:\swuGuide
.\build.bat
.\swuGuide.exe
```
