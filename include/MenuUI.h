#pragma once

#include "CampusGraph.h"

#include <string>

namespace swu {

// 控制台交互界面模块
class MenuUI {
public:
    explicit MenuUI(CampusGraph& graph, std::string defaultDataPath = "data/campus_data.txt");

    void run();

private:
    CampusGraph& graph_;
    std::string dataPath_;
    std::string amapWebKey_;
    std::string amapJsKey_;
    std::string amapSecurityCode_;

    void printBanner() const;
    void printMainMenu() const;
    void printSpotDetail(int idx) const;
    void printPathResult(const PathResult& res, const std::string& title) const;

    // 菜单功能分支
    void handleListAllSpots() const;
    void handleSearchSpot() const;
    void handlePathFromGate() const;
    void handlePathBetween() const;
    void handleAllSimplePaths() const;
    void handleEditSpot();
    void handleEditRoad();
    void handleFileIO();
    void handleAmapOnlineVerify() const;
    void handleConfigureAmapKeys();

    // 输入辅助
    static std::string readLineTrimmed(const std::string& prompt);
    static int readInt(const std::string& prompt, int minVal, int maxVal);
};

}  // namespace swu
