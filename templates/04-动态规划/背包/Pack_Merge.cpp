/*
从树上恰好选 m 个点，使它们连通，求最大点权和 ans。
a 为点权，顶点 1-index，1 <= m <= n。
时间复杂度 O(nm)。
*/
int ans = -inf;
auto dfs = [&](auto &&self, int x, int fa) -> vector<int> {
	vector<int> f{0, a[x]};
	int s = 1;
	for (auto y : adj[x]) {
		if (y == fa) {
			continue;
		}
		auto g = self(self, y, x);
		int t = g.size() - 1;
		f.resize(min(m, s + t) + 1, -inf);
		for (int i = s; i >= 1; i--) {
			for (int j = 1; j <= min(t, m - i); j++) {
				f[i + j] = max(f[i + j], f[i] + g[j]);
			}
		}
		s = f.size() - 1;
	}
	if (s == m) {
		ans = max(ans, f[m]);
	}
	return f;
};
dfs(dfs, 1, 0);
