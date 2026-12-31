/*
init(n);
求 [1, n] 内各数的欧拉函数 phi 和莫比乌斯函数 mu。
时间复杂度 O(n)。
*/
vector<int> phi, mu;
void init(int n) {
	vector<int> pri;
	phi.assign(n + 1, 0);
	mu.assign(n + 1, 0);
	phi[1] = mu[1] = 1;
	for (int i = 2; i <= n; i++) {
		if (!phi[i]) {
			pri.push_back(i);
			phi[i] = i - 1;
			mu[i] = -1;
		}
		for (auto p : pri) {
			int x = i * p;
			if (x > n) {
				break;
			}
			if (i % p == 0) {
				phi[x] = phi[i] * p;
				break;
			}
			phi[x] = phi[i] * (p - 1);
			mu[x] = -mu[i];
		}
	}
}