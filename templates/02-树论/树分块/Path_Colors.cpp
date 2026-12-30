/*
依赖 Key_Block.cpp。c[x] 为点 x 的颜色，取值 [0, C)。

ask(x, y);
返回路径 x 到 y 上不同颜色的数量。

预处理时间复杂度 O(nm + m^2 C / 64)，单次查询时间复杂度 O(B + m + C / 64)。
*/
vector f(m + 1, vector<bitset<C>>(m + 1));
for (int x = 1; x <= n; x++) {
	if (id[x]) {
		bitset<C> s;
		for (int y = x; y; y = fa[y]) {
			s.set(c[y]);
			if (id[y]) {
				f[id[x]][id[y]] = s;
			}
		}
	}
}
auto ask = [&](int x, int y) -> int {
	bitset<C> s;
	int u = x, v = y;
	while (up[u] != up[v]) {
		if (dep[up[u]] > dep[up[v]]) {
			u = up[u];
		} else {
			v = up[v];
		}
	}
	auto add = [&](int a, int b) {
		if (a != b) {
			while (!id[a]) {
				s.set(c[a]);
				a = fa[a];
			}
			s |= f[id[a]][id[b]];
		}
	};
	add(x, u);
	add(y, v);
	while (u != v) {
		if (dep[u] < dep[v]) {
			swap(u, v);
		}
		s.set(c[u]);
		u = fa[u];
	}
	s.set(c[u]);
	return s.count();
};
