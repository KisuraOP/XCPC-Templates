/*
auto [ans, x] = simplex(a, b, c);
最大化 c^T x，约束为 ax <= b、x >= 0，a、b、c、x 均为 1-index。
ans 为最优值，x 为一组最优解。
无解时返回 {-inf, {}}，目标无界时返回 {inf, {}}。
*/

double eps = 1e-9;
pair<double, vector<double>> simplex(vector<vector<double>> &a, vector<double> &b, vector<double> &c) {
	int m = b.size() - 1, n = c.size() - 1;
	vector<int> bas(m + 1), non(n + 2);
	vector t(m + 2, vector<double>(n + 2));
	double mul = 1;
	for (int j = 1; j <= n; j++) {
		mul = max(mul, fabs(c[j]));
	}
	for (int j = 1; j <= n; j++) {
		non[j] = j;
		t[0][j] = -c[j] / mul;
	}
	for (int i = 1; i <= m; i++) {
		double s = 0;
		for (int j = 1; j <= n; j++) {
			s = max(s, fabs(a[i][j]));
		}
		s = s ? s : 1;
		for (int j = 1; j <= n; j++) {
			t[i][j] = a[i][j] / s;
		}
		bas[i] = n + i;
		t[i][n + 1] = -1;
		t[i][0] = b[i] / s;
	}
	t[m + 1][n + 1] = 1;
	auto pivot = [&](int r, int s) {
		double k = 1 / t[r][s];
		t[r][s] = 1;
		for (int j = 0; j <= n + 1; j++) {
			t[r][j] *= k;
		}
		for (int i = 0; i <= m + 1; i++) {
			if (i != r && t[i][s]) {
				double w = t[i][s];
				t[i][s] = 0;
				for (int j = 0; j <= n + 1; j++) {
					t[i][j] -= w * t[r][j];
				}
			}
		}
		swap(bas[r], non[s]);
	};
	auto run = [&](int p) {
		while (true) {
			int r = 0, s = 0;
			for (int j = 1; j <= n + 1; j++) {
				if (non[j] && t[p][j] < -eps && (!s || non[j] < non[s])) {
					s = j;
				}
			}
			if (!s) {
				return true;
			}
			for (int i = 1; i <= m; i++) {
				if (t[i][s] > eps && (!r || pair{t[i][0] / t[i][s], bas[i]} < pair{t[r][0] / t[r][s], bas[r]})) {
					r = i;
				}
			}
			if (!r) {
				return false;
			}
			pivot(r, s);
		}
	};
	int r = 0;
	for (int i = 1; i <= m; i++) {
		if (t[i][0] < (r ? t[r][0] : -eps)) {
			r = i;
		}
	}
	if (r) {
		pivot(r, n + 1);
		if (!run(m + 1) || t[m + 1][0] < -eps) {
			return {-inf, {}};
		}
		for (int i = 1; i <= m; i++) {
			if (!bas[i]) {
				int s = 0;
				for (int j = 1; j <= n + 1; j++) {
					if (fabs(t[i][j]) > (s ? fabs(t[i][s]) : eps)) {
						s = j;
					}
				}
				if (s) {
					pivot(i, s);
				}
			}
		}
	}
	if (!run(0)) {
		return {inf, {}};
	}
	vector<double> x(n + 1);
	for (int i = 1; i <= m; i++) {
		if (bas[i] && bas[i] <= n) {
			x[bas[i]] = t[i][0];
		}
	}
	return {t[0][0] * mul, x};
}
