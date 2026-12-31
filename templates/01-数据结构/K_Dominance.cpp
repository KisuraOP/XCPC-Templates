/*
auto ans = dominance(a);
a[1] 到 a[n] 各存一个点，用 vector 或 array 表示。
点 i 的 k 个整数坐标依次为 a[i][0] 到 a[i][k - 1]。
ans[i] 统计除自身外，各维坐标均不大于点 i 对应坐标的点数。

时间复杂度 O(kn log n + kn^2 / 64)。
*/
vector<int> dominance(auto &a) {
	constexpr int B = 1536;
	int n = a.size() - 1, k = a.back().size();
	vector<int> id(n + 1), ans(n + 1);
	iota(id.begin(), id.end(), 0);
	auto cmp = [&](int x, int y) {
		return a[x] < a[y];
	};
	sort(id.begin() + 1, id.end(), cmp);
	vector p(k, vector<array<int, 2>>(n));
	vector pos(k, vector<int>(n + 1));
	vector pre(k, vector<bitset<B>>(min(n, B) + 1));
	for (int d = 1; d < k; d++) {
		for (int i = 1; i <= n; i++) {
			p[d][i - 1] = {a[id[i]][d], i};
		}
		sort(p[d].begin(), p[d].end());
	}
	for (int l = 1; l <= n; l += B) {
		for (int d = 1; d < k; d++) {
			int r = 0;
			for (auto [_, i] : p[d]) {
				if (l <= i && i < l + B) {
					pre[d][r + 1] = pre[d][r];
					pre[d][++r][i - l] = 1;
				}
				pos[d][i] = r;
			}
		}
		bitset<B> s;
		for (int i = l; i <= n; i++) {
			auto t = s;
			for (int d = 1; d < k; d++) {
				t &= pre[d][pos[d][i]];
			}
			ans[id[i]] += t.count();
			if (i < l + B) {
				s[i - l] = 1;
			}
		}
	}
	for (int i = n; i > 1; i--) {
		if (a[id[i - 1]] == a[id[i]]) {
			ans[id[i - 1]] = ans[id[i]];
		}
	}
	return ans;
}
