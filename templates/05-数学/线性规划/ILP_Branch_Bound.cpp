/*
依赖同目录 LP_Simplex.cpp。

ILP ilp(a, b, c);
auto res = ilp.solve();
res.ans 为最优值，res.x 为一组最优解。

最大化 c^T x，约束为 ax <= b、x >= 0，且 x 为整数，a、b、c 为 1-index。
返回 -inf 表示无整数解。
若去掉整数限制后无界，则返回 inf，此时无法区分整数无解还是整数无界。
需要可行域有界（必要时自行加 x_j <= U）。
*/
struct ILP {
	int n;
	vector<vector<double>> a;
	vector<double> b, c;
	double best = -inf;
	vector<double> bx;
	bool found = false;
	ILP(const vector<vector<double>> &a, const vector<double> &b,
		const vector<double> &c) :
		n(c.size() - 1), a(a), b(b), c(c) {}
	void dfs() {
		LP lp(a, b, c);
		auto lpres = lp.solve();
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
			double val = 0;
			for (int i = 1; i <= n; i++) {
				y[i] = max(0.0L, round(y[i]));
				val += c[i] * y[i];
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
			if (!found || val > best) {
				best = val;
				bx = y;
				found = true;
			}
			return;
		}
		double lo = floor(x[j]);
		a.push_back(vector<double>(n + 1, 0));
		b.push_back(lo);
		a.back()[j] = 1;
		dfs();
		a.pop_back();
		b.pop_back();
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
	};
	Res solve() {
		LP lp(a, b, c);
		auto lpres = lp.solve();
		if (lpres.ans == -inf) {
			return {-inf, {}};
		}
		if (lpres.ans == inf) {
			return {inf, {}};
		}
		dfs();
		if (!found) {
			return {-inf, {}};
		}
		return {best, bx};
	}
};
