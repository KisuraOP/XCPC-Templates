// 依赖 Poly_Mul.cpp、Poly_Compose.cpp。
// ---------- 多项式复合逆 O(Nlog^2N) ----------

// 要求: a[0] == 0，a[1] != 0，1 <= n <= 2^21
// 返回多项式 B(x) 的前 n 项，满足 A(B(x)) = x (mod x^n) 且 B(0) = 0。
vector<int> poly_revert(vector<int> a, int n) {
	vector<int> b{0, qpow(a[1], mod - 2)};
	a.resize(n);
	for (int k = 2; k < n; k <<= 1) {
		auto c = poly_compose(a, b, 2 * k);
		c.erase(c.begin(), c.begin() + k);
		c[k - 1] = (c[k - 1] + mod - k * c[0] % mod * c[0] % mod) % mod;
		vector<int> d(k - 1);
		for (int i = 1; i < k; i++) {
			d[i - 1] = (mod - b[i]) * i % mod;
		}
		c = c * d;
		b.insert(b.end(), c.begin(), c.begin() + k);
	}
	b.resize(n);
	return b;
}
