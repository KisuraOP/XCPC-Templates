/*
圆与简单多边形的交（Circle_Polygon.cpp）
Circle_Polygon.cpp
└─ Circle.cpp：C（in、inter）
   ├─ Point.cpp：P（-）、eps、sgn、ang、cross、dis
   └─ Line.cpp：L、S
需 T = double。

area_inter(C c, vector<P> p) 返回圆 c 与简单多边形 p 的公共面积。
多边形按顶点顺序给出，首尾不重复。
复杂度 O(n)。
*/
double area_inter(C c, vector<P> p) {
	int n = p.size();
	if (n < 3) {
		return 0;
	}
	double ans = 0;
	for (int i = 0; i < n; i++) {
		P a = p[i], b = p[(i + 1) % n];
		P u = a - c.o, v = b - c.o;
		double z = cross(u, v);
		int s = sgn(z);
		if (s == 0) {
			continue;
		}
		bool ia = c.in(a) != 0, ib = c.in(b) != 0;
		if (ia && ib) {
			ans += z / 2;
			continue;
		}
		vector<P> t = c.inter(L(a, b));
		if (ia) {
			if (t.empty()) {
				continue;
			}
			P q = t.back();
			ans += cross(u, q - c.o) / 2 + s * c.r * c.r * ang(q - c.o, v) / 2;
		} else if (ib) {
			if (t.empty()) {
				continue;
			}
			P q = t.front();
			ans += cross(q - c.o, v) / 2 + s * c.r * c.r * ang(u, q - c.o) / 2;
		} else if (t.size() == 2 && dis(c.o, S(a, b)) <= c.r + eps) {
			ans += cross(t[0] - c.o, t[1] - c.o) / 2;
			ans += s * c.r * c.r * (ang(u, t[0] - c.o) + ang(v, t[1] - c.o)) / 2;
		} else {
			ans += s * c.r * c.r * ang(u, v) / 2;
		}
	}
	return fabsl(ans);
}
