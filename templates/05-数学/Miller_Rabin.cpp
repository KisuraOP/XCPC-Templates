/*
检验 long long 范围内的质数。
时间复杂度 O(|A| \log n), 如下代码中 |A| = 9。
*/

using i128 = __int128;
int mul(int a, int b, int m) {
	return (i128)a * b % m;
}
int qpow(int k, int n, int p) {
	int s = 1;
	for ( ; n; n >>= 1, k = mul(k, k, p)) {
		if (n & 1) {
			s = mul(s, k, p);
		}
	}
	return s;
}
int A[] = {2, 3, 5, 7, 11, 13, 17, 19, 37};
bool isprime(int n) {
	if (n < 2) {
		return false;
	}
	int s = __builtin_ctzll(n - 1);
	int d = (n - 1) >> s;
	for (auto a : A) {
		if (a == n) {
			return true;
		}
		int x = qpow(a, d, n);
		if (x == 1 || x == n - 1) {
			continue;
		}
		bool ok = false;
		for (int i = 0; i < s - 1; i++) {
			x = mul(x, x, n);
			if (x == n - 1) {
				ok = true;
				break;
			}
		}
		if (!ok) {
			return false;
		}
	}
	return true;
}