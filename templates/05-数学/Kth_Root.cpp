/*
依赖 Cipolla.cpp 的 qpow、rng 和 Exgcd.cpp 的 inv。
p 为质数，p < 2^31，k > 0。

auto ans = kth_root(a, k, p);
返回 x^k \equiv a \pmod{p} 在 [0, p) 内的所有解，无解返回空数组。

d = gcd(k, p - 1)，期望时间复杂度 O(log^2 p + d log p)。
*/
vector<int> kth_root(int a, int k, int p) {
	a = (a % p + p) % p;
	if (!a) {
		return {0};
	}
	int n = p - 1, d = gcd(k, n);
	if (qpow(a, n / d, p) != 1) {
		return {};
	}
	int x = qpow(a, inv(k / d, n / d), p), w = 1;
	for (int q = 2, t = d; t > 1; q++) {
		if (t % q) {
			continue;
		}
		int m = n;
		while (m % q == 0) {
			m /= q;
		}
		int h = n / m, r = gcd(t, h);
		t /= r;
		int z, b;
		do {
			z = qpow(rng() % n + 1, m, p);
			b = qpow(z, h / q, p);
		} while (b == 1);
		int y = qpow(x, inv(r, m), p);
		for (int i = h / r / q; i; i /= q) {
			int c = qpow(x, i, p);
			for (int j = qpow(y, r * i, p); j != c; j = j * b % p) {
				y = y * z % p;
			}
			z = qpow(z, q, p);
		}
		x = y;
		w = w * z % p;
	}
	vector<int> ans(d);
	for (auto &y : ans) {
		y = x;
		x = x * w % p;
	}
	return ans;
}
