/*
依赖普通并查集 DSU.cpp，只做路径压缩，不做启发式合并。
原图有 n 个顶点、m 条无向边，顶点 1-index，e 中每条边为 {w, x, y}。

建树后共有 tot 个节点，w[u] 为新节点 u 的点权。
adj 存父亲到儿子的边，dsu.find(x) 为 x 所在树的根。

时间复杂度 O(n + m log m)。
*/
DSU dsu(2 * n);
vector<int> w(2 * n);
vector<vector<int>> adj(2 * n);
int tot = n;
sort(e.begin(), e.end());
for (auto [v, x, y] : e) {
	x = dsu.find(x);
	y = dsu.find(y);
	if (x != y) {
		tot++;
		w[tot] = v;
		adj[tot].push_back(x);
		adj[tot].push_back(y);
		dsu.f[x] = dsu.f[y] = tot;
	}
}
