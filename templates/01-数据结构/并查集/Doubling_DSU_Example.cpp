/*
依赖 Doubling_DSU.cpp。

int ans = solve(n, seg);
seg 中每个元素为回文区间 [l, r]（位置 1 ~ n），返回合法字符串数模 998244353。
*/
int solve(int n, vector<array<int, 2>> &seg) {
	DSU d(2 * n);
	for (int i = 1; i <= n; i++) {
		d.merge(i, 2 * n + 1 - i, 1);
	}
	for (auto &[l, r] : seg) {
		d.merge(l, 2 * n + 1 - r, (r - l) / 2 + 1);
	}
	vector<int> vis(2 * n + 1);
	int cnt = 0;
	for (int i = 1; i <= n; i++) {
		int x = d.find(i);
		if (!vis[x]) {
			vis[x] = 1;
			cnt++;
		}
	}
	int res = 1;
	for (int i = 0; i < cnt; i++) {
		res = res * 26 % 998244353;
	}
	return res;
}
