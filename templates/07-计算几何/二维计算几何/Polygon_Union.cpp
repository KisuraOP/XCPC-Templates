/*
多边形面积并（Polygon_Union.cpp）
Polygon_Union.cpp
├─ Point.cpp：P（==）、T
└─ Line.cpp：L
需 T = double 和 __float128，注意精度问题。

area_union(pg) 返回 ans，ans[i] 为至少被 i+1 个简单多边形覆盖的面积。
时间复杂度 O(n + E^2 log E)，n 为多边形个数，E 为总边数。
*/
vector<double> area_union(vector<vector<P>> pg) {
	using R = __float128;
	auto det = [](P a, P b, P c) {
		return (R(b.x) - a.x) * (R(c.y) - a.y) - (R(b.y) - a.y) * (R(c.x) - a.x);
	};
	int n = pg.size();
	vector<L> edges;
	vector<int> owner;
	for (int i = 0; i < n; i++) {
		auto &p = pg[i];
		int m = p.size();
		R s = 0;
		for (int j = 0; j < m; j++) {
			s += det(p[0], p[j], p[(j + 1) % m]);
		}
		if (!s) {
			continue;
		}
		if (s < 0) {
			reverse(p.begin(), p.end());
		}
		for (int j = 0; j < m; j++) {
			P a = p[j], b = p[(j + 1) % m];
			if (a != b) {
				edges.emplace_back(a, b);
				owner.push_back(i);
			}
		}
	}
	vector<R> sum(n);
	int m = edges.size();
	for (int i = 0; i < m; i++) {
		auto [a, b] = edges[i];
		vector<pair<R, int>> ev = {{0, 0}, {1, 0}};
		auto pos = [&](P p) {
			if (abs(b.x - a.x) > abs(b.y - a.y)) {
				return (R(p.x) - a.x) / (R(b.x) - a.x);
			}
			return (R(p.y) - a.y) / (R(b.y) - a.y);
		};
		auto add = [&](R t, int v) {
			ev.emplace_back(clamp(t, R(0), R(1)), v);
		};
		for (int j = 0; j < m; j++) {
			if (owner[i] == owner[j]) {
				continue;
			}
			auto [u, v] = edges[j];
			R x = det(a, b, u), y = det(a, b, v);
			if (!x && !y) {
				R l = pos(u), r = pos(v);
				if (j < i || l > r) {
					add(l, 1);
					add(r, -1);
				}
			} else if ((x < 0) != (y < 0)) {
				R z = det(u, v, a), w = det(u, v, b);
				R t;
				if (!x || !y || z == w || (i < j && z && w)) {
					t = (x * pos(v) - y * pos(u)) / (x - y);
				} else {
					t = z / (z - w);
				}
				add(t, x < 0 ? -1 : 1);
			}
		}
		sort(ev.begin(), ev.end());
		int cnt = 0;
		R last = 0, s = det(edges[0].a, a, b);
		for (auto [t, v] : ev) {
			if (t > last && 0 <= cnt && cnt < n) {
				sum[cnt] += (t - last) * s;
			}
			cnt += v;
			last = t;
		}
	}
	vector<double> ans(n);
	for (int i = 0; i < n; i++) {
		ans[i] = fabsl(sum[i] / 2);
	}
	return ans;
}
