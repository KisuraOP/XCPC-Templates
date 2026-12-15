/*
闵可夫斯基和（Minkowski.cpp）
依赖 Point.cpp。

minkowski(a, b) 返回 a 与 b 的闵可夫斯基和，顶点按逆时针排列，从 y 最小、再 x 最小的点开始。
要求 a、b 为逆时针凸多边形。
复杂度 O(n + m)。

T = double 时注意精度问题。
*/
vector<P> mink_norm(vector<P> p) {
	vector<P> q;
	for (auto x : p) {
		if (q.empty() || x != q.back()) {
			q.push_back(x);
		}
	}
	while (q.size() > 1 && q.back() == q.front()) {
		q.pop_back();
	}
	int n = q.size();
	if (n <= 1) {
		return q;
	}
	T s = 0;
	for (int i = 0; i < n; i++) {
		s += cross(q[i] - q[0], q[(i + 1) % n] - q[0]);
	}
	if (sgn(s) == 0) {
		P lo = q[0], hi = q[0];
		for (auto x : q) {
			if (x.y < lo.y || (x.y == lo.y && x.x < lo.x)) {
				lo = x;
			}
			if (x.y > hi.y || (x.y == hi.y && x.x > hi.x)) {
				hi = x;
			}
		}
		return {lo, hi};
	}
	int k = 0;
	for (int i = 1; i < n; i++) {
		if (q[i].y < q[k].y || (q[i].y == q[k].y && q[i].x < q[k].x)) {
			k = i;
		}
	}
	rotate(q.begin(), q.begin() + k, q.end());
	vector<P> r;
	for (auto x : q) {
		while (r.size() >= 2 && sgn(cross(r[r.size() - 1] - r[r.size() - 2], x - r.back())) == 0) {
			r.pop_back();
		}
		r.push_back(x);
	}
	while (r.size() >= 3 && sgn(cross(r.back() - r[r.size() - 2], r[0] - r.back())) == 0) {
		r.pop_back();
	}
	return r;
}

vector<P> minkowski(vector<P> a, vector<P> b) {
	a = mink_norm(a);
	b = mink_norm(b);
	if (a.empty() || b.empty()) {
		return {};
	}
	if (a.size() == 1) {
		for (P &x : b) {
			x = x + a[0];
		}
		return b;
	}
	if (b.size() == 1) {
		for (P &x : a) {
			x = x + b[0];
		}
		return a;
	}
	int n = a.size(), m = b.size();
	vector<P> ea(n), eb(m);
	for (int i = 0; i < n; i++) {
		ea[i] = a[(i + 1) % n] - a[i];
	}
	for (int i = 0; i < m; i++) {
		eb[i] = b[(i + 1) % m] - b[i];
	}
	P u = a[0] + b[0];
	vector<P> r;
	r.push_back(u);
	int i = 0, j = 0;
	while (i < n || j < m) {
		P e;
		if (i == n) {
			e = eb[j++];
		} else if (j == m) {
			e = ea[i++];
		} else if (sgn(cross(ea[i], eb[j])) == 0 && half(ea[i]) == half(eb[j])) {
			e = ea[i] + eb[j];
			i++;
			j++;
		} else if (ang_cmp(ea[i], eb[j])) {
			e = ea[i++];
		} else {
			e = eb[j++];
		}
		u = u + e;
		r.push_back(u);
	}
	r.pop_back();
	return r;
}