/*
半平面交（Halfplane.cpp）
依赖 Point.cpp、Line.cpp。
需 T = double。

halfplane(l, lim = 1e9) 返回若干有向直线的左半平面交（限制在 [-lim, lim]^2 内），顶点按逆时针排列。
lim 为坐标绝对值上限。
复杂度 O(n log n)。
*/
bool hp_out(L a, L b, L c) {
	P x = line_inter(b, c);
	return side(a, x) < 0;
}

vector<P> halfplane(vector<L> l, T lim = 1e9) {
	if (lim <= 0) {
		return {};
	}
	l.push_back(L(P(-lim, -lim), P(lim, -lim)));
	l.push_back(L(P(lim, -lim), P(lim, lim)));
	l.push_back(L(P(lim, lim), P(-lim, lim)));
	l.push_back(L(P(-lim, lim), P(-lim, -lim)));
	vector<L> ls;
	for (auto x : l) {
		if (sgn(len2(x.b - x.a)) != 0) {
			ls.push_back(x);
		}
	}
	sort(ls.begin(), ls.end(), [](L a, L b) {
		P u = a.b - a.a, v = b.b - b.a;
		if (cross(u, v) == 0 && dot(u, v) > 0) {
			return side(a, b.a) < 0;
		}
		return ang_cmp(u, v);
	});
	deque<L> q;
	for (int i = 0; i < ls.size(); i++) {
		P v = ls[i].b - ls[i].a;
		if (i > 0) {
			P w = ls[i - 1].b - ls[i - 1].a;
			if (cross(w, v) == 0 && dot(w, v) > 0) {
				continue;
			}
		}
		while (q.size() > 1 && hp_out(ls[i], q.back(), q[q.size() - 2])) {
			q.pop_back();
		}
		while (q.size() > 1 && hp_out(ls[i], q[0], q[1])) {
			q.pop_front();
		}
		if (!q.empty() && cross(q.back().b - q.back().a, v) <= 0) {
			return {};
		}
		q.push_back(ls[i]);
	}
	while (q.size() > 1 && hp_out(q[0], q.back(), q[q.size() - 2])) {
		q.pop_back();
	}
	while (q.size() > 1 && hp_out(q.back(), q[0], q[1])) {
		q.pop_front();
	}
	if (q.size() < 3) {
		return {};
	}
	for (int i = 0; i < q.size(); i++) {
		L a = q[i], b = q[(i + 1) % q.size()];
		if (sgn(cross(a.b - a.a, b.b - b.a)) == 0) {
			return {};
		}
	}
	vector<P> r;
	for (int i = 0; i < q.size(); i++) {
		r.push_back(line_inter(q[i], q[(i + 1) % q.size()]));
	}
	vector<P> c;
	for (auto x : r) {
		if (c.empty() || dis(c.back(), x) > eps) {
			c.push_back(x);
		}
	}
	while (c.size() > 1 && dis(c.front(), c.back()) <= eps) {
		c.pop_back();
	}
	if (c.size() < 3) {
		return {};
	}
	int k = 0;
	for (int i = 1; i < c.size(); i++) {
		if (c[i] < c[k]) {
			k = i;
		}
	}
	rotate(c.begin(), c.begin() + k, c.end());
	vector<P> s;
	for (auto x : c) {
		while (s.size() >= 2 && sgn(cross(s.back() - s[s.size() - 2], x - s.back())) == 0) {
			s.pop_back();
		}
		s.push_back(x);
	}
	while (s.size() >= 3 && sgn(cross(s.back() - s[s.size() - 2], s[0] - s.back())) == 0) {
		s.pop_back();
	}
	if (s.size() < 3) {
		return {};
	}
	T a2 = 0;
	for (int i = 0; i < s.size(); i++) {
		a2 += cross(s[i] - s[0], s[(i + 1) % s.size()] - s[0]);
	}
	if (sgn(a2) == 0) {
		return {};
	}
	return s;
}
