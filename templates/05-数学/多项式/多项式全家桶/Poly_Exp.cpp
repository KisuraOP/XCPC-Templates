// 依赖 Poly_Mul.cpp、Poly_Log.cpp。
// ---------- 多项式指数函数 O(NlogN) ----------

// 要求: a[0] == 0
vector<int> poly_exp(vector<int> a, int n) {
	assert(a.empty() || a[0] == 0);
	vector<int> b{1};
	int m = a.size();
	for (int k = 1; k < n; k <<= 1) {
		auto c = poly_log(b, 2 * k);
		for (int i = 1; i < 2 * k; i++) {
			c[i] = ((i < m ? a[i] : 0) - c[i] + mod) % mod;
		}
		c[0] = 1;
		b = b * c;
		b.resize(2 * k);
	}
	b.resize(n);
	return b;
}

