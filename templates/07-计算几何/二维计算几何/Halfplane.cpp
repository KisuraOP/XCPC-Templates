/*
半平面交（Halfplane.cpp）
Halfplane.cpp
├─ Point.cpp：P（-、==、<）、T、half
└─ Line.cpp：L
需 T = double，注意精度问题。

halfplane(l, lim = 1e9) 返回有向直线左侧与 [-lim, lim]^2 的交。
忽略零方向，顶点按逆时针排列，无面积时返回空。
时间复杂度 O(n log n)。
*/
vector<P> halfplane(vector<L> l, T lim = 1e9) {
	if (lim <= 0) {
		return {};
	}
	P a(-lim, -lim), b(lim, -lim), c(lim, lim), d(-lim, lim);
	l.insert(l.end(), {L(a, b), L(b, c), L(c, d), L(d, a)});
	using R = __float128;
	struct H {
		R a, b, c;
	};
	vector<H> h;
	vector<tuple<int, R, R, int>> ord;
	for (auto [u, v] : l) {
		if (u == v) {
			continue;
		}
		P e = v - u;
		R x = R(u.y) - v.y, y = R(v.x) - u.x;
		R z = R(u.y) * v.x - R(u.x) * v.y;
		R k = x ? y / x : -numeric_limits<T>::infinity();
		R t = x ? x : y;
		ord.emplace_back(half(e), k, -z / (t < 0 ? -t : t), h.size());
		h.push_back({x, y, z});
	}
	sort(ord.begin(), ord.end());
	auto meet = [](H u, H v) {
		return H{u.c * v.b - u.b * v.c, u.a * v.c - u.c * v.a, u.a * v.b - u.b * v.a};
	};
	auto out = [&](H u, H v, H w) {
		auto [x, y, z] = meet(u, v);
		R a = w.a * x, b = w.b * y, c = w.c * z;
		R err = max({a, -a, b, -b, c, -c}) * 1e-31L;
		return a + b - c <= err;
	};
	deque<H> q;
	int n = ord.size();
	for (int i = 0; i < n; i++) {
		auto [s, k, t, id] = ord[i];
		if (i && get<0>(ord[i - 1]) == s && get<1>(ord[i - 1]) == k) {
			continue;
		}
		H w = h[id];
		while (q.size() > 1 && out(q[q.size() - 2], q.back(), w)) {
			q.pop_back();
		}
		while (q.size() > 1 && out(q[0], q[1], w)) {
			q.pop_front();
		}
		if (!q.empty() && meet(q.back(), w).c <= 0) {
			return {};
		}
		q.push_back(w);
	}
	while (q.size() > 2 && out(q[q.size() - 2], q.back(), q.front())) {
		q.pop_back();
	}
	while (q.size() > 2 && out(q[0], q[1], q.back())) {
		q.pop_front();
	}
	vector<P> p;
	n = q.size();
	if (n < 3 || meet(q.back(), q.front()).c <= 0) {
		return {};
	}
	for (int i = 0; i < n; i++) {
		auto [x, y, z] = meet(q[i], q[(i + 1) % n]);
		p.emplace_back(x / z, y / z);
	}
	p.erase(unique(p.begin(), p.end()), p.end());
	if (p.front() == p.back()) {
		p.pop_back();
	}
	if (p.size() < 3) {
		return {};
	}
	rotate(p.begin(), min_element(p.begin(), p.end()), p.end());
	return p;
}
