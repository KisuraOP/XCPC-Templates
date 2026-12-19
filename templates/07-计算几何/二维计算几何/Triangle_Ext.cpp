/*
三角形面积极值（Triangle_Ext.cpp）
Triangle_Ext.cpp
└─ Point.cpp：P（==、<）、T

minmax_triangle(p) 返回 {最小面积两倍, 最大面积两倍}。
T = double 时注意精度问题。
时间复杂度 O(n^2 log n)。
*/
pair<T, T> minmax_triangle(vector<P> p) {
	int n = p.size();
	sort(p.begin(), p.end());
	p.erase(unique(p.begin(), p.end()), p.end());
	int m = p.size();
	if (m < 3) {
		return {0, 0};
	}
	using R = __float128;
	vector<tuple<R, int, int>> evt;
	for (int i = 0; i < m; i++) {
		for (int j = i + 1; j < m; j++) {
			R x = R(p[j].x) - p[i].x, y = R(p[j].y) - p[i].y;
			R k = x ? y / x : numeric_limits<double>::infinity();
			evt.emplace_back(k, i, j);
		}
	}
	sort(evt.begin(), evt.end());
	vector<int> a(m), pos(m);
	iota(a.begin(), a.end(), 0);
	pos = a;
	T mn = m < n ? 0 : numeric_limits<T>::max(), mx = 0;
	for (auto [k, i, j] : evt) {
		int l = pos[i], r = pos[j];
		auto area = [&](int t) {
			P u = p[i], v = p[j], w = p[a[t]];
			R z = (R(v.x) - u.x) * (R(w.y) - u.y) - (R(v.y) - u.y) * (R(w.x) - u.x);
			return T(z < 0 ? -z : z);
		};
		for (auto t : {l - 1, r + 1}) {
			if (0 <= t && t < m) {
				mn = min(mn, area(t));
			}
		}
		mx = max({mx, area(0), area(m - 1)});
		swap(a[l], a[r]);
		swap(pos[i], pos[j]);
	}
	return {mn, mx};
}
