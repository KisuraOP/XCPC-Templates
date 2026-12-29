/*
依赖 Fenwick.cpp。

auto ans = rect_sum(a, q);
a[i] = {x, y, w}，q[i] = {x1, y1, x2, y2}，均为 0-index。
ans[i] 为闭矩形 [x1, x2] × [y1, y2] 内的点权和。

时间复杂度 O((n + q) log(n + q))。
*/
vector<int> rect_sum(auto &a, auto &q) {
	int n = a.size(), m = q.size();
	vector<int> y, ans(m);
	vector<array<int, 3>> e;
	for (int i = 0; i < n; i++) {
		y.push_back(a[i][1]);
		e.push_back({a[i][0], 0, i});
	}
	for (int i = 0; i < m; i++) {
		e.push_back({q[i][0], -1, i});
		e.push_back({q[i][2], 1, i});
	}
	sort(y.begin(), y.end());
	sort(e.begin(), e.end());
	Fenwick t(n);
	for (auto [x, op, i] : e) {
		if (!op) {
			int p = upper_bound(y.begin(), y.end(), a[i][1]) - y.begin();
			t.add(p, a[i][2]);
		} else {
			int l = lower_bound(y.begin(), y.end(), q[i][1]) - y.begin();
			int r = upper_bound(y.begin(), y.end(), q[i][3]) - y.begin();
			ans[i] += op * (t.sum(r) - t.sum(l));
		}
	}
	return ans;
}
