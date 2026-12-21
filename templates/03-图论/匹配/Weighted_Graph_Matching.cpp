/*
Weighted_GraphMatching G(n)，点从 1 编号。
G.AddEdge(x, y, w) 加无向边，边权为整数。
auto [res, mat] = G.solve()，res 为最大匹配权值。
mat[i] 为与 i 匹配的点，未匹配时为 0。
时间复杂度 O(n^3)。
*/
struct Weighted_GraphMatching {
	struct Q {
		int u, v, w;
	};
	int n, m, N, wm = 0, id = 0;
	vector<vector<Q>> e;
	vector<vector<int>> p;
	vector<int> lab, lk, sl, st, f, s, ed, par;

	Weighted_GraphMatching(int n) : n(n), m(n), N(2 * n + 1),
	e(N, vector<Q>(N)), p(N), lab(N), lk(N), sl(N), st(N), f(N), s(N), ed(N), par(N) {}

	void AddEdge(int x, int y, int w) {
		if (w > e[x][y].w) {
			e[x][y] = {x, y, w};
			e[y][x] = {y, x, w};
			wm = max(wm, w);
		}
	}
	int d(const Q &x) {
		return x.w ? lab[x.u] + lab[x.v] - 2 * x.w : LLONG_MAX;
	}
	void upd(int u, int v) {
		if (e[u][v].w && st[u] != v && d(e[u][v]) < d(e[sl[v]][v])) {
			sl[v] = u;
		}
	}
	void mdf(int u, int w) {
		st[u] = w;
		for (auto v : p[u]) {
			mdf(v, w);
		}
	}
	int gr(int u, int v) {
		while (par[v] != u) {
			v = par[v];
		}
		auto &a = p[u];
		int i = ranges::find(a, v) - a.begin(), k = a.size();
		if (i % 2) {
			reverse(a.begin() + 1, a.end());
			return k - i;
		}
		return i;
	}
	void stm(int u, int v) {
		lk[u] = e[u][v].v;
		if (u > n) {
			auto &a = p[u];
			int r = gr(u, e[u][v].u);
			for (int i = 0; i < r; i++) {
				stm(a[i], a[i ^ 1]);
			}
			stm(a[r], v);
			rotate(a.begin(), a.begin() + r, a.end());
		}
	}
	void aug(int u, int v) {
		int w = st[lk[u]];
		stm(u, v);
		if (w) {
			stm(w, st[f[w]]);
			aug(st[f[w]], w);
		}
	}
	int up(int u) {
		return st[f[st[lk[u]]]];
	}
	void add(int u, int v, int a) {
		int x = n + 1;
		while (st[x]) {
			x++;
		}
		m = max(m, x);
		lab[x] = 0;
		s[x] = 1;
		lk[x] = lk[a];
		p[x].assign(1, a);
		for (auto i : {u, v}) {
			reverse(p[x].begin() + 1, p[x].end());
			for (; i != a; i = up(i)) {
				p[x].push_back(i);
				p[x].push_back(st[lk[i]]);
			}
		}
		mdf(x, x);
		for (auto i : p[x]) {
			par[i] = x;
		}
		sl[x] = 0;
		for (int j = 1; j <= m; j++) {
			int t = 0;
			for (auto i : p[x]) {
				if (e[i][j].w && d(e[i][j]) < d(e[t][j])) {
					t = i;
				}
			}
			e[x][j] = e[t][j];
			e[j][x] = e[j][t];
			if (j <= n && s[st[j]] == 1) {
				upd(j, x);
			}
		}
	}
	void ex(int u) {
		auto &a = p[u];
		int r = gr(u, e[u][f[u]].u), k = a.size();
		st[u] = 0;
		for (int i = 0; i < k; i++) {
			int x = a[i];
			mdf(x, x);
			s[x] = i > r ? 0 : i % 2 * 2 - 1;
			if (s[x] == -1) {
				f[x] = i == r ? f[u] : e[a[i + 1]][x].u;
			}
		}
	}
	bool bfs() {
		vector<int> done(n + 1);
		for (int i = 1; i <= m; i++) {
			sl[i] = 0;
			s[i] = !lk[i];
		}
		while (true) {
			for (int u = 1; u <= n; u++) {
				if (!done[u] && s[st[u]] == 1) {
					done[u] = 1;
					for (int v = 1; v <= m; v++) {
						upd(u, v);
					}
				}
			}
			int x = LLONG_MAX, v = 0;
			for (int i = 1; i <= m; i++) {
				if (st[i] != i || (s[i] == -1 ? i <= n : !sl[i])) {
					continue;
				}
				int t = s[i] == -1 ? lab[i] / 2 : d(e[sl[i]][i]) / (1 + s[i]);
				if (t < x) {
					x = t;
					v = i;
				}
			}
			if (!v) {
				return false;
			}
			for (int i = 1; i <= n; i++) {
				lab[i] -= s[st[i]] * x;
				if (lab[i] <= 0) {
					return false;
				}
			}
			for (int i = n + 1; i <= m; i++) {
				if (st[i] == i) {
					lab[i] += 2 * s[i] * x;
				}
			}
			if (s[v] == -1) {
				ex(v);
			} else if (!s[v]) {
				f[v] = sl[v];
				s[v] = -1;
				s[st[lk[v]]] = 1;
			} else {
				int u = st[sl[v]], a = v;
				++id;
				for (int i = u; i; i = up(i)) {
					ed[i] = id;
				}
				while (a && ed[a] != id) {
					a = up(a);
				}
				if (!a) {
					aug(u, v);
					aug(v, u);
					return true;
				}
				add(u, v, a);
			}
		}
	}
	pair<int, vector<int>> solve() {
		for (int i = 1; i <= n; i++) {
			st[i] = i;
			lab[i] = wm;
			for (int j = 1; j < i && !lk[i]; j++) {
				if (!lk[j] && wm && e[i][j].w == wm) {
					lk[i] = j;
					lk[j] = i;
				}
			}
		}
		while (bfs());
		int res = 0;
		for (int i = 1; i <= n; i++) {
			res += e[i][lk[i]].w;
		}
		return {res / 2, lk};
	}
};