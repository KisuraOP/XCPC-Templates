/*
auto [ans, x] = simplex(a, b, c);
最大化 c^T x，约束为 ax <= b、x >= 0，a、b、c、x 均为 1-index。
ans 为最优值，x 为一组最优解。
无解时返回 {-inf, {}}，目标无界时返回 {inf, {}}。
*/
constexpr double eps = 1e-9;
pair<double, vector<double>> simplex(vector<vector<double>> a, vector<double> &b, vector<double> &c) {
	int m = b.size() - 1, n = c.size() - 1;
	vector<int> bas(m + 1), non(n + 1);
	iota(non.begin(), non.end(), 0);
	double mul = 1;
	a[0].assign(n + 1, 0);
	for (int j = 1; j <= n; j++) {
		mul = max(mul, fabs(c[j]));
	}
	for (int j = 1; j <= n; j++) {
		a[0][j] = -c[j] / mul;
	}
	for (int i = 1; i <= m; i++) {
		bas[i] = n + i;
		a[i][0] = b[i];
	}
	double tol = 1e-10;
	bool ok = false;
	for (int it = 0; ; it++) {
		bool fir = it < m + n;
		int r = 0, s = 0;
		for (int i = 1; !ok && i <= m; i++) {
			if (a[i][0] < -eps && (!r || (fir ? a[i][0] < a[r][0] : bas[i] < bas[r]))) {
				r = i;
			}
		}
		for (int j = 1; j <= n; j++) {
			if (a[r][j] < -tol && (!s || (r && fir ? a[r][j] < a[r][s] : non[j] < non[s]))) {
				s = j;
			}
		}
		if (!s) {
			if (r) {
				return {-inf, {}};
			}
			break;
		}
		if (!r) {
			ok = true;
			auto key = [&](int i) {
				return pair{max(1e-16L, a[i][0] / a[i][s]), bas[i]};
			};
			for (int i = 1; i <= m; i++) {
				if (a[i][s] > tol && (!r || key(i) < key(r))) {
					r = i;
				}
			}
			if (!r) {
				return {inf, {}};
			}
		}
		swap(bas[r], non[s]);
		double k = 1 / a[r][s];
		a[r][s] = 1;
		for (auto &v : a[r]) {
			v *= k;
		}
		for (int i = 0; i <= m; i++) {
			if (i != r && a[i][s]) {
				double w = a[i][s];
				a[i][s] = 0;
				for (int j = 0; j <= n; j++) {
					a[i][j] -= w * a[r][j];
				}
			}
		}
	}
	vector<double> x(n + 1);
	for (int i = 1; i <= m; i++) {
		if (bas[i] <= n) {
			x[bas[i]] = a[i][0];
		}
	}
	return {a[0][0] * mul, x};
}
