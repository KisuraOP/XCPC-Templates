// 依赖 Stirling_Number_Base.cpp。
// 同一列无符号第一类斯特林数 O(N log N)
// {s(0, k), s(1, k), ..., s(n, k)}
vector<int> stirl1_col(int n, int k) {
	vector<int> A(n + 1);
	if (!k || k > n) {
		A[0] = !k;
		return A;
	}
	init(n);
	for (int i = 1; i <= n; i++) {
		A[i] = inv[i];
	}
	auto B = poly_pow(move(A), k, n + 1);
	for (int i = 0; i <= n; i++) {
		B[i] = B[i] * fac[i] % mod * invfac[k] % mod;
	}
	return B;
}
