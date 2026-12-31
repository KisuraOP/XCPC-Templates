/*
init(n);
求 [2, n] 内的质数表 pri 和各数的最小质因子 minp。
时间复杂度 O(n)。
*/
vector<int> pri, minp;
void init(int n) {
	minp.resize(n + 1);
	for (int i = 2; i <= n; i++) {
		if (!minp[i]) {
			pri.push_back(i);
			minp[i] = i;
		}
		for (auto p : pri) {
			int x = i * p;
			if (x > n || p > minp[i]) {
				break;
			}
			minp[x] = p;
		}
	}
}