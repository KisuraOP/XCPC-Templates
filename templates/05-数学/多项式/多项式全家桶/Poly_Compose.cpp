// 依赖 Poly_Mul.cpp 中的 dft 和 idft。
// ---------- 多项式复合 O(Nlog^2N) ----------

// 要求: b[0] == 0，1 <= n <= 2^21
// 返回 A(B(x)) 的前 n 项。
vector<int> poly_compose(vector<int> a, vector<int> b, int n) {
	int m = 1;
	while (m < n) {
		m <<= 1;
	}
	a.resize(m);
	b.resize(m);
	auto dfs = [&](auto &self, vector<int> q, int k) -> vector<int> {
		vector<int> p(2 * m);
		if (k == 1) {
			for (int i = 0; i < m; i++) {
				p[2 * i] = (i & 1) ? (mod - a[i]) % mod : a[i];
			}
			return p;
		}
		q.resize(4 * m);
		q[2 * m] = 1;
		dft(q);
		for (int i = 0; i < 2 * m; i++) {
			swap(q[2 * i], q[2 * i + 1]);
			p[i] = q[2 * i] * q[2 * i + 1] % mod;
		}
		idft(p);
		p[0] = 0;
		for (int i = k / 2; i < 2 * m; i += k) {
			fill_n(p.begin() + i, k / 2, 0);
		}
		p = self(self, move(p), k >> 1);
		dft(p);
		for (int i = 0; i < 4 * m; i++) {
			q[i] = q[i] * p[i >> 1] % mod;
		}
		idft(q);
		for (int i = 0; i < 2 * m; i++) {
			p[i] = (i & k) ? 0 : q[2 * m + i];
		}
		return p;
	};
	auto c = dfs(dfs, move(b), m);
	c.resize(n);
	return c;
}
