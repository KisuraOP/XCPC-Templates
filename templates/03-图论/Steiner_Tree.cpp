/*
int ans = steiner(adj, t);
adj 为非负权无向图的邻接表，顶点 1-index，边为 {y, w}。
t 为 0-index 的指定点列表。返回连通其中所有点的最小边权和，无法连通时返回 inf。

k 为指定点数，时间复杂度 O(3^k n + 2^k (n + m) log(n + m))。
*/
int steiner(auto &adj, auto &t) {
	if (t.size() <= 1) {
		return 0;
	}
	int n = adj.size() - 1, k = t.size() - 1;
	vector f(1LL << k, vector<int>(n + 1, inf));
	for (int i = 0; i < k; i++) {
		f[1LL << i][t[i]] = 0;
	}
	using P = array<int, 2>;
	for (int s = 1; s < (1LL << k); s++) {
		auto &d = f[s];
		priority_queue<P, vector<P>, greater<P>> q;
		for (int x = 1; x <= n; x++) {
			for (int a = (s - 1) & s; a; a = (a - 1) & s) {
				d[x] = min(d[x], f[a][x] + f[s ^ a][x]);
			}
			if (d[x] < inf) {
				q.push({d[x], x});
			}
		}
		while (!q.empty()) {
			auto [v, x] = q.top();
			q.pop();
			if (v != d[x]) {
				continue;
			}
			for (auto [y, w] : adj[x]) {
				if (v + w < d[y]) {
					d[y] = v + w;
					q.push({d[y], y});
				}
			}
		}
	}
	return f.back()[t.back()];
}
