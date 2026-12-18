// 依赖 Stirling_Number_Base.cpp、Stirling_Number_Shift.cpp。
// 同一行无符号第一类斯特林数 O(N log N)
// {s(n, 0), s(n, 1), ..., s(n, n)}
vector<int> stirl1_row(int n) {
	if (n == 0) {
		return {1};
	}
	auto res = stirl1_row(n / 2);
	res = res * poly_shift(res, n / 2);
	if (n & 1) {
		res.push_back(0);
		for (int j = n; j > 0; j--) {
			res[j] = (res[j - 1] + res[j] * (n - 1)) % mod;
		}
		res[0] = 0;
	}
	return res;
}
