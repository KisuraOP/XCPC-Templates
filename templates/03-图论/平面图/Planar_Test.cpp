/*
Planar G(n, m);
n 为点数，m 为边数，顶点编号 1~n。

G.add(x, y);
加入一条无向边，要求无重边和自环，且恰调用 m 次。

bool ok = G.work();
判定 G 是否是平面图。
Left-Right Planarity Test 算法。
时间复杂度 O(n + m)。
*/

struct Planar {
	using I = array<int, 2>;
	struct P {
		I l, r;
	};
	int n, eid;
	vector<vector<I>> adj;
	vector<int> fr, to, low, low2, ref, le, h, pe;
	vector<vector<int>> out;
	vector<P> stk;
	Planar(int _n, int m) : n(_n), eid(0), adj(n + 1), fr(m + 1), to(m + 1), low(m + 1), low2(m + 1), ref(m + 1, -1), le(m + 1), h(n + 1, -1), pe(n + 1, -1), out(n + 1) {}
	void add(int x, int y) {
		adj[x].push_back({y, ++eid});
		adj[y].push_back({x, eid});
	}
	bool emp(I x) {
		return x[0] == -1 && x[1] == -1;
	}
	int mn(P p) {
		if (emp(p.l)) {
			return low[p.r[0]];
		}
		if (emp(p.r)) {
			return low[p.l[0]];
		}
		return min(low[p.l[0]], low[p.r[0]]);
	}
	bool clash(I x, int e) {
		return !emp(x) && low[x[1]] > low[e];
	}
	void dfs(int v) {
		int e = pe[v];
		for (auto [w, id] : adj[v]) {
			if (fr[id]) {
				continue;
			}
			fr[id] = v;
			to[id] = w;
			low[id] = low2[id] = h[v];
			if (h[w] == -1) {
				pe[w] = id;
				h[w] = h[v] + 1;
				dfs(w);
			} else {
				low[id] = h[w];
			}
			if (e != -1) {
				if (low[id] < low[e]) {
					low2[e] = min(low[e], low2[id]);
					low[e] = low[id];
				} else {
					low2[e] = min(low2[e], low[id] == low[e] ? low2[id] : low[id]);
				}
			}
		}
	}
	bool merge(int id, int e, int bt) {
		P p{{-1, -1}, {-1, -1}};
		int cnt = stk.size() - bt;
		for (int i = 0; i < cnt; i++) {
			P q = stk.back();
			stk.pop_back();
			if (!emp(q.l)) {
				swap(q.l, q.r);
			}
			if (!emp(q.l)) {
				return false;
			}
			if (low[q.r[0]] > low[e]) {
				if (emp(p.r)) {
					p.r = q.r;
				} else {
					ref[p.r[0]] = q.r[1];
				}
				p.r[0] = q.r[0];
			} else {
				ref[q.r[0]] = le[e];
			}
		}
		while (!stk.empty() && (clash(stk.back().l, id) || clash(stk.back().r, id))) {
			P q = stk.back();
			stk.pop_back();
			if (clash(q.r, id)) {
				swap(q.l, q.r);
			}
			if (clash(q.r, id)) {
				return false;
			}
			if (p.r[0] != -1) {
				ref[p.r[0]] = q.r[1];
			}
			if (q.r[0] != -1) {
				p.r[0] = q.r[0];
			}
			if (emp(p.l)) {
				p.l = q.l;
			} else {
				ref[p.l[0]] = q.l[1];
			}
			p.l[0] = q.l[0];
		}
		if (!emp(p.l) || !emp(p.r)) {
			stk.push_back(p);
		}
		return true;
	}
	void tr(I &a, I b, int u) {
		while (a[1] != -1 && to[a[1]] == u) {
			a[1] = ref[a[1]];
		}
		if (a[1] == -1 && a[0] != -1) {
			ref[a[0]] = b[0];
			a[0] = -1;
		}
	}
	void trim(int e) {
		int u = fr[e];
		while (!stk.empty() && mn(stk.back()) == h[u]) {
			stk.pop_back();
		}
		if (!stk.empty()) {
			tr(stk.back().l, stk.back().r, u);
			tr(stk.back().r, stk.back().l, u);
		}
		if (low[e] < h[u]) {
			int hl = stk.back().l[1], hr = stk.back().r[1];
			if (hl != -1 && (hr == -1 || low[hl] > low[hr])) {
				ref[e] = hl;
			} else {
				ref[e] = hr;
			}
		}
	}
	void build() {
		vector<int> cnt(2 * n + 1), ord(eid + 1);
		for (int i = 1; i <= eid; i++) {
			cnt[2 * low[i] + (low2[i] < h[fr[i]])]++;
		}
		for (int i = 1; i <= 2 * n; i++) {
			cnt[i] += cnt[i - 1];
		}
		for (int i = eid; i >= 1; i--) {
			ord[cnt[2 * low[i] + (low2[i] < h[fr[i]])]--] = i;
		}
		for (int i = 1; i <= eid; i++) {
			out[fr[ord[i]]].push_back(ord[i]);
		}
	}
	bool test(int v) {
		int e = pe[v];
		for (auto id : out[v]) {
			int bt = stk.size();
			if (pe[to[id]] == id) {
				if (!test(to[id])) {
					return false;
				}
			} else {
				le[id] = id;
				stk.push_back({{-1, -1}, {id, id}});
			}
			if (low[id] < h[v]) {
				if (id == out[v][0]) {
					le[e] = le[id];
				} else if (!merge(id, e, bt)) {
					return false;
				}
			}
		}
		if (e != -1) {
			trim(e);
		}
		return true;
	}
	bool work() {
		for (int i = 1; i <= n; i++) {
			if (h[i] == -1) {
				h[i] = 0;
				dfs(i);
			}
		}
		build();
		for (int i = 1; i <= n; i++) {
			if (pe[i] == -1 && !test(i)) {
				return false;
			}
		}
		return true;
	}
};

