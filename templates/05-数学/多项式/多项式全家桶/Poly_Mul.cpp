constexpr int mod = 998244353;
constexpr int G = 3; // 原根

int qpow(int k, int n) {
	int s = 1;
	for ( ; n; n >>= 1, k = k * k % mod) {
		if (n & 1) {
			s = s * k % mod;
		}
	}
	return s;
}

// ---------- 多项式乘法 (NTT) ----------

vector<int> rt{0, 1};

void init_rt(int n) {
	for (int k = rt.size(); k < n; k <<= 1) {
		rt.resize(2 * k);
		int z = qpow(G, (mod - 1) / (2 * k));
		for (int j = k; j < 2 * k; j += 2) {
			rt[j] = rt[j >> 1];
			rt[j + 1] = rt[j] * z % mod;
		}
	}
}
void dft(vector<int> &a) {
	int n = a.size();
	init_rt(n);
	for (int k = n >> 1; k > 0; k >>= 1) {
		for (int i = 0; i < n; i += 2 * k) {
			const int* w = &rt[k];
			for (int j = 0; j < k; j++) {
				int u = a[i + j];
				int v = a[i + j + k];
				int s = u + v, t = u - v;
				a[i + j] = (s >= mod ? s - mod : s);
				a[i + j + k] = (t < 0 ? t + mod : t) * w[j] % mod;
			}
		}
	}
}
void idft(vector<int> &a) {
	int n = a.size();
	if (n < 2) {
		return;
	}
	for (int k = 1; k < n; k <<= 1) {
		for (int i = 0; i < n; i += 2 * k) {
			const int* w = &rt[k];
			for (int j = 0; j < k; j++) {
				int u = a[i + j];
				int v = a[i + j + k] * w[j] % mod;
				int s = u + v, t = u - v;
				a[i + j] = (s >= mod ? s - mod : s);
				a[i + j + k] = (t < 0 ? t + mod : t);
			}
		}
	}
	reverse(a.begin() + 1, a.end());
	int inv = mod - (mod - 1) / n;
	for (int i = 0; i < n; i++) {
		a[i] = a[i] * inv % mod;
	}
}
vector<int> operator*(vector<int> a, vector<int> b) {
	int sz = 1, n = a.size() + b.size() - 1;
	while (sz < n) {
		sz <<= 1;
	}
	a.resize(sz);
	b.resize(sz);
	dft(a);
	dft(b);
	for (int i = 0; i < sz; i++) {
		a[i] = a[i] * b[i] % mod;
	}
	idft(a);
	a.resize(n);
	return a;
}

