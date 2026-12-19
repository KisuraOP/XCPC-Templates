/*
凸多边形交（Convex_Inter.cpp）
Convex_Inter.cpp
└─ Halfplane.cpp：halfplane
   ├─ Point.cpp：P（-、==、<）、T、half
   └─ Line.cpp：L
需 T = double，注意精度问题。

convex_inter(a, b) 返回两个逆时针凸多边形的交，顶点按逆时针排列，无面积时返回空。
时间复杂度 O((n + m) log(n + m))。
*/
vector<P> convex_inter(vector<P> a, vector<P> b) {
	T lim = 1;
	vector<L> ls;
	auto add = [&](vector<P> &p) {
		int n = p.size();
		using R = __float128;
		R s = 0;
		for (int i = 0; i < n; i++) {
			P u = p[i], v = p[(i + 1) % n];
			P o = p[0];
			s += (R(u.x) - o.x) * (R(v.y) - o.y) - (R(u.y) - o.y) * (R(v.x) - o.x);
			ls.emplace_back(u, v);
			lim = max({lim, abs(u.x), abs(u.y)});
		}
		return s > 0;
	};
	if (!add(a) || !add(b)) {
		return {};
	}
	return halfplane(ls, lim + 1);
}
