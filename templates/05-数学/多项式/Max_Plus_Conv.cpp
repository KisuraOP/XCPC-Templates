// 两个非空离散凹序列，c[k] = max_{i+j=k} (a[i] + b[j])。
vector<int> merge(const vector<int> &a, const vector<int> &b) {
	int n = a.size(), m = b.size();
	vector<int> c(n + m - 1);
	int i = 0, j = 0;
	c[0] = a[0] + b[0];
	while (i + j < n + m - 2) {
		if (j + 1 == m || (i + 1 < n && a[i + 1] + b[j] > a[i] + b[j + 1])) {
			i++;
		} else {
			j++;
		}
		c[i + j] = a[i] + b[j];
	}
	return c;
}