// 依赖 Stirling_Number_Base.cpp。
// 同一列第二类斯特林数 O(N log N)
// {S(0, k), S(1, k), ..., S(n, k)}
vector<int> stirl2_col(int n, int k) {
	vector<int> A(n + 1);
	if (!k || k > n) {
		A[0] = !k;
		return A;
	}
	init(n);
	for (int i = 1; i <= n; i++) {
		A[i] = invfac[i];
	}
	auto B = poly_pow(move(A), k, n + 1);
	for (int i = 0; i <= n; i++) {
		B[i] = B[i] * fac[i] % mod * invfac[k] % mod;
	}
	return B;
}

