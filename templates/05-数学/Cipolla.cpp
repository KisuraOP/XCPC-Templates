/*
p 为质数，p^2 < 2^63。

auto ans = cipolla(n, p);
返回 x^2 \equiv n \pmod{p} 在 [0, p) 内的所有解，无解返回空数组。

期望时间复杂度 O(log p)。
*/
int qpow(int k, int n, int p) {
	int s = 1;
	for ( ; n; n >>= 1, k = k * k % p) {
		if (n & 1) {
			s = s * k % p;
		}
	}
	return s;
}

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

vector<int> cipolla(int n, int p) {
	n = (n % p + p) % p;
	if (!n || p == 2) {
		return {n};
	}
	if (qpow(n, (p - 1) / 2, p) != 1) {
		return {};
	}
	int t, w;
	do {
		t = rng() % p;
		w = (t * t - n + p) % p;
	} while (qpow(w, (p - 1) / 2, p) != p - 1);
	using P = array<int, 2>;
	auto mul = [&](P x, P y) {
		auto [a, b] = x;
		auto [c, d] = y;
		return P{(a * c % p + b * d % p * w) % p, (a * d % p + b * c) % p};
	};
	P s{1, 0}, k{t, 1};
	for (int i = (p + 1) / 2; i; i >>= 1, k = mul(k, k)) {
		if (i & 1) {
			s = mul(s, k);
		}
	}
	int x = min(s[0], p - s[0]);
	return {x, p - x};
}