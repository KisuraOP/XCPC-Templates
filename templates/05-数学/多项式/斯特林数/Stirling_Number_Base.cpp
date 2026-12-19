// 依赖多项式全家桶的 Poly_Mul.cpp。
// 两类同列还需 Poly_Base.cpp、Poly_Inv.cpp、Poly_Log.cpp、Poly_Exp.cpp、Poly_Pow.cpp。
vector<int> fac{1}, invfac{1}, inv{0};
void init(int n) {
	int sz = fac.size();
	if (sz > n) {
		return ;
	}
	fac.resize(n + 1);
	invfac.resize(n + 1);
	inv.resize(n + 1);
	for (int i = sz; i <= n; i++) {
		fac[i] = fac[i - 1] * i % mod;
	}
	invfac[n] = qpow(fac[n], mod - 2);
	for (int i = n - 1; i >= sz; i--) {
		invfac[i] = invfac[i + 1] * (i + 1) % mod;
	}
	for (int i = sz; i <= n; i++) {
		inv[i] = invfac[i] * fac[i - 1] % mod;
	}
}

