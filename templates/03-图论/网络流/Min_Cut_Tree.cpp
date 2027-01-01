/*
依赖 Max_Flow.cpp，不使用 0 号点。将 Dinic 的 add 替换为以下版本，使两个方向的初始容量均为 cap：

void add(int x, int y, int cap) {
	adj[x].push_back(e.size());
	e.push_back({y, cap});
	adj[y].push_back(e.size());
	e.push_back({x, cap});
}

MinCutTree T(n);
T.add(x, y, cap);
添加容量为 cap 的无向边。

T.build();
建立最小割树（Gusfield 算法），树边存于 T.tr 中。

int w = T.min_cut(u, v);
auto side = T.get_partition(u, v);
分别返回 u、v 间最小割容量与一组最小割划分（side[x] = 1 表示与 u 同侧）。

时间复杂度：建树 O(n^3 m)，单次查询 O(n)。
*/
struct MinCutTree {
	struct Edge {
		int x, cap;
	};
	int n;
	vector<vector<Edge>> tr;
	vector<array<int, 3>> E;
	MinCutTree(int n) : n(n), tr(n + 1) {}
	void add(int x, int y, int cap) {
		E.push_back({x, y, cap});
	}
	void build() {
		for (auto &v : tr) {
			v.clear();
		}
		vector<int> p(n + 1, 1), w(n + 1);
		for (int i = 2; i <= n; i++) {
			Dinic G(n);
			for (auto [x, y, cap] : E) {
				G.add(x, y, cap);
			}
			int flow = G.dinic(i, p[i]);
			w[i] = flow;
			for (int j = 2; j <= n; j++) {
				if (j != i && p[j] == p[i] && G.dep[j] != -1) {
					p[j] = i;
				}
			}
			if (G.dep[p[p[i]]] != -1) {
				w[i] = w[p[i]];
				w[p[i]] = flow;
				int x = p[i];
				p[i] = p[x];
				p[x] = i;
			}
		}
		for (int i = 2; i <= n; i++) {
			tr[i].push_back({p[i], w[i]});
			tr[p[i]].push_back({i, w[i]});
		}
	}
	int min_cut(int u, int v) {
		int ans = inf;
		auto dfs = [&] (auto self, int x, int p) -> bool {
			if (x == v) {
				return true;
			}
			for (auto [y, cap] : tr[x]) {
				if (y != p && self(self, y, x)) {
					ans = min(ans, cap);
					return true;
				}
			}
			return false;
		};
		dfs(dfs, u, 0);
		return ans;
	}
	vector<int> get_partition(int u, int v) {
		int min_w = inf;
		int cu = 0, cv = 0;
		auto dfs1 = [&] (auto self, int x, int p) -> bool {
			if (x == v) {
				return true;
			}
			for (auto [y, cap] : tr[x]) {
				if (y != p && self(self, y, x)) {
					if (cap < min_w) {
						min_w = cap;
						cu = x;
						cv = y;
					}
					return true;
				}
			}
			return false;
		};
		dfs1(dfs1, u, 0);
		vector<int> ans(n + 1);
		auto dfs2 = [&] (auto self, int x, int p) -> void {
			ans[x] = true;
			for (auto [y, cap] : tr[x]) {
				int is_cut = (x == cu && y == cv) || (x == cv && y == cu);
				if (y != p && !is_cut) {
					self(self, y, x);
				}
			}
		};
		dfs2(dfs2, u, 0);
		return ans;
	}
};