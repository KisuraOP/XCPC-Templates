// 依赖 Poly_Mul.cpp、Poly_Base.cpp、Poly_Log.cpp、Poly_Exp.cpp。
// ---------- 多项式快速幂 O(NlogN) ----------

// 计算 A(x)^k mod x^n
vector<int> poly_pow(vector<int> a, int k, int n) {
	if (!k) {
		vector<int> res{1};
		res.resize(n);
		return res;
	}
	int m = a.size(), d = 0;
	while (d < m && !a[d]) {
		d++;
	}
	if (d == m || d * k >= n) {
		return vector<int>(n);
	}
	a.erase(a.begin(), a.begin() + d);
	int c = a[0], inv = qpow(c, mod - 2);
	for (auto &x : a) {
		x = x * inv % mod;
	}
	a = poly_log(a, n);
	for (auto &x : a) {
		x = x * k % mod;
	}
	a = poly_exp(a, n - d * k);
	int ck = qpow(c, k);
	for (auto &x : a) {
		x = x * ck % mod;
	}
	a.insert(a.begin(), d * k, 0);
	return a;
}
