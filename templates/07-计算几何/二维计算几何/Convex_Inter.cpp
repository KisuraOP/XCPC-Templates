/*
凸多边形交（Convex_Inter.cpp）
Convex_Inter.cpp
└─ Halfplane.cpp：halfplane
   ├─ Point.cpp：P（-、!=）、T、cross、sgn
   └─ Line.cpp：L
需 T = double。

convex_inter(a, b) 返回两个逆时针凸多边形的交，顶点按逆时针排列，无面积时返回空。
复杂度 O((n + m) log(n + m))，输出顶点数 O(n + m)。
*/
vector<P> convex_inter(vector<P> a, vector<P> b) {
	int n = a.size(), m = b.size();
	if (n < 3 || m < 3) {
		return {};
	}
	T sa = 0, sb = 0;
	T lim = 1;
	vector<L> ls;
	for (int i = 0; i < n; i++) {
		P u = a[i], v = a[(i + 1) % n];
		sa += cross(u - a[0], v - a[0]);
		if (u != v) {
			ls.push_back(L(u, v));
		}
		lim = max(lim, max(abs(u.x), abs(u.y)));
	}
	for (int i = 0; i < m; i++) {
		P u = b[i], v = b[(i + 1) % m];
		sb += cross(u - b[0], v - b[0]);
		if (u != v) {
			ls.push_back(L(u, v));
		}
		lim = max(lim, max(abs(u.x), abs(u.y)));
	}
	if (sgn(sa) == 0 || sgn(sb) == 0) {
		return {};
	}
	return halfplane(ls, lim + 1);
}
