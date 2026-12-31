/*
n, k1, k2 >= 0，m > 0，a, b 可为负，约定 0^0 = 1。
令 K = k1 + k2，mod 为质数，K + 1 < mod < 2^31。
时间复杂度 O(K^3 log m)。
*/
constexpr int mod = 998244353;
using i128 = __int128;

int floor_sum(int n, int m, int a, int b, int k1, int k2) {
	int k = k1 + k2;
	using Mat = vector<vector<int>>;
	vector<int> inv(k + 2, 1);
	for (int i = 2; i <= k + 1; i++) {
		inv[i] = mod - mod / i * inv[mod % i] % mod;
	}
	Mat c(k + 2, vector<int>(k + 2));
	for (int i = 0; i <= k + 1; i++) {
		c[i][0] = 1;
		for (int j = 1; j <= i; j++) {
			c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % mod;
		}
	}
	auto dfs = [&](auto self, int n, i128 m, i128 a, i128 b) -> Mat {
		i128 x = (a % m + m) % m, y = (b % m + m) % m;
		int u = (a - x) / m % mod, v = (b - y) / m % mod;
		int h = (x * n + y) / m;
		Mat f(k + 1, vector<int>(k + 1));
		auto g = h ? self(self, h, x, m, m - y + x - 1) : f;
		i128 p = 1;
		for (int i = 0; i <= k; i++) {
			i128 q = p;
			for (int j = 0; i + j <= k; j++) {
				i128 s = q * n;
				for (int t = 0; t < j; t++) {
					s -= c[j][t] * g[t][i + 1];
				}
				for (int t = 0; t < i; t++) {
					s -= c[i + 1][t] * f[t][j];
				}
				f[i][j] = s * inv[i + 1] % mod;
				q = q * h % mod;
			}
			p = p * n % mod;
		}
		for (int t = 1; t <= k; t++) {
			for (int j = k; j >= t; j--) {
				for (int i = 0; i + j <= k; i++) {
					f[i][j] = (f[i][j] + u * f[i + 1][j - 1] + v * f[i][j - 1]) % mod;
				}
			}
		}
		return f;
	};
	return (dfs(dfs, n, m, a, b)[k1][k2] + mod) % mod;
}
