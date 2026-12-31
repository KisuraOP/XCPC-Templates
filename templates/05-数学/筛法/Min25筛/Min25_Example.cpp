/*
依赖 Min25.cpp。

phi2(n);
返回 sum_{i=1}^n phi(i)^2。
*/
using i128 = __int128;

int phi2(int n) {
	Min25 t(n);
	auto a = t.prime([](int x) {
		return x % mod;
	});
	auto b = t.prime([](int x) {
		return (i128)x * (x + 1) / 2 % mod;
	});
	auto c = t.prime([](int x) {
		return (i128)x * (x + 1) * (2 * x + 1) / 6 % mod;
	});
	for (int i = 1; i < t.m; i++) {
		c[i] = (c[i] - 2 * b[i] + a[i] + 2 * mod) % mod;
	}
	return t.sum(move(c), [](int p, int, int, int v) {
		return v * p % mod * p % mod;
	});
}
