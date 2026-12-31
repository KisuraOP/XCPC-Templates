/*
依赖 Sieve.cpp。

init(n);
phi、mu、d、sigma 分别为欧拉函数、莫比乌斯函数、约数个数、约数和。
*/
vector<int> phi, mu, d, sigma;
void init(int n) {
	phi = sieve(n, [](int p, int k, int, int v) {
		return k == 1 ? p - 1 : v * p;
	});
	mu = sieve(n, [](int, int k, int, int) {
		return k == 1 ? -1 : 0;
	});
	d = sieve(n, [](int, int k, int, int) {
		return k + 1;
	});
	sigma = sieve(n, [](int, int, int q, int v) {
		return v + q;
	});
}
