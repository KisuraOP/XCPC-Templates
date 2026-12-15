/*
圆面积并（Circle_Union.cpp）
依赖 Circle.cpp（其依赖 Point.cpp、Line.cpp）。
需 T = double。

area_union(vector<C> c) 返回 ans，ans[i] 为至少被 i+1 个圆覆盖的面积。
复杂度 O(n^2 log n)。
*/
vector<double> area_union(vector<C> c) {
	int n = c.size();
	vector<double> ans(n);
	vector<C> v;
	for (auto x : c) {
		if (x.r > eps) {
			v.push_back(x);
		}
	}
	int m = v.size();
	if (m == 0) {
		return ans;
	}
	P o;
	for (auto x : v) {
		o = o + x.o;
	}
	o = o / m;
	for (C &x : v) {
		x.o = x.o - o;
	}
	vector<int> id(m, -1), mul(m);
	for (int i = 0; i < m; i++) {
		if (id[i] != -1) {
			continue;
		}
		id[i] = i;
		int k = 1;
		for (int j = i + 1; j < m; j++) {
			if (id[j] == -1 && dis(v[i].o, v[j].o) <= eps && fabsl(v[i].r - v[j].r) <= eps) {
				id[j] = i;
				k++;
			}
		}
		mul[i] = k;
	}
	vector<double> diff(n + 1);
	for (int i = 0; i < m; i++) {
		if (id[i] != i) {
			continue;
		}
		C ci = v[i];
		int base = 0;
		vector<pair<double, int>> ev;
		for (int j = 0; j < m; j++) {
			if (id[j] == i) {
				continue;
			}
			double d = dis(ci.o, v[j].o);
			if (d + ci.r <= v[j].r + eps) {
				base++;
				continue;
			}
			if (d >= ci.r + v[j].r - eps || d + v[j].r <= ci.r + eps) {
				continue;
			}
			double co = (d + (ci.r - v[j].r) * (ci.r + v[j].r) / d) / (2 * ci.r);
			co = max(-1.0L, min(1.0L, co));
			double a = acosl(co);
			double b = atan2l(v[j].o.y - ci.o.y, v[j].o.x - ci.o.x);
			if (b < 0) {
				b += 2 * pi;
			}
			double l = b - a, r = b + a;
			if (l < 0) {
				l += 2 * pi;
			}
			if (r >= 2 * pi) {
				r -= 2 * pi;
			}
			if (l == r) {
				if (co < 0) {
					base++;
				}
				continue;
			}
			if (l > r) {
				base++;
			}
			ev.push_back({l, 1});
			ev.push_back({r, -1});
		}
		sort(ev.begin(), ev.end());
		auto add_arc = [&](double l, double r, int cnt) {
			P p = ci.o + P(cosl(l), sinl(l)) * ci.r;
			P q = ci.o + P(cosl(r), sinl(r)) * ci.r;
			double val = (cross(ci.o, q - p) + ci.r * ci.r * (r - l)) / 2;
			diff[cnt] += val;
			diff[cnt + mul[i]] -= val;
		};
		int cur = base;
		double pre = 0;
		int ne = ev.size();
		for (int e = 0; e < ne;) {
			double a = ev[e].first;
			if (a > pre) {
				add_arc(pre, a, cur);
			}
			while (e < ne && ev[e].first == a) {
				cur += ev[e].second;
				e++;
			}
			pre = a;
		}
		if (pre < 2 * pi) {
			add_arc(pre, 2 * pi, cur);
		}
	}
	double sum = 0;
	for (int i = 0; i < n; i++) {
		sum += diff[i];
		ans[i] = sum;
	}
	return ans;
}
