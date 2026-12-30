/*
依赖 Top_Cluster.cpp。w[x] 为边 (fa[x], x) 的权值。

w[x] = v;
build(id[x]);
修改边权后重建该块。

ask();
返回连通子图的最大边权和，可以只选一个点。

预处理时间复杂度 O(n)，修改 O(B)，查询 O(n / B)。
*/
int m = block.size();
vector<array<int, 4>> f(m);
vector<int> g(n + 1);
auto build = [&](int i) {
	auto &[a, b, e] = block[i];
	auto &[L, R, P, M] = f[i];
	g[a] = M = 0;
	for (auto x : e) {
		g[x] = 0;
	}
	for (auto x : e) {
		int p = fa[x];
		g[p] += max(0LL, g[x] + w[x]);
		M = max(M, g[p]);
	}
	L = g[a];
	R = b ? 0 : L;
	int loss = 0;
	for (int x = b; x && x != a; x = fa[x]) {
		loss += max(0LL, -g[x] - w[x]);
		R = max(R, g[fa[x]] - loss);
	}
	P = L - loss;
};
for (int i = 0; i < m; i++) {
	build(i);
}
auto ask = [&]() -> int {
	int ans = 0;
	for (auto &[a, b, e] : block) {
		g[a] = 0;
	}
	for (int i = 0; i < m; i++) {
		auto &[a, b, e] = block[i];
		auto [L, R, P, M] = f[i];
		g[a] += max(L, P + g[b]);
		ans = max({ans, M, R + g[b], g[a]});
	}
	return ans;
};
