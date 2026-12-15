/*
三角形面积极值（Triangle_Ext.cpp）
依赖 Point.cpp。

minmax_triangle(p) 返回 {最小面积两倍, 最大面积两倍}。
复杂度 O(n^2 log n)。

T = double 时注意精度问题。
*/
pair<T, T> minmax_triangle(vector<P> p) {
	int n = p.size();
	if (n <= 2) {
		return {0, 0};
	}
	vector<array<int, 2>> evt;
	T mn = -1, mx = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (i == j) {
				continue;
			}
			if (p[i] == p[j]) {
				mn = 0;
			} else {
				evt.push_back({i, j});
			}
		}
	}
	auto cmp = [&](array<int, 2> u, array<int, 2> v) {
		P du = p[u[1]] - p[u[0]], dv = p[v[1]] - p[v[0]];
		if (sgn(cross(du, dv)) == 0 && half(du) == half(dv)) {
			if (du.x != 0) {
				return abs(du.x) > abs(dv.x);
			}
			return abs(du.y) > abs(dv.y);
		}
		P ru(du.y, -du.x), rv(dv.y, -dv.x);
		if (half(ru) != half(rv)) {
			return half(ru) < half(rv);
		}
		return sgn(cross(ru, rv)) > 0;
	};
	sort(evt.begin(), evt.end(), cmp);
	vector<int> vx(n), pos(n);
	iota(vx.begin(), vx.end(), 0);
	sort(vx.begin(), vx.end(), [&](int x, int y) {
		return p[x] < p[y];
	});
	for (int i = 0; i < n; i++) {
		pos[vx[i]] = i;
	}
	auto area = [&](int k, int u, int v) {
		T t = cross(p[k] - p[u], p[k] - p[v]);
		if (sgn(t) < 0) {
			t = -t;
		}
		if (sgn(t) == 0) {
			t = 0;
		}
		return t;
	};
	for (auto [u, v] : evt) {
		int i = pos[u], j = pos[v];
		int l = min(i, j), r = max(i, j);
		if (l > 0) {
			T t = area(vx[l - 1], u, v);
			if (mn < 0 || t < mn) {
				mn = t;
			}
		}
		if (r < n - 1) {
			T t = area(vx[r + 1], u, v);
			if (mn < 0 || t < mn) {
				mn = t;
			}
		}
		mx = max(mx, max(area(vx[0], u, v), area(vx[n - 1], u, v)));
		if (i < j) {
			swap(vx[i], vx[j]);
			pos[u] = j;
			pos[v] = i;
		}
	}
	return {mn < 0 ? 0 : mn, mx};
}
