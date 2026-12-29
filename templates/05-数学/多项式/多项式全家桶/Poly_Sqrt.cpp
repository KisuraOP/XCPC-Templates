// 依赖 Poly_Mul.cpp、Poly_Inv.cpp。
// ---------- 多项式开方 O(NlogN) ----------

// 要求: 0 < r < mod，r * r % mod == a[0]，1 <= n <= 2^23
// 返回多项式 B(x) 的前 n 项，满足 B(x)^2 = A(x) (mod x^n) 且 B(0) = r。
vector<int> poly_sqrt(vector<int> a, int n, int r = 1) {
	a.resize(n);
	vector<int> b{r};
	for (int k = 1; k < n; k <<= 1) {
		auto c = b * b;
		c.push_back(0);
		int m = min(k, n - k);
		for (int i = 0; i < m; i++) {
			c[i] = (a[k + i] - c[k + i] + mod) % mod;
		}
		c.resize(m);
		c = move(c) * poly_inv(b, m);
		for (int i = 0; i < m; i++) {
			b.push_back(c[i] * ((mod + 1) / 2) % mod);
		}
	}
	return b;
}
