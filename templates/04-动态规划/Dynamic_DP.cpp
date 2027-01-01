/*
依赖 HLD.cpp 和 SegTree_Packaged.cpp。
int ans = modify(x, v);
将 a[x] 改为 v，返回整棵树最大权独立集的权值和。
初始答案为 max(f[1][0], f[1][1])。
建树时间复杂度 O(n)，单次修改 O(log^2 n)。
*/
struct Info {
	int a = 0, b = -inf, c = -inf, d = 0;
	int best() {
		return max(a, c);
	}
};
Info operator+(const Info &x, const Info &y) {
	return {
		max(x.a + y.a, x.b + y.c), max(x.a + y.b, x.b + y.d),
		max(x.c + y.a, x.d + y.c), max(x.c + y.b, x.d + y.d)
	};
}

HLD h(adj, 1);
vector<Info> b(n + 1);
vector<array<int, 2>> f(n + 1);
vector<int> ed(n + 1);
for (int i = n; i; i--) {
	int x = h.rev[i], y = h.son[x];
	int u = 0, v = a[x];
	for (auto z : adj[x]) {
		if (z != h.fa[x] && z != y) {
			u += max(f[z][0], f[z][1]);
			v += f[z][0];
		}
	}
	b[i] = {u, u, v, -inf};
	f[x] = {u + max(f[y][0], f[y][1]), v + f[y][0]};
	ed[x] = y ? ed[y] : i;
}

SegTree<Info> seg(b);
auto modify = [&](int x, int v) {
	int du = 0, dv = v - a[x];
	a[x] = v;
	while (x) {
		int t = h.top[x], i = h.dfn[x];
		b[i].a += du;
		b[i].b += du;
		b[i].c += dv;
		seg.modify(i, b[i]);
		auto s = seg.query(h.dfn[t], ed[t]);
		du = s.best() - max(f[t][0], f[t][1]);
		dv = s.a - f[t][0];
		f[t] = {s.a, s.c};
		x = h.fa[t];
	}
	return max(f[1][0], f[1][1]);
};
