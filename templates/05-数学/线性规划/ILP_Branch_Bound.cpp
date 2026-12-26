/*
依赖同目录 LP_Simplex.cpp。
auto [ans, x, tle] = ilp(a, b, c, lim);
最大化 c^T x，约束为 ax <= b、x >= 0 且 x 为整数，a、b、c、x 均为 1-index。
lim 为时间上限（秒），默认 1e18 表示不限制。
tle 为 true 表示超时，此时返回超时前找到的最优可行解，未找到时返回 {-inf, {}, true}。
未超时且 x 为空时，ans = -inf 表示无可行整数解，ans = inf 表示松弛问题无界。
搜索结束需可行域有界，必要时自行添加 x_j <= U，最坏时间复杂度为指数级。
*/
tuple<double, vector<double>, bool> ilp(vector<vector<double>> a, vector<double> b, vector<double> &c, double lim = 1e18) {
	int n = c.size() - 1, m0 = b.size() - 1;
	double best = -inf;
	vector<double> bx;
	bool tle = false;
	auto st = chrono::steady_clock::now();
	auto over = [&]() {
		return chrono::duration<double>(chrono::steady_clock::now() - st).count() >= lim;
	};
	auto dfs = [&](auto self) -> void {
		if (over()) {
			tle = true;
			return;
		}
		auto [v, x] = simplex(a, b, c);
		if (over()) {
			tle = true;
			return;
		}
		int m = b.size() - 1;
		if (x.empty()) {
			if (v == inf && m == m0) {
				best = inf;
			}
			return;
		}
		if (!bx.empty() && v <= best + eps) {
			return;
		}
		int j = 0;
		double frac = eps;
		for (int i = 1; i <= n; i++) {
			double g = fabs(x[i] - round(x[i]));
			if (g > frac) {
				frac = g;
				j = i;
			}
		}
		if (!j) {
			double val = 0;
			for (int i = 1; i <= n; i++) {
				x[i] = max<double>(0, round(x[i]));
				val += c[i] * x[i];
			}
			for (int i = 1; i <= m; i++) {
				double s = 0;
				for (int k = 1; k <= n; k++) {
					s += a[i][k] * x[k];
				}
				if (s > b[i] + eps) {
					return;
				}
			}
			if (bx.empty() || val > best) {
				best = val;
				bx = x;
			}
			return;
		}
		double lo = floor(x[j]);
		a.emplace_back(n + 1);
		b.push_back(0);
		for (auto k : {1, -1}) {
			if (tle || (!bx.empty() && v <= best + eps)) {
				break;
			}
			a.back()[j] = k;
			b.back() = k > 0 ? lo : -lo - 1;
			self(self);
		}
		a.pop_back();
		b.pop_back();
	};
	dfs(dfs);
	return {best, bx, tle};
}
