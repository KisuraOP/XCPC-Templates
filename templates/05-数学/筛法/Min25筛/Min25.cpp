/*
Min25 t(n);
v[1..m-1] 按降序存储 n / i 的不同取值，id(x) 返回 x 在 v 中的下标。

auto a = t.prime(s);
s(x) 为完全积性函数 g 在 [1, x] 的和，g(1) = 1。
返回 a[i] = sum_{p <= v[i]} g(p)，p 为质数。

t.sum(a, calc);
返回积性函数 f 在 [1, n] 的和，f(1) = 1。
a[i] = sum_{p <= v[i]} f(p)。
calc(p, k, q, v) 返回 f(p^k)，k >= 2，q = p^k，v = f(p^(k-1))。
*/
constexpr int mod = 998244353;
struct Min25 {
	int n, m;
	vector<int> v{0}, pri;
	Min25(int n) : n(n) {
		for (int l = 1, r; l <= n; l = r + 1) {
			v.push_back(n / l);
			r = n / (n / l);
		}
		m = v.size();
		vector<bool> vis(m / 2 + 1);
		for (int i = 2; i <= m / 2; i++) {
			if (!vis[i]) {
				pri.push_back(i);
				for (int j = i * i; j <= m / 2; j += i) {
					vis[j] = true;
				}
			}
		}
	}
	int id(int x) {
		return x <= m / 2 ? m - x : n / x;
	}
	vector<int> prime(auto s) {
		vector<int> a(m);
		for (int i = 1; i < m; i++) {
			a[i] = (s(v[i]) - 1 + mod) % mod;
		}
		for (auto p : pri) {
			int y = a[id(p - 1)], x = a[id(p)] - y;
			for (int i = 1; p * p <= v[i]; i++) {
				a[i] = (a[i] - x * (a[id(v[i] / p)] - y) % mod + mod) % mod;
			}
		}
		return a;
	}
	int sum(vector<int> a, auto calc) {
		for (int j = pri.size(); j > 0; j--) {
			int p = pri[j - 1], s = a[id(p)];
			int fp = (s - a[id(p - 1)] + mod) % mod;
			for (int i = 1; p * p <= v[i]; i++) {
				int x = v[i];
				for (int q = p, k = 1, val = fp; q <= x / p; q *= p, k++) {
					int nxt = (calc(p, k + 1, q * p, val) % mod + mod) % mod;
					a[i] = (a[i] + val * (a[id(x / q)] - s) % mod + nxt + mod) % mod;
					val = nxt;
				}
			}
		}
		return (a[1] + 1) % mod;
	}
};
