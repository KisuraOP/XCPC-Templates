/*
点在多边形内（Point_In_Polygon.cpp）
Point_In_Polygon.cpp
├─ Point.cpp：P、sgn
└─ Line.cpp：L、S、on_seg、side

简单多边形 p 用 vector<P> 表示，首尾不重复，方向不限。

winding(a, p) 返回 {点是否在边界上, 回转数}
in_poly(a, p) 返回点是否在多边形内，含边界
in_poly_strict(a, p) 返回点是否严格在多边形内部，不含边界

T = double 时注意精度问题。
*/
pair<bool, int> winding(P a, vector<P> p) {
	int n = p.size();
	int w = 0;
	for (int i = 0; i < n; i++) {
		P u = p[i], v = p[(i + 1) % n];
		if (on_seg(a, S(u, v))) {
			return {true, 0};
		}
		if (sgn(u.y - a.y) <= 0) {
			if (sgn(v.y - a.y) > 0 && side(L(u, v), a) > 0) {
				w++;
			}
		} else {
			if (sgn(v.y - a.y) <= 0 && side(L(u, v), a) < 0) {
				w--;
			}
		}
	}
	return {false, w};
}

bool in_poly(P a, vector<P> p) {
	auto [on, w] = winding(a, p);
	return on || w != 0;
}

bool in_poly_strict(P a, vector<P> p) {
	auto [on, w] = winding(a, p);
	return !on && w != 0;
}
