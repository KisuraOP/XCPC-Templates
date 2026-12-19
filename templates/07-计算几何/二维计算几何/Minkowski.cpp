/*
闵可夫斯基和（Minkowski.cpp）
Minkowski.cpp
└─ Point.cpp：P（+、-、==）、T、ang_cmp、cross、half、sgn

minkowski(a, b) 返回 a 与 b 的闵可夫斯基和，顶点按逆时针排列，从 y 最小、再 x 最小的点开始。
要求 a、b 为逆时针凸多边形。
复杂度 O(n + m)。

T = double 时注意精度问题。
*/
vector<P> mink_norm(vector<P> q) {
	q.erase(unique(q.begin(), q.end()), q.end());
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
	auto by_y = [](P a, P b) {
		return tie(a.y, a.x) < tie(b.y, b.x);
	};
	auto [lo, hi] = minmax_element(q.begin(), q.end(), by_y);
	if (!sgn(s)) {
		return {*lo, *hi};
	}
	rotate(q.begin(), lo, q.end());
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
	if (b.size() == 1) {
		swap(a, b);
	}
	if (a.size() == 1) {
		for (auto &x : b) {
			x = x + a[0];
		}
		return b;
	}
	auto edges = [](vector<P> &p) {
		int n = p.size();
		vector<P> e;
		for (int i = 0; i < n; i++) {
			e.push_back(p[(i + 1) % n] - p[i]);
		}
		return e;
	};
	auto ea = edges(a), eb = edges(b);
	int n = a.size(), m = b.size();
	P u = a[0] + b[0];
	vector<P> r{u};
	int i = 0, j = 0;
	while (i < n || j < m) {
		P e;
		if (i < n && j < m && !sgn(cross(ea[i], eb[j])) && half(ea[i]) == half(eb[j])) {
			e = ea[i++] + eb[j++];
		} else if (j == m || (i < n && ang_cmp(ea[i], eb[j]))) {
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