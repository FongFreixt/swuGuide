// TODO: 接入高德 JS API 地图与 C++ 后端 REST 接口

const API_BASE = "/api";

// 1. 初始化西南大学中心校区地图
function initMap() {
  // TODO: new AMap.Map("map-container", { zoom: 16, center: [106.4242, 29.8256] });
}

// 2. 从 C++ 后端拉取景点列表并渲染标记点
async function loadSpots() {
  // TODO: const res = await fetch(`${API_BASE}/spots`);
}

// 3. 请求最短路径并在地图上绘制高亮折线
async function queryRoute(fromCode, toCode, algo = "dijkstra") {
  // TODO: const res = await fetch(`${API_BASE}/route?from=${fromCode}&to=${toCode}&algo=${algo}`);
}

window.addEventListener("DOMContentLoaded", () => {
  initMap();
  loadSpots();
});
