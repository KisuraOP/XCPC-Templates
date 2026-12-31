/*
依赖 Du.cpp 和 ../Phi_Mu.cpp。

auto [sphi, smu] = du(n, b);
预处理前 b 项，返回欧拉函数、莫比乌斯函数在 [1, n] 的和。
*/
using i128 = __int128;

array<int, 2> du(int n, int b) {
	init(b);
	vector<int> s(b + 1), t(b + 1);
	for (int i = 1; i <= b; i++) {
		s[i] = (s[i - 1] + phi[i]) % mod;
		t[i] = (t[i - 1] + mu[i] + mod) % mod;
	}
	auto g = [](int x) {
		return x % mod;
	};
	Du a{move(s), g, [](int x) {
		return (i128)x * (x + 1) / 2 % mod;
	}};
	Du c{move(t), g, [](int) {
		return 1;
	}};
	return {a.sum(n), c.sum(n)};
}
