/*
线段在多边形内（Seg_In_Poly.cpp）
Seg_In_Poly.cpp
└─ Point_In_Polygon.cpp：in_poly
   ├─ Point.cpp：P（-）、T、eps、sgn、cross、len、dis
   └─ Line.cpp：S、dis、on_seg、on_seg_strict、seg_inter

seg_in_poly(s, p) 返回整条线段 s 是否都在简单多边形 p 内，含边界。

T = double 时注意精度问题。
*/
bool seg_in_poly(S s, vector<P> &p) {
	int n = p.size();
	if (n == 0) {
		return false;
	}
	if (len(s.b - s.a) <= eps) {
		return in_poly(s.a, p);
	}
	T a2 = 0;
	for (int i = 0; i < n; i++) {
		a2 += cross(p[i] - p[0], p[(i + 1) % n] - p[0]);
	}
	int o = sgn(a2);
	if (o == 0) {
		return in_poly(s.a, p) && in_poly(s.b, p);
	}
	if (!in_poly(s.a, p) || !in_poly(s.b, p)) {
		return false;
	}
	auto cr = [&](P a, P b) {
		return o * sgn(cross(a, b));
	};
	auto cone = [&](P u, P w, P v, P d) {
		int t = cr(u - w, v - u);
		int c1 = cr(u - w, d), c2 = cr(v - u, d);
		if (t > 0) {
			return c1 >= 0 && c2 >= 0;
		}
		if (t < 0) {
			return c1 >= 0 || c2 >= 0;
		}
		return c1 >= 0;
	};
	for (int i = 0; i < n; i++) {
		P u = p[i], v = p[(i + 1) % n], w = p[(i + n - 1) % n];
		if (len(v - u) <= eps) {
			continue;
		}
		if (seg_inter(s, S(u, v)) == 1) {
			return false;
		}
		if (on_seg(u, s)) {
			if (dis(u, s.a) > eps && !cone(u, w, v, s.a - u)) {
				return false;
			}
			if (dis(u, s.b) > eps && !cone(u, w, v, s.b - u)) {
				return false;
			}
		}
		int c = cr(v - u, s.b - s.a);
		if (on_seg_strict(s.a, S(u, v)) && c < 0) {
			return false;
		}
		if (on_seg_strict(s.b, S(u, v)) && c > 0) {
			return false;
		}
	}
	return true;
}
