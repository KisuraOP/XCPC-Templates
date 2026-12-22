/*
TreeMaxPath G(adj, rt);
adj 是原树的带权邻接表，1-index。rt 是根，默认为 1。

auto [lca, mx] = G.query(x, y);
lca 为 x 和 y 的最近公共祖先。
mx 为 x 到 y 路径上的最大边权，x = y 时返回 0。
求最小边权时，将两处 max 改为 min，并将 query 中的 LLONG_MIN 改为 LLONG_MAX。

预处理时间复杂度 O(n log n)，查询时间复杂度 O(log n)。
*/
struct TreeMaxPath {
	int n;
	vector<int> dep;
	vector<vector<int>> fa, mx;

	TreeMaxPath(vector<vector<array<int, 2>>> &adj, int rt = 1) : n(adj.size() - 1), dep(n + 1), fa(__lg(n) + 1, vector<int>(n + 1)), mx(fa) {
		auto dfs = [&](auto self, int x, int f) -> void {
			dep[x] = dep[f] + 1;
			fa[0][x] = f;
			for (int i = 1; (1LL << i) < dep[x]; i++) {
				int p = fa[i - 1][x];
				fa[i][x] = fa[i - 1][p];
				mx[i][x] = max(mx[i - 1][x], mx[i - 1][p]);
			}
			for (auto [y, w] : adj[x]) {
				if (y != f) {
					mx[0][y] = w;
					self(self, y, x);
				}
			}
		};
		dfs(dfs, rt, 0);
	}
	pair<int, int> query(int x, int y) {
		int ans = x == y ? 0 : LLONG_MIN;
		auto jump = [&](int &u, int i) {
			ans = max(ans, mx[i][u]);
			u = fa[i][u];
		};
		if (dep[x] < dep[y]) {
			swap(x, y);
		}
		while (dep[x] > dep[y]) {
			jump(x, __lg(dep[x] - dep[y]));
		}
		if (x != y) {
			for (int i = __lg(dep[x]); i >= 0; i--) {
				if (fa[i][x] != fa[i][y]) {
					jump(x, i);
					jump(y, i);
				}
			}
			jump(x, 0);
			jump(y, 0);
		}
		return {x, ans};
	}
};