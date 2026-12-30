/*
在 RMQ_LCA.cpp 的基础上增加以下操作。

G.jump(x, k) 返回 x 的 k 级祖先，不存在时返回 -1。
G.is_ancestor(x, y) 判断 x 是否为 y 的祖先，包括 x = y。
G.neighbor(x, y) 返回 x 到 y 的路径上与 x 相邻的点，x = y 时返回 -1。

预处理时间复杂度 O(n log n)，jump 时间复杂度 O(log n)，其余查询 O(1)。
*/
struct rmqLCA {
	int n, tot = 0;
	vector<int> dfn, fa, dep, dis;
	vector<vector<int>> st;

	rmqLCA(auto &adj, int rt = 1) : n(adj.size() - 1), dfn(n + 1), fa(n + 1), dep(n + 1), dis(n + 1), st(__lg(n) + 1, vector<int>(n + 1)) {
		auto dfs = [&](auto self, int x, int f) -> void {
			dfn[x] = ++tot;
			fa[x] = f;
			st[0][tot] = x;
			for (int i = 1; (1 << i) <= tot; i++) {
				auto &a = st[i - 1];
				st[i][tot] = get(a[tot - (1 << (i - 1))], a[tot]);
			}
			for (auto [y, w] : adj[x]) {
				if (y != f) {
					dep[y] = dep[x] + 1;
					dis[y] = dis[x] + w;
					self(self, y, x);
				}
			}
		};
		dfs(dfs, rt, 0);
	}
	int get(int x, int y) {
		return dep[x] < dep[y] ? x : y;
	}
	int child(int x, int y) {
		auto [l, r] = minmax(dfn[x], dfn[y]);
		int k = __lg(r - l);
		return get(st[k][l + (1 << k)], st[k][r]);
	}
	int LCA(int x, int y) {
		return x == y ? x : fa[child(x, y)];
	}
	int dist(int x, int y) {
		return dis[x] + dis[y] - 2 * dis[LCA(x, y)];
	}
	int jump(int x, int k) {
		if (k < 0 || k > dep[x]) {
			return -1;
		}
		int r = dfn[x];
		for (int i = __lg(r); i >= 0; i--) {
			if ((1 << i) <= r && dep[st[i][r]] > dep[x] - k) {
				r -= 1 << i;
			}
		}
		return st[0][r];
	}
	bool is_ancestor(int x, int y) {
		return LCA(x, y) == x;
	}
	int neighbor(int x, int y) {
		if (x == y) {
			return -1;
		}
		int z = child(x, y);
		return fa[z] == x ? z : fa[x];
	}
};
