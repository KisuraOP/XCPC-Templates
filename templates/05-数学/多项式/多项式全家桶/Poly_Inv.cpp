// 依赖 Poly_Mul.cpp。
// ---------- 多项式求逆 (牛顿迭代法) ----------

vector<int> poly_inv(const vector<int> &a, int n) {
	if (n == 0) {
		return {};
	}
	vector<int> b = {qpow(a[0], mod - 2)};
	int m = a.size();
	for (int k = 1; k < n; k <<= 1) {
		vector<int> c(a.begin(), a.begin() + min(m, 2 * k));
		c.resize(4 * k);
		b.resize(4 * k);
		dft(c);
		dft(b);
		for (int i = 0; i < 4 * k; i++) {
			b[i] = b[i] * (mod + 2 - b[i] * c[i] % mod) % mod;
		}
		idft(b);
		b.resize(2 * k);
	}
	b.resize(n);
	return b;
}

