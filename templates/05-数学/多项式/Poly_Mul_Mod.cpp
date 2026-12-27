/*
mul(a, b, mod) 返回多项式 a 和 b 的乘积，系数对 mod 取模。
系数按次数从低到高排列，可以为负。mod 为任意正的 64 位有符号整数。

mod <= 2^33 时用三个 NTT 模数，否则用五个。
要求结果长度 n <= 2^23。时间复杂度 O(n log n)。
*/
using i128 = __int128;

int qpow(int a, int n, int p) {
	int s = 1;
	for ( ; n; n >>= 1, a = a * a % p) {
		if (n & 1) {
			s = s * a % p;
		}
	}
	return s;
}

template<int p>
vector<int32_t> ntt(vector<int> &a, vector<int> &b, int n, int mod) {
	vector<int32_t> w(n, 1);
	for (int k = 2; k < n; k <<= 1) {
		int z = qpow(3, (p - 1) / (2 * k), p);
		for (int j = k; j < 2 * k; j += 2) {
			w[j] = w[j >> 1];
			w[j + 1] = w[j] * z % p;
		}
	}
	auto dft = [&](vector<int> &src) {
		vector<int32_t> f(n);
		int m = src.size();
		for (int i = 0; i < m; i++) {
			int x = src[i] % mod;
			f[i] = (x < 0 ? x + mod : x) % p;
		}
		for (int k = n >> 1; k; k >>= 1) {
			for (int i = 0; i < n; i += 2 * k) {
				for (int j = 0; j < k; j++) {
					int u = f[i + j], v = f[i + j + k];
					f[i + j] = u + v >= p ? u + v - p : u + v;
					f[i + j + k] = (u < v ? u - v + p : u - v) * w[k + j] % p;
				}
			}
		}
		return f;
	};
	auto f = dft(a), g = dft(b);
	int inv = p - (p - 1) / n;
	for (int i = 0; i < n; i++) {
		f[i] = 1LL * f[i] * g[i] % p * inv % p;
	}
	for (int k = 1; k < n; k <<= 1) {
		for (int i = 0; i < n; i += 2 * k) {
			for (int j = 0; j < k; j++) {
				int u = f[i + j], v = 1LL * f[i + j + k] * w[k + j] % p;
				f[i + j] = u + v >= p ? u + v - p : u + v;
				f[i + j + k] = u < v ? u - v + p : u - v;
			}
		}
	}
	reverse(f.begin() + 1, f.end());
	return f;
}

vector<int> mul(vector<int> &a, vector<int> &b, int mod) {
	if (a.empty() || b.empty()) {
		return {};
	}
	int n = a.size() + b.size() - 1;
	int sz = bit_ceil(1ULL * n);
	constexpr int p[] = {469762049, 998244353, 1224736769, 1300234241, 2130706433};
	array calc = {ntt<p[0]>, ntt<p[1]>, ntt<p[2]>, ntt<p[3]>, ntt<p[4]>};
	int m = mod <= (1LL << 33) ? 3 : 5;
	vector<int32_t> c[5];
	for (int i = 0; i < m; i++) {
		c[i] = calc[i](a, b, sz, mod);
		for (int j = 0; j < i; j++) {
			int inv = qpow(p[j], p[i] - 2, p[i]);
			for (int k = 0; k < n; k++) {
				c[i][k] = (c[i][k] - c[j][k] + p[i]) * inv % p[i];
			}
		}
	}
	vector<int> res(n);
	for (int i = 0; i < n; i++) {
		i128 x = 0;
		for (int j = m - 1; j > 0; j--) {
			x = x * p[j] + c[j][i];
		}
		res[i] = (x % mod * p[0] + c[0][i]) % mod;
	}
	return res;
}
