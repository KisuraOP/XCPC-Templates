/*
a 为点权，顶点 1-index。
int ans = modify(x, v);
将 a[x] 改为 v，返回整棵树最大权独立集的权值和。
初始答案为 tr[1][1].best()。
建树时间复杂度 O(n)，单次修改 O(log^2 n)。
*/
struct Mat {
	int a = 0, b = -inf, c = -inf, d = 0;
	Mat operator*(Mat y) {
		return {
			max(a + y.a, b + y.c), max(a + y.b, b + y.d),
			max(c + y.a, d + y.c), max(c + y.b, d + y.d)
		};
	}
	int best() {
		return max(a, c);
	}
};
vector<int> fa(n + 1), sz(n + 1), son(n + 1), top(n + 1), pos(n + 1);
auto dfs = [&](auto &&self, int x) -> void {
	sz[x] = 1;
	for (auto y : adj[x]) {
		if (y == fa[x]) {
			continue;
		}
		fa[y] = x;
		self(self, y);
		sz[x] += sz[y];
		if (sz[y] > sz[son[x]]) {
			son[x] = y;
		}
	}
};
dfs(dfs, 1);

vector<vector<Mat>> tr(n + 1);
auto build = [&](auto &&self, int t) -> void {
	auto &b = tr[t];
	int len = 0, m = 1;
	for (int x = t; x; x = son[x]) {
		len++;
	}
	while (m < len) {
		m <<= 1;
	}
	b.resize(m * 2);
	for (int x = t; x; x = son[x]) {
		top[x] = t;
		pos[x] = m++;
		int u = 0, v = a[x];
		for (auto y : adj[x]) {
			if (y != fa[x] && y != son[x]) {
				self(self, y);
				u += tr[y][1].best();
				v += tr[y][1].a;
			}
		}
		b[pos[x]] = {u, u, v, -inf};
	}
	for (int p = pos[t] - 1; p; p--) {
		b[p] = b[p << 1] * b[p << 1 | 1];
	}
};
build(build, 1);

auto modify = [&](int x, int v) {
	int du = 0, dv = v - a[x];
	a[x] = v;
	while (x) {
		int t = top[x], p = pos[x];
		auto &b = tr[t];
		Mat old = b[1];
		b[p].a += du;
		b[p].b += du;
		b[p].c += dv;
		for (p >>= 1; p; p >>= 1) {
			b[p] = b[p << 1] * b[p << 1 | 1];
		}
		du = b[1].best() - old.best();
		dv = b[1].a - old.a;
		x = fa[t];
	}
	return tr[1][1].best();
};
