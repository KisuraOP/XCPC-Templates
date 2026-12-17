/*
三角剖分（Triangulation_NLogN.cpp）
依赖 Point.cpp。
仅支持整数坐标。

p[1..n] 为逆时针简单多边形，n >= 3，边界无三连续共线，允许非连续共线。
vector<array<int, 3>> ans = triangulate(p);
返回 n - 2 个三角形，顶点编号按逆时针排列。
时间复杂度 O(n log n)。
*/
using i128 = __int128;
vector<array<int, 3>> triangulate(vector<P> p) {
	int n = p.size() - 1, qv = 0;
	auto it = minmax_element(p.begin() + 1, p.end());
	i128 M = it.second->x - it.first->x + 1;
	vector<i128> Y(n + 1);
	for (int i = 1; i <= n; i++) {
		Y[i] = p[i].y * M + p[i].x;
	}
	auto crs = [&](int a, int b, int c) -> i128 {
		return (i128)(p[b].x - p[a].x) * (p[c].y - p[a].y) - (i128)(p[b].y - p[a].y) * (p[c].x - p[a].x);
	};
	vector<int> lo(n + 1), hi(n + 1);
	for (int e = 1; e <= n; e++) {
		lo[e] = Y[e] < Y[e % n + 1] ? e : e % n + 1;
		hi[e] = Y[e] > Y[e % n + 1] ? e : e % n + 1;
	}
	auto ty = [&](int v) {
		int a = (v + n - 2) % n + 1, b = v % n + 1;
		if ((Y[a] > Y[v]) != (Y[b] > Y[v])) {
			return Y[a] > Y[v] ? 4 : 5;
		}
		return (Y[a] > Y[v] ? 2 : 0) + (crs(a, v, b) <= 0);
	};
	auto cmpy = [&](int a, int b) {
		return Y[a] > Y[b];
	};
	vector<int> o(n);
	iota(o.begin(), o.end(), 1);
	sort(o.begin(), o.end(), cmpy);
	vector<int> h(n + 1);
	vector<array<int, 2>> d;
	auto cmp = [&](int a, int b) {
		if (a < 0 || b < 0) {
			if (a < 0 && b < 0) {
				return false;
			}
			int e = a < 0 ? b : a;
			return (crs(lo[e], hi[e], qv) < 0) != (a < 0);
		}
		int x = lo[a], y = lo[b];
		if (Y[x] > Y[y]) {
			return crs(y, hi[b], x) > 0;
		}
		if (Y[x] < Y[y]) {
			return crs(x, hi[a], y) < 0;
		}
		return crs(x, hi[a], hi[b]) < 0;
	};
	set<int, decltype(cmp)> s(cmp);
	for (auto v : o) {
		int e1 = (v + n - 2) % n + 1, e2 = v, t = ty(v);
		if (t <= 1) {
			if (t == 1) {
				qv = v;
				int el = *prev(s.lower_bound(-1));
				d.push_back({v, h[el]});
				h[el] = v;
			}
			s.insert(e1);
			s.insert(e2);
			h[e2] = v;
		} else if (t >= 4) {
			int eo = t == 4 ? e1 : e2, en = t == 4 ? e2 : e1;
			int el = t == 4 ? e1 : *prev(s.find(e2));
			if (ty(h[el]) == 3) {
				d.push_back({v, h[el]});
			}
			if (t == 5) {
				h[el] = v;
			}
			s.erase(eo);
			s.insert(en);
			h[en] = v;
		} else {
			if (ty(h[e1]) == 3) {
				d.push_back({v, h[e1]});
			}
			if (t == 3) {
				int el = *prev(s.find(e2));
				if (ty(h[el]) == 3) {
					d.push_back({v, h[el]});
				}
				h[el] = v;
			}
			s.erase(e1);
			s.erase(e2);
		}
	}
	vector<array<int, 2>> e;
	for (int i = 1; i <= n; i++) {
		e.push_back({i, i % n + 1});
	}
	e.insert(e.end(), d.begin(), d.end());
	sort(e.begin(), e.end());
	e.erase(unique(e.begin(), e.end()), e.end());
	int E = e.size();
	vector<vector<int>> g(n + 1);
	vector<int> to(2 * E), nx(2 * E);
	for (int i = 0; i < E; i++) {
		g[e[i][0]].push_back(2 * i);
		g[e[i][1]].push_back(2 * i + 1);
		to[2 * i] = e[i][1];
		to[2 * i + 1] = e[i][0];
	}
	for (int u = 1; u <= n; u++) {
		sort(g[u].begin(), g[u].end(), [&](int x, int y) {
			return (to[x] - u + n) % n < (to[y] - u + n) % n;
		});
		int m = g[u].size();
		for (int i = 0; i < m; i++) {
			nx[g[u][i] ^ 1] = g[u][(i + m - 1) % m];
		}
	}
	vector<char> vs(2 * E);
	int k0 = lower_bound(e.begin(), e.end(), array<int, 2>{1, 2}) - e.begin();
	for (int x = 2 * k0 + 1; !vs[x]; x = nx[x]) {
		vs[x] = 1;
	}
	vector<array<int, 3>> ans;
	auto put = [&](int a, int b, int c) {
		if (crs(a, b, c) < 0) {
			swap(b, c);
		}
		ans.push_back({a, b, c});
	};
	for (int i = 0; i < 2 * E; i++) {
		if (vs[i]) {
			continue;
		}
		vector<int> f;
		for (int x = i; !vs[x]; x = nx[x]) {
			vs[x] = 1;
			f.push_back(to[x ^ 1]);
		}
		int k = min_element(f.begin(), f.end(), cmpy) - f.begin();
		int bt = max_element(f.begin(), f.end(), cmpy) - f.begin();
		deque<int> q(1, f[k]);
		int a = (k + 1) % f.size(), b = (k + f.size() - 1) % f.size();
		while (a != bt || b != bt) {
			int u, s = 0;
			if (b == bt || (a != bt && Y[f[a]] > Y[f[b]])) {
				u = f[a];
				a = (a + 1) % f.size();
			} else {
				u = f[b];
				b = (b + f.size() - 1) % f.size();
				s = 1;
			}
			if (s == 0) {
				while (q.size() >= 2 && crs(u, q[0], q[1]) < 0) {
					put(u, q[0], q[1]);
					q.pop_front();
				}
				q.push_front(u);
			} else {
				while (q.size() >= 2 && crs(q[q.size() - 2], q.back(), u) < 0) {
					put(q[q.size() - 2], q.back(), u);
					q.pop_back();
				}
				q.push_back(u);
			}
		}
		int qs = q.size();
		for (int j = 0; j + 1 < qs; j++) {
			put(f[bt], q[j], q[j + 1]);
		}
	}
	return ans;
}
