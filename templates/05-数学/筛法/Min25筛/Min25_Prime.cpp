/*
依赖 Min25.cpp。

prime2(n);
返回不超过 n 的所有质数的平方和。
*/
using i128 = __int128;

int prime2(int n) {
	Min25 t(n);
	return t.prime([](int x) {
		return (i128)x * (x + 1) * (2 * x + 1) / 6 % mod;
	})[1];
}
