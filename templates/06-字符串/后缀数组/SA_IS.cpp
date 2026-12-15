/*
auto sa = suffix(s);
s 为 1-index 字符串，sa[1..n] 为字典序第 i 小的后缀起点，O(n)。

auto sa = suffix(a, m);
a 为 1-index 整数序列，取值在 [1, m]，O(n + m)。
若先排序离散化，另计 O(n log n)。
*/
vector<int> sais(vector<int> s, int m) {
	int n = s.size(), lst = n, k = 0, cnt = 0;
	if (n <= 1) {
		return vector<int>(n);
	}
	vector<int> b(2 * m + 1), id(n), lms{n - 1}, ord;
	s.push_back(-1);
	for (int i = n - 1; i >= 0; i--) {
		bool ss = 2 * s[i] < s[i + 1];
		s[i] = 2 * s[i] + ss;
		b[s[i] + 1]++;
		if (i + 1 < n && !ss && (s[i + 1] & 1)) {
			id[i + 1] = ++cnt;
			lms.push_back(i + 1);
		}
	}
	partial_sum(b.begin(), b.end(), b.begin());
	while (true) {
		vector<int> a(n), l = b, r = b;
		for (auto x : k ? ord : lms) {
			a[l[s[x]]++] = x;
		}
		for (auto ty : {0, 1}) {
			for (int i = 0; i < n; i++) {
				int x = a[ty ? n - 1 - i : i] - 1;
				if (x >= 0 && (s[x] & 1) == ty) {
					a[ty ? --r[s[x] + 1] : l[s[x]]++] = x;
				}
			}
		}
		if (k || cnt == 0) {
			return a;
		}
		vector<int> t(cnt + 1);
		for (auto x : a) {
			if (id[x]) {
				int i = x, j = lst;
				lst = x;
				while (s[i] == s[j] && (i == x || !id[i])) {
					i++;
					j++;
				}
				if (s[i] != s[j]) {
					k++;
				}
				t[cnt - id[x]] = k;
			}
		}
		ord = sais(move(t), k + 1);
		for (int &x : ord) {
			x = lms[cnt - x];
		}
	}
}
vector<int> suffix(vector<int> s, int m) {
	int n = s.size() - 1;
	for (int i = 1; i <= n; i++) {
		s[i - 1] = s[i] - 1;
	}
	s.pop_back();
	auto a = sais(move(s), m);
	vector<int> res(n + 1);
	for (int i = 0; i < n; i++) {
		res[i + 1] = a[i] + 1;
	}
	return res;
}
vector<int> suffix(const string &s) {
	vector<int> a(s.size());
	for (int i = 1; i < s.size(); i++) {
		a[i] = s[i] + 1;
	}
	return suffix(a, 128);
}
