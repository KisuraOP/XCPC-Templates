/*
依赖 Fenwick.cpp。长度为 n 的数组初始全为 0。

auto ans = solve(n, a, q);
全部 1-index，闭区间。m 为操作数，Q 为询问数。
a[i] = {p, v} 表示第 i 次操作给位置 p 加上非负数 v。
q[i] = {x, y, k}，k > 0。
ans[i] 为区间 [x, y] 的和首次达到或超过 k 时的操作编号，若无解则为 m + 1。

时间复杂度 O(n + (m + Q) log m log n)。
*/
vector<int> solve(int n, auto &a, auto &q) {
	Fenwick t(n);
	int m = a.size() - 1, Q = q.size() - 1;
	vector<int> id(Q + 1), ans(Q + 1);
	iota(id.begin() + 1, id.end(), 1);
	auto dfs = [&](auto self, int l, int r, int ql, int qr) -> void {
		if (l == r || ql > qr) {
			for (int i = ql; i <= qr; i++) {
				ans[id[i]] = l;
			}
			return;
		}
		int mid = (l + r) / 2;
		for (int i = l; i <= mid; i++) {
			t.add(a[i][0], a[i][1]);
		}
		int pos = ql;
		for (int i = ql; i <= qr; i++) {
			auto [x, y, k] = q[id[i]];
			if (t.query(x, y) >= k) {
				swap(id[i], id[pos]);
				pos++;
			}
		}
		self(self, mid + 1, r, pos, qr);
		for (int i = l; i <= mid; i++) {
			t.add(a[i][0], -a[i][1]);
		}
		self(self, l, mid, ql, pos - 1);
	};
	dfs(dfs, 1, m + 1, 1, Q);
	return ans;
}
