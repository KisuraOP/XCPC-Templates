/*
最近点对（Closest_Pair.cpp）
Closest_Pair.cpp
└─ Point.cpp：P（<）、T、dis2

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
	auto by_y = [](P a, P b) {
		return tie(a.y, a.x) < tie(b.y, b.x);
	};
	auto solve = [&](auto self, int l, int r) -> T {
		if (r - l == 1) {
			return numeric_limits<T>::max();
		}
		int m = (l + r) / 2;
		T mx = p[m].x;
		T d = min(self(self, l, m), self(self, m, r));
		if (d == 0) {
			return 0;
		}
		merge(p.begin() + l, p.begin() + m, p.begin() + m, p.begin() + r, q.begin() + l, by_y);
		copy(q.begin() + l, q.begin() + r, p.begin() + l);
		int s = 0;
		for (int i = l; i < r; i++) {
			T dx = p[i].x - mx;
			if (dx * dx < d) {
				q[s++] = p[i];
			}
		}
		for (int i = 0; i < s; i++) {
			for (int j = i + 1; j < s; j++) {
				T dy = q[j].y - q[i].y;
				if (dy * dy >= d) {
					break;
				}
				d = min(d, dis2(q[i], q[j]));
			}
		}
		return d;
	};
	return solve(solve, 0, n);
}
