// 依赖 Stirling_Number_Base.cpp。
vector<int> poly_shift(const vector<int> &A, int c) {
	int d = A.size() - 1;
	if (d < 0) {
		return {};
	}
	init(d);
	vector<int> f(d + 1), g(d + 1);
	for (int i = 0, t = 1; i <= d; i++, t = t * c % mod) {
		f[d - i] = A[i] * fac[i] % mod;
		g[i] = t * invfac[i] % mod;
	}
	auto h = f * g;
	for (int j = 0; j <= d; j++) {
		f[j] = h[d - j] * invfac[j] % mod;
	}
	return f;
}

