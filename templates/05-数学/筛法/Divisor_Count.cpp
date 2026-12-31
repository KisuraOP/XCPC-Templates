/*
init(n);
求 [1, n] 内各数的约数个数 d 和约数和 sigma。
时间复杂度 O(n)。
*/
vector<int> d, sigma;
void init(int n) {
	vector<int> pri, r(n + 1);
	d.resize(n + 1);
	sigma.resize(n + 1);
	d[1] = sigma[1] = 1;
	for (int i = 2; i <= n; i++) {
		if (!r[i]) {
			pri.push_back(i);
			r[i] = 1;
			d[i] = 2;
			sigma[i] = i + 1;
		}
		for (auto p : pri) {
			int x = i * p;
			if (x > n) {
				break;
			}
			r[x] = i % p ? i : r[i];
			d[x] = d[i] + d[r[x]];
			sigma[x] = sigma[i] * p + sigma[r[x]];
			if (i % p == 0) {
				break;
			}
		}
	}
}