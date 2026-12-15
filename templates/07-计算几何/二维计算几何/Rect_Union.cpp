/*
矩形面积并（Rect_Union.cpp）
无依赖。

rect_union(a) 接收若干矩形，a[i] = {x1, y1, x2, y2}，返回矩形面积并。
复杂度 O(n log n)。
*/
long long rect_union(vector<array<int, 4>> a) {
	vector<array<int, 4>> e;
	vector<int> y;
	for (auto r : a) {
		int x1 = min(r[0], r[2]), x2 = max(r[0], r[2]);
		int y1 = min(r[1], r[3]), y2 = max(r[1], r[3]);
		if (x1 == x2 || y1 == y2) {
			continue;
		}
		e.push_back({x1, y1, y2, 1});
		e.push_back({x2, y1, y2, -1});
		y.push_back(y1);
		y.push_back(y2);
	}
	if (e.empty()) {
		return 0;
	}
	sort(e.begin(), e.end());
	sort(y.begin(), y.end());
	y.erase(unique(y.begin(), y.end()), y.end());
	int m = y.size() - 1;
	vector<int> c(4 * m + 4);
	vector<long long> len(4 * m + 4);
	auto add = [&](auto self, int p, int l, int r, int L, int R, int v) -> void {
		if (L <= l && r <= R) {
			c[p] += v;
		} else {
			int mid = (l + r) / 2;
			if (L <= mid) {
				self(self, p * 2, l, mid, L, R, v);
			}
			if (R > mid) {
				self(self, p * 2 + 1, mid + 1, r, L, R, v);
			}
		}
		if (c[p] > 0) {
			len[p] = y[r + 1] - y[l];
		} else {
			len[p] = l == r ? 0 : len[p * 2] + len[p * 2 + 1];
		}
	};
	long long ans = 0;
	int k = e.size();
	for (int i = 0; i < k; i++) {
		if (i > 0) {
			ans += (e[i][0] - e[i - 1][0]) * len[1];
		}
		int l = lower_bound(y.begin(), y.end(), e[i][1]) - y.begin();
		int r = lower_bound(y.begin(), y.end(), e[i][2]) - y.begin() - 1;
		add(add, 1, 0, m - 1, l, r, e[i][3]);
	}
	return ans;
}
