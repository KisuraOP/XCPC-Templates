/*
bool ok = bellman_ford(s); // false -> 存在从 s 可达的负环
dis[x] 为 s -> x 的最短路，不可达为 inf，O(nm)。
*/
vector<int> dis(n + 1, inf);
auto bellman_ford = [&] (int s) {
	dis.assign(n + 1, inf);
	dis[s] = 0;
	for (int i = 1; i < n; i++) {
		for (auto [x, y, w] : E) {
			if (dis[x] < inf && dis[y] > dis[x] + w) {
				dis[y] = dis[x] + w;
			}
		}
	}
	for (auto [x, y, w] : E) {
		if (dis[x] < inf && dis[y] > dis[x] + w) {
			return false;
		}
	}
	return true;
};
