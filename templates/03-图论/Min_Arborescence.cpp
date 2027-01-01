/*
auto [sum, fa] = dmst(n, rt, e);
顶点 1-index，e[i] = {w, x, y} 表示从 x 到 y 的边，边权为 w。
fa[x] 表示最小树形图中 x 的父亲，fa[rt] = 0。
sum 表示最小树形图的边权和。无解时返回 {0, {}}。
时间复杂度 O(n + m log m)。
*/
using i128 = __int128;
pair<int, vector<int>> dmst(int n, int rt, auto &e) {
	int m = e.size(), tot = n;
	vector<i128> w(m + 1);
	vector<int> l(m + 1), r(m + 1), d(m + 1);
	auto merge = [&](auto self, int x, int y) -> int {
		if (!x || !y) {
			return x | y;
		}
		if (w[x] > w[y]) {
			swap(x, y);
		}
		w[y] -= w[x];
		r[x] = self(self, r[x], y);
		if (d[l[x]] < d[r[x]]) {
			swap(l[x], r[x]);
		}
		d[x] = d[r[x]] + 1;
		return x;
	};
	int N = 2 * n;
	vector<int> h(N), p(N), up(N), in(N), vis(N);
	auto find = [&](auto self, int x) -> int {
		return p[x] ? p[x] = self(self, p[x]) : x;
	};
	for (int i = 1; i <= m; i++) {
		auto [v, x, y] = e[i - 1];
		w[i] = v;
		d[i] = 1;
		h[y] = merge(merge, h[y], i);
	}
	vis[rt] = -1;
	for (int s = 1; s <= n; s++) {
		int x = s;
		while (!vis[x]) {
			int i = h[x];
			if (!i) {
				return {};
			}
			h[x] = merge(merge, l[i], r[i]);
			int y = find(find, e[i - 1][1]);
			if (x == y) {
				continue;
			}
			vis[x] = s;
			in[x] = i;
			if (vis[y] == s) {
				tot++;
				while (y != tot) {
					h[tot] = merge(merge, h[tot], h[y]);
					p[y] = up[y] = tot;
					y = find(find, e[in[y] - 1][1]);
				}
			}
			x = y;
		}
	}
	i128 sum = 0;
	vector<int> fa(n + 1);
	for (int i = tot; i; i--) {
		if (in[i]) {
			auto [v, x, y] = e[in[i] - 1];
			sum += v;
			fa[y] = x;
			while (in[y]) {
				in[y] = 0;
				y = up[y];
			}
		}
	}
	return {sum, move(fa)};
}
