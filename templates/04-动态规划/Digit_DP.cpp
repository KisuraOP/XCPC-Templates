/*
int ans = calc(r, k) - calc(l - 1, k);
统计 [l, r] 中数位和为 k 且相邻数位不同的非负整数个数。
时间复杂度 O(d^2)，d 为 r 的位数。
*/
int calc(int n, int k) {
	if (n < 0 || k < 0) {
		return 0;
	}
	string s = to_string(n);
	int d = s.size(), f[20][172][11];
	memset(f, -1, sizeof f);
	auto dfs = [&](auto &&self, int pos, int sum, int pre, bool lim) -> int {
		if (sum > 9 * (d - pos)) {
			return 0;
		}
		if (pos == d) {
			return sum == 0;
		}
		int &res = f[pos][sum][pre];
		if (!lim && res != -1) {
			return res;
		}
		int up = lim ? s[pos] - '0' : 9, ans = 0;
		for (int i = 0; i <= min(up, sum); i++) {
			if (i != pre) {
				ans += self(self, pos + 1, sum - i, pre == 10 && !i ? 10 : i, lim && i == up);
			}
		}
		if (!lim) {
			res = ans;
		}
		return ans;
	};
	return dfs(dfs, 0, k, 10, true);
}
