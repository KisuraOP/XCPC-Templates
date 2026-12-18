/*
圆面积并（Circle_Union.cpp）
Circle_Union.cpp
└─ Circle.cpp：C
   ├─ Point.cpp：P（==）、pi
   └─ Line.cpp
需 T = double 和 __float128，注意精度问题。

area_union(vector<C> c) 返回 ans，ans[i] 为至少被 i+1 个圆覆盖的面积。
时间复杂度 O(n^2 log n)。
*/
vector<double> area_union(vector<C> c) {
	int n = c.size();
	vector<double> ans(n);
	vector<C> v;
	vector<int> mul;
	int m = 0;
	for (auto x : c) {
		if (x.r <= 0) {
			continue;
		}
		int j = 0;
		while (j < m && !(v[j].o == x.o && v[j].r == x.r)) {
			j++;
		}
		if (j == m) {
			v.push_back(x);
			mul.push_back(0);
			m++;
		}
		mul[j]++;
	}
	if (!m) {
		return ans;
	}
	using Q = __float128;
	vector<Q> sum(n);
	for (int i = 0; i < m; i++) {
		Q r = v[i].r, x = v[i].o.x, y = v[i].o.y;
		int cnt = 0;
		auto key = [](Q x, Q y) {
			if (y > 0) {
				return pair<int, Q>(1, -x / y);
			}
			if (y < 0) {
				return pair<int, Q>(3, -x / y);
			}
			return pair<int, Q>(x > 0 ? 0 : 2, 0);
		};
		vector<tuple<pair<int, Q>, int, Q, Q>> ev;
		for (int j = 0; j < m; j++) {
			if (i == j) {
				continue;
			}
			Q dx = v[j].o.x - x, dy = v[j].o.y - y;
			Q d = dx * dx + dy * dy;
			Q u = r + v[j].r, w = r - v[j].r;
			if (d <= w * w) {
				if (w < 0) {
					cnt += mul[j];
				}
				continue;
			}
			if (d >= u * u) {
				continue;
			}
			Q z = (u * u - d) * (d - w * w);
			Q h = sqrtl(z);
			h = (h + z / h) / 2;
			Q t = (d + u * w) / (2 * d);
			h /= 2 * d;
			Q a = dx * t + dy * h, b = dy * t - dx * h;
			Q c = dx * t - dy * h, e = dy * t + dx * h;
			auto l = key(a, b), p = key(c, e);
			if (l == p) {
				if (t < 0) {
					cnt += mul[j];
				}
				continue;
			}
			if (l > p) {
				cnt += mul[j];
			}
			ev.emplace_back(l, mul[j], a, b);
			ev.emplace_back(p, -mul[j], c, e);
		}
		sort(ev.begin(), ev.end());
		ev.emplace_back(pair<int, Q>(4, 0), 0, r, 0);
		x -= v[0].o.x;
		y -= v[0].o.y;
		Q a = r, b = 0;
		auto pre = key(a, b);
		for (auto [ang, delta, c, e] : ev) {
			double t = atan2l(a * e - b * c, a * c + b * e);
			if (t < 0 || (pre.first == 0 && ang.first == 4)) {
				t += 2 * pi;
			}
			double s = t - sinl(t);
			if (t < 0.01L) {
				double z = t * t;
				s = t * z * (1.L / 6 - z * (1.L / 120 - z / 5040));
			}
			Q area = ((x + a) * (y + e) - (y + b) * (x + c) + r * r * s) / 2;
			if (ang > pre) {
				for (int k = cnt; k < cnt + mul[i]; k++) {
					sum[k] += area;
				}
			}
			cnt += delta;
			a = c;
			b = e;
			pre = ang;
		}
	}
	for (int i = 0; i < n; i++) {
		ans[i] = sum[i];
	}
	return ans;
}
