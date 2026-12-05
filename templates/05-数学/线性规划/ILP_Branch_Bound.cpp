/*
依赖同目录 LP_Simplex.cpp。

整数规划问题：
- 最大化 c^T x，约束为 ax <= b、x >= 0，且 x 为整数。

具体实现为带时间上限的精确分支定界。
即到预设的时间后停止搜索，返回当前已经找到的最优可行解。
没超时且返回 -inf，表示没有可行整数解。
如果放宽整数限制后目标值能无限变大，则返回 inf。此时整数问题可能无解，也可能无界。
为保证搜索能结束，需要可行域有界，即每个变量在可行域内有上限，推不出来时自行加 x_j <= U。
超时前没找到可行解时，返回 -inf，且 res.tle 为 true。这不代表一定无解，可能只是时间不够。

ILP t(a, b, c); // all 1-index
t.lim = 1.0;   // 单位（秒），默认 1e18，等价于不限制。
auto res = t.solve();
res.ans 为最优值，res.x 为一组最优解，res.tle 表示是否超时。
*/
struct ILP {
	int n;
	vector<vector<double>> a;
	vector<double> b, c;
	double best = -inf;
	vector<double> bx;
	bool found = false, tle = false;
	double lim = 1e18;
	chrono::steady_clock::time_point st;
	ILP(const vector<vector<double>> &a, const vector<double> &b, const vector<double> &c) : n(c.size() - 1), a(a), b(b), c(c) {}
	double used() {
		return chrono::duration<double>(chrono::steady_clock::now() - st).count();
	}
	bool over() {
		return lim < 1e17 && used() >= lim;
	}
	void put(const vector<double> &x) {
		double val = 0;
		for (int i = 1; i <= n; i++) {
			val += c[i] * x[i];
		}
		if (!found || val > best) {
			best = val;
			bx = x;
			found = true;
		}
	}
	void dfs() {
		if (tle || over()) {
			tle = true;
			return;
		}
		LP lp(a, b, c);
		auto lpres = lp.solve();
		if (tle || over()) {
			tle = true;
			return;
		}
		double v = lpres.ans;
		vector<double> x = lpres.x;
		if (v == -inf || v == inf) {
			return;
		}
		if (found && v <= best + eps) {
			return;
		}
		int j = 0;
		double frac = 0;
		for (int i = 1; i <= n; i++) {
			double f = x[i] - floor(x[i]);
			if (f > eps && f < 1 - eps) {
				double g = min(f, 1 - f);
				if (g > frac) {
					frac = g;
					j = i;
				}
			}
		}
		if (!j) {
			vector<double> y = x;
			for (int i = 1; i <= n; i++) {
				y[i] = round(y[i]);
				if (y[i] < 0) {
					y[i] = 0;
				}
			}
			int m = b.size() - 1;
			for (int i = 1; i <= m; i++) {
				double s = 0;
				for (int k = 1; k <= n; k++) {
					s += a[i][k] * y[k];
				}
				if (s > b[i]) {
					return;
				}
			}
			put(y);
			return;
		}
		double lo = floor(x[j]);
		a.push_back(vector<double>(n + 1, 0));
		b.push_back(lo);
		a.back()[j] = 1;
		dfs();
		a.pop_back();
		b.pop_back();
		if (tle) {
			return;
		}
		a.push_back(vector<double>(n + 1, 0));
		b.push_back(-lo - 1);
		a.back()[j] = -1;
		dfs();
		a.pop_back();
		b.pop_back();
	}
	struct Res {
		double ans;
		vector<double> x;
		bool tle;
	};
	Res solve() {
		st = chrono::steady_clock::now();
		LP lp(a, b, c);
		auto lpres = lp.solve();
		if (over()) {
			tle = true;
			return {-inf, {}, true};
		}
		if (lpres.ans == -inf) {
			return {-inf, {}, false};
		}
		if (lpres.ans == inf) {
			return {inf, {}, false};
		}
		dfs();
		if (!found) {
			return {-inf, {}, tle};
		}
		return {best, bx, tle};
	}
};
