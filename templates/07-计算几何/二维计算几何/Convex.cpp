/*
点在凸多边形内（Convex.cpp）
依赖 Point.cpp、Line.cpp。

in_convex(p, a) 返回 -1 边界，0 外，1 内。
要求 p 为逆时针凸多边形，且没有重复点。
复杂度 O(log n)。

T = double 时注意精度问题。
*/
int in_convex(vector<P> &p, P a) {
	int n = p.size();
	if (n == 0) {
		return 0;
	}
	if (n == 1) {
		return dis(a, p[0]) <= eps ? -1 : 0;
	}
	if (n == 2) {
		return on_seg(a, S(p[0], p[1])) ? -1 : 0;
	}
	if (dis(a, p[0]) <= eps) {
		return -1;
	}
	P q = a - p[0];
	int c1 = toleft(p[1] - p[0], q);
	int c2 = toleft(p[n - 1] - p[0], q);
	if (c1 < 0 || c2 > 0) {
		return 0;
	}
	if (c1 > 0 && c2 < 0) {
		int l = 1, r = n - 1;
		while (l + 1 < r) {
			int m = (l + r) / 2;
			if (toleft(p[m] - p[0], q) >= 0) {
				l = m;
			} else {
				r = m;
			}
		}
		if (on_seg(a, S(p[l], p[l + 1]))) {
			return -1;
		}
		return toleft(p[l + 1] - p[l], a - p[l]) > 0 ? 1 : 0;
	}
	bool on = false;
	if (sgn(dot(q, p[1] - p[0])) > 0) {
		int l = 1, r = n - 1;
		while (l < r) {
			int m = (l + r + 1) / 2;
			if (toleft(p[m] - p[0], q) == 0 && sgn(dot(p[m] - p[0], q)) > 0) {
				l = m;
			} else {
				r = m - 1;
			}
		}
		on = on_seg(a, S(p[0], p[l]));
	}
	if (sgn(dot(q, p[n - 1] - p[0])) > 0) {
		int l = 1, r = n - 1;
		while (l < r) {
			int m = (l + r) / 2;
			if (toleft(p[m] - p[0], q) == 0 && sgn(dot(p[m] - p[0], q)) > 0) {
				r = m;
			} else {
				l = m + 1;
			}
		}
		on = on || on_seg(a, S(p[0], p[l]));
	}
	return on ? -1 : 0;
}
