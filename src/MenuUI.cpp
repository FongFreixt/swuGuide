#include "MenuUI.h"

#include <iostream>

namespace swu {

MenuUI::MenuUI(CampusGraph& graph, std::string defaultDataPath)
    : graph_(graph), dataPath_(std::move(defaultDataPath)) {}

void MenuUI::run() {
    // TODO: 主循环打印菜单并分发用户输入到各 handle* 方法
    std::cout << "西南大学中心校区校园导游系统框架已启动（待实现菜单逻辑）。\n";
}

void MenuUI::printBanner() const {}
void MenuUI::printMainMenu() const {}
void MenuUI::printSpotDetail(int idx) const { (void)idx; }
void MenuUI::printPathResult(const PathResult& res, const std::string& title) const {
    (void)res;
    (void)title;
}

void MenuUI::handleListAllSpots() const {}
void MenuUI::handleSearchSpot() const {}
void MenuUI::handlePathFromGate() const {}
void MenuUI::handlePathBetween() const {}
void MenuUI::handleAllSimplePaths() const {}
void MenuUI::handleEditSpot() {}
void MenuUI::handleEditRoad() {}
void MenuUI::handleFileIO() {}
void MenuUI::handleAmapOnlineVerify() const {}
void MenuUI::handleConfigureAmapKeys() {}

std::string MenuUI::readLineTrimmed(const std::string& prompt) {
    (void)prompt;
    return "";
}

int MenuUI::readInt(const std::string& prompt, int minVal, int maxVal) {
    (void)prompt;
    (void)minVal;
    (void)maxVal;
    return 0;
}

}  // namespace swu
