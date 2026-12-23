/*
auto f = subset_linear(w);
w 为 1-index，物品重量均为正整数，每件至多选一次。
S 为总重量，查询范围为 0 <= s <= S。
f[s] 为凑出重量 s 所需的最短前缀长度，f[0] = 0，无法凑出时为 inf。

若 f[s] != inf，可按下列方式恢复一组物品编号。
vector<int> ans;
while (s) {
	int i = f[s];
	ans.push_back(i);
	s -= w[i];
}
时间复杂度 O(S)。
*/
vector<int> subset_linear(const vector<int> &w) {
	int n = w.size() - 1, s = 0, d = 1;
	vector<int> f(accumulate(w.begin() + 1, w.end(), 0LL) + 1, inf);
	vector<int> pre{0}, cur;
	f[0] = 0;
	for (int i = 1; i <= n; i++) {
		int v = w[i];
		s += v;
		cur.clear();
		for (auto p : pre) {
			for (auto x : {p + d, s - p}) {
				while (x >= v && x <= s && f[x] == inf && f[x - v] < i) {
					f[x] = i;
					cur.push_back(x);
					x += d;
				}
			}
		}
		pre.swap(cur);
		d = v;
	}
	return f;
}
