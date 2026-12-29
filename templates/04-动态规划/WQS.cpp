/*
int ans = wqs(a, k);
从 a 中恰好选 k 段互不相交的非空子数组，返回最大总和。允许两段相邻，1 <= k <= a.size()。

时间复杂度 O(n log(S + 2))，S 为各项绝对值之和。
*/
int wqs(vector<int> &a, int k) {
	int l = 0, r = 0, ans = 0;
	for (auto x : a) {
		l = min(l, x);
		r += max(0LL, x);
	}
	while (l <= r) {
		int mid = l + (r - l) / 2;
		array<int, 2> f{}, g{-inf, 0};
		for (auto x : a) {
			g = max(g, {f[0] - mid, f[1] + 1});
			g[0] += x;
			f = max(f, g);
		}
		if (f[1] >= k) {
			ans = f[0] + mid * k;
			l = mid + 1;
		} else {
			r = mid - 1;
		}
	}
	return ans;
}
