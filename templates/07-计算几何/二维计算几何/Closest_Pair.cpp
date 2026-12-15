/*
最近点对（Closest_Pair.cpp）
依赖 Point.cpp。

closest_pair(p) 返回最近点对距离平方。
复杂度 O(n log n)。

T = double 时注意精度问题。
*/
T closest_pair(vector<P> p) {
	int n = p.size();
	if (n < 2) {
		return numeric_limits<T>::max();
	}
	sort(p.begin(), p.end());
	vector<P> q(n);
	auto solve = [&](auto self, int l, int r) -> T {
		if (r - l <= 3) {
			T d = numeric_limits<T>::max();
			for (int i = l; i < r; i++) {
				for (int j = i + 1; j < r; j++) {
					T e = dis2(p[i], p[j]);
					if (sgn(e - d) < 0) {
						d = e;
					}
				}
			}
			sort(p.begin() + l, p.begin() + r, [](P a, P b) {
				return a.y != b.y ? a.y < b.y : a.x < b.x;
			});
			return sgn(d) == 0 ? 0 : d;
		}
		int m = (l + r) / 2;
		T mx = p[m].x;
		T d = self(self, l, m);
		T dr = self(self, m, r);
		if (sgn(dr - d) < 0) {
			d = dr;
		}
		if (sgn(d) == 0) {
			return 0;
		}
		int i = l, j = m, k = l;
		while (i < m && j < r) {
			if (p[i].y != p[j].y ? p[i].y < p[j].y : p[i].x < p[j].x) {
				q[k++] = p[i++];
			} else {
				q[k++] = p[j++];
			}
		}
		while (i < m) {
			q[k++] = p[i++];
		}
		while (j < r) {
			q[k++] = p[j++];
		}
		for (i = l; i < r; i++) {
			p[i] = q[i];
		}
		int s = 0;
		for (i = l; i < r; i++) {
			T dx = p[i].x - mx;
			if (sgn(dx * dx - d) < 0) {
				q[s++] = p[i];
			}
		}
		for (i = 0; i < s; i++) {
			for (j = i + 1; j < s; j++) {
				T dy = q[j].y - q[i].y;
				if (sgn(dy * dy - d) >= 0) {
					break;
				}
				T e = dis2(q[i], q[j]);
				if (sgn(e - d) < 0) {
					d = e;
				}
			}
		}
		return d;
	};
	return solve(solve, 0, n);
}
