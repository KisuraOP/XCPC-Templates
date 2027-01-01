/*
bool ok = planar(adj);
adj 为简单无向图的邻接表，顶点 1-index。
用 Left-Right Planarity Test 判定是否为平面图。
时间复杂度 O(n + m)。
*/
bool planar(auto &adj) {
	int n = adj.size() - 1;
	vector<int> d(n + 1), low(n + 1), ord;
	vector<vector<array<int, 2>>> bin(n + 1), out(n + 1);
	auto dfs = [&](auto self, int u, int h) -> int {
		d[u] = low[u] = h;
		for (auto v : adj[u]) {
			int x = d[v] ? d[v] : self(self, v, h + 1);
			if (x < h) {
				bin[x].push_back({u, v});
				low[u] = min(low[u], x);
			}
		}
		ord.push_back(u);
		return low[u];
	};
	for (int u = 1; u <= n; u++) {
		if (!d[u]) {
			dfs(dfs, u, 1);
		}
	}
	for (int x = 1; x < n; x++) {
		for (auto [u, v] : bin[x]) {
			out[u].push_back({v, x});
		}
	}
	using Block = array<list<int>, 2>;
	vector<list<Block>> s(n + 1);
	for (auto u : ord) {
		int lst = -1;
		for (auto [v, x] : out[u]) {
			if (lst < 0) {
				lst = 0;
				s[u].swap(s[v]);
				continue;
			}
			Block p;
			for (int k = 1; k >= 0; k--) {
				if (!k) {
					if (lst == x && p[0].empty() && p[1].empty()) {
						break;
					}
					lst = x;
					if (x > low[u]) {
						p[1].push_front(x);
					}
				}
				auto &t = s[k ? v : u];
				while (!t.empty()) {
					auto &q = t.back();
					for (auto &l : q) {
						while (!l.empty() && l.back() >= d[u]) {
							l.pop_back();
						}
					}
					auto hit = [&](int i) {
						return !q[i].empty() && (k || q[i].back() > x);
					};
					if (hit(1)) {
						swap(q[0], q[1]);
					}
					if (hit(1)) {
						return false;
					}
					if (!hit(0) && (!q[0].empty() || !q[1].empty())) {
						break;
					}
					for (int i = 0; i < 2; i++) {
						p[i ^ k].splice(p[i ^ k].begin(), q[i]);
					}
					t.pop_back();
				}
			}
			if (!p[0].empty() || !p[1].empty()) {
				s[u].push_back(move(p));
			}
		}
	}
	return true;
}
