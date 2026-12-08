/*
Fenwick fen(v);
v 为所有可能出现的数。

fen.add(x, d);
向集合中加入 d 个 x。若 d 为负则表示删除 d 个 x。

int res = fen.minSum(k);
int res = fen.maxSum(k);
返回最小/最大的 k 个数之和。
要求 0 <= k <= 当前元素总数。

时间复杂度 O(n log n) - O(log n)。
*/

struct Fenwick {
	int n;
	vector<int> a, c, s;
	Fenwick(vector<int> v) {
		sort(v.begin(), v.end());
		v.erase(unique(v.begin(), v.end()), v.end());
		a = v;
		n = a.size();
		c.assign(n + 1, 0);
		s.assign(n + 1, 0);
	}
	void add(int x, int d) {
		int p = lower_bound(a.begin(), a.end(), x) - a.begin() + 1;
		for (int i = p; i <= n; i += i & -i) {
			c[i] += d;
			s[i] += d * x;
		}
	}
	int minSum(int k) {
		if (!k) {
			return 0;
		}
		int pos = 0, got = 0, res = 0;
		for (int i = __lg(n); i >= 0; i--) {
			int nxt = pos + (1 << i);
			if (nxt <= n && got + c[nxt] <= k) {
				pos = nxt;
				got += c[nxt];
				res += s[nxt];
			}
		}
		return res + (got < k ? (k - got) * a[pos] : 0);
	}
	int maxSum(int k) {
		int tot = 0, all = 0;
		for (int i = n; i > 0; i -= i & -i) {
			tot += c[i];
			all += s[i];
		}
		return all - minSum(tot - k);
	}
};
