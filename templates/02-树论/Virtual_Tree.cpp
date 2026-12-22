/*
VirtualTree G(adj, rt);
adj 是原树的带权邻接表，1-index。rt 是原树的根，默认为 1。
adj[x] 中的 {y, w} 表示与 x 相邻的点 y 和边权 w。

auto g = G.build(a);
a 存放关键点的原树编号，可以有重复。
虚树始终包含 rt，按 DFS 序从 1 编号，根的编号为 1。
g[u] 中的 {v, w} 表示 u 到儿子 v 的有向边，w 为这两点在原树路径上的边权和。

G.dis[x] 为 rt 到 x 的路径边权和。
G.tot 为本次虚树的点数。
G.id[x] 为原树点 x 的虚树编号。
G.node[i] 为虚树点 i 的原树编号。

设 k 为 a 的长度，s 为上一次虚树的点数。
预处理时间复杂度 O(n log n)。单次建树时间复杂度 O(s + k log k)。
*/
struct VirtualTree {
	int n, tot = 0;
	vector<vector<int>> st;
	vector<int> dfn, rev, dis, id, node;

	VirtualTree(vector<vector<array<int, 2>>> &adj, int rt = 1) : n(adj.size() - 1), st(__lg(n) + 1), dfn(n + 1), rev(n), dis(n + 1), id(n + 1) {
		auto dfs = [&](auto self, int x, int f) -> void {
			dfn[x] = st[0].size();
			rev[dfn[x]] = x;
			for (auto [y, w] : adj[x]) {
				if (y != f) {
					dis[y] = dis[x] + w;
					st[0].push_back(dfn[x]);
					self(self, y, x);
				}
			}
		};
		dfs(dfs, rt, 0);
		for (int i = 1; (1LL << i) < n; i++) {
			int k = 1LL << (i - 1);
			st[i].resize(n - 2 * k);
			for (int j = 0; j + 2 * k < n; j++) {
				st[i][j] = min(st[i - 1][j], st[i - 1][j + k]);
			}
		}
	}
	int LCA(int x, int y) {
		if (x == y) {
			return x;
		}
		auto [l, r] = minmax(dfn[x], dfn[y]);
		int k = __lg(r - l);
		return rev[min(st[k][l], st[k][r - (1LL << k)])];
	}
	auto build(vector<int> a) {
		for (auto x : node) {
			id[x] = 0;
		}
		auto cmp = [&](int x, int y) {
			return dfn[x] < dfn[y];
		};
		sort(a.begin(), a.end(), cmp);
		int k = a.size();
		for (int i = 1; i < k; i++) {
			a.push_back(LCA(a[i - 1], a[i]));
		}
		a.push_back(rev[0]);
		sort(a.begin(), a.end(), cmp);
		node.assign(1, 0);
		for (auto x : a) {
			if (!id[x]) {
				id[x] = node.size();
				node.push_back(x);
			}
		}
		tot = node.size() - 1;
		vector<vector<array<int, 2>>> g(tot + 1);
		for (int i = 2; i <= tot; i++) {
			int x = node[i], p = LCA(node[i - 1], x);
			g[id[p]].push_back({i, dis[x] - dis[p]});
		}
		return g;
	}
};