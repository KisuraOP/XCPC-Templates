/*
最小圆覆盖（Min_Circle.cpp）
依赖 Circle.cpp（其依赖 Point.cpp、Line.cpp）。
需 T = double。

min_circle(vector<P> p) 返回覆盖点集 p 的最小圆。
复杂度期望 O(n)。
*/
C min_circle(vector<P> p) {
	int n = p.size();
	if (n == 0) {
		return C();
	}
	static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
	shuffle(p.begin(), p.end(), rng);
	auto diam = [](P a, P b) {
		return C((a + b) / 2, dis(a, b) / 2);
	};
	auto tri = [&](P a, P b, P c) {
		P u = b - a, v = c - a;
		double z = 2 * cross(u, v);
		if (z == 0) {
			C best = diam(a, b);
			C q = diam(a, c);
			if (q.r > best.r) {
				best = q;
			}
			q = diam(b, c);
			if (q.r > best.r) {
				best = q;
			}
			return best;
		}
		P o = a + P(v.y * len2(u) - u.y * len2(v), u.x * len2(v) - v.x * len2(u)) / z;
		return C(o, dis(o, a));
	};
	C c(p[0], 0);
	for (int i = 1; i < n; i++) {
		if (c.in(p[i]) != 0) {
			continue;
		}
		c = C(p[i], 0);
		for (int j = 0; j < i; j++) {
			if (c.in(p[j]) != 0) {
				continue;
			}
			c = diam(p[i], p[j]);
			for (int k = 0; k < j; k++) {
				if (c.in(p[k]) == 0) {
					c = tri(p[i], p[j], p[k]);
				}
			}
		}
	}
	return c;
}
