/*
rmqLCA G(adj, rt);
adj 为带权邻接表，顶点 1-index，根 rt 默认为 1。

G.LCA(x, y) 返回 x 和 y 的最近公共祖先。
G.dist(x, y) 返回 x 到 y 的路径边权和。

预处理时间复杂度 O(n log n)，查询时间复杂度 O(1)。
*/
struct rmqLCA {
	int n, tot = 0;
	vector<int> dfn, rev, dis;
	vector<vector<int>> st;

	rmqLCA(auto &adj, int rt = 1) : n(adj.size() - 1), dfn(n + 1), rev(n + 1), dis(n + 1), st(__lg(n) + 1, vector<int>(n + 1)) {
		auto dfs = [&](auto self, int x, int f) -> void {
			dfn[x] = ++tot;
			rev[tot] = x;
			st[0][tot] = dfn[f];
			for (int i = 1; (1 << i) <= tot; i++) {
				auto &a = st[i - 1];
				st[i][tot] = min(a[tot - (1 << (i - 1))], a[tot]);
			}
			for (auto [y, w] : adj[x]) {
				if (y != f) {
					dis[y] = dis[x] + w;
					self(self, y, x);
				}
			}
		};
		dfs(dfs, rt, 0);
	}
	int LCA(int x, int y) {
		if (x == y) {
			return x;
		}
		auto [l, r] = minmax(dfn[x], dfn[y]);
		int k = __lg(r - l);
		return rev[min(st[k][l + (1 << k)], st[k][r])];
	}
	int dist(int x, int y) {
		return dis[x] + dis[y] - 2 * dis[LCA(x, y)];
	}
};
