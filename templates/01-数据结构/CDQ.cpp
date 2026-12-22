/*
依赖普通树状数组 Fenwick.cpp，只需构造函数、add 和 sum。

auto res = solve(a);
a 是 1-index 的三元组数组。
res[i] 为满足 j != i 且 a[j] 的三个坐标分别不大于 a[i] 对应坐标的 j 的数量。

时间复杂度 O(n log^2 n)。
*/
vector<int> solve(vector<array<int, 3>> &a) {
	int n = a.size() - 1;
	vector<pair<array<int, 3>, int>> p(n + 1);
	vector<int> d, res(n + 1);
	for (int i = 1; i <= n; i++) {
		p[i] = {a[i], i};
		d.push_back(a[i][2]);
	}
	sort(p.begin() + 1, p.end());
	sort(d.begin(), d.end());
	vector<array<int, 3>> v(n + 1);
	for (int i = n; i >= 1; i--) {
		auto [x, id] = p[i];
		if (i < n && x == p[i + 1].first) {
			res[id] = res[p[i + 1].second] + 1;
		}
		int c = lower_bound(d.begin(), d.end(), x[2]) - d.begin() + 1;
		v[i] = {x[1], c, id};
	}
	Fenwick fen(n);
	auto cdq = [&](auto self, int l, int r) -> void {
		if (l >= r) {
			return;
		}
		int m = (l + r) / 2;
		self(self, l, m);
		self(self, m + 1, r);
		int i = l;
		for (int j = m + 1; j <= r; j++) {
			while (i <= m && v[i][0] <= v[j][0]) {
				fen.add(v[i++][1], 1);
			}
			res[v[j][2]] += fen.sum(v[j][1]);
		}
		while (i > l) {
			fen.add(v[--i][1], -1);
		}
		inplace_merge(v.begin() + l, v.begin() + m + 1, v.begin() + r + 1);
	};
	cdq(cdq, 1, n);
	return res;
}