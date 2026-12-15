// 依赖 Poly_Mul.cpp
using i128 = __int128;
const int E = 4;

void trim(vector<int> &a) {
	while (a.size() > 1 && a.back() == 0) {
		a.pop_back();
	}
}

int cmp(const vector<int> &a, const vector<int> &b) {
	if (a.size() != b.size()) {
		return a.size() > b.size() ? 1 : -1;
	}
	for (int i = a.size() - 1; i >= 0; i--) {
		if (a[i] != b[i]) {
			return a[i] > b[i] ? 1 : -1;
		}
	}
	return 0;
}

vector<int> add(vector<int> a, const vector<int> &b) {
	if (a.size() < b.size()) {
		a.resize(b.size());
	}
	int t = 0;
	for (int i = 0; i < a.size(); i++) {
		t += a[i] + (i < b.size() ? b[i] : 0);
		a[i] = t % 10;
		t /= 10;
	}
	if (t) {
		a.push_back(t);
	}
	return a;
}

vector<int> sub(vector<int> a, const vector<int> &b) {
	int t = 0;
	for (int i = 0; i < a.size(); i++) {
		a[i] -= t + (i < b.size() ? b[i] : 0);
		if (a[i] < 0) {
			a[i] += 10;
			t = 1;
		} else {
			t = 0;
		}
	}
	trim(a);
	return a;
}

vector<int> drop(const vector<int> &a, int k) {
	if (k >= a.size()) {
		return {0};
	}
	return vector<int>(a.begin() + k, a.end());
}

vector<int> mul(const vector<int> &a, const vector<int> &b) {
	vector<int> c = a * b;
	int t = 0;
	for (int i = 0; i < c.size(); i++) {
		t += c[i];
		c[i] = t % 10;
		t /= 10;
	}
	while (t) {
		c.push_back(t % 10);
		t /= 10;
	}
	trim(c);
	return c;
}

vector<int> inv(const vector<int> &b, int L) {
	int m = b.size(), k = L < 10 ? L : 10;
	int t = m < 18 ? m : 18;
	int u = 0;
	for (int i = m - 1; i >= m - t; i--) {
		u = u * 10 + b[i];
	}
	if (m > 18) {
		u++;
	}
	i128 p = 1;
	for (int i = 0; i < t + k + E; i++) {
		p *= 10;
	}
	vector<int> x;
	for (int v = p / u; v; v /= 10) {
		x.push_back(v % 10);
	}
	while (k < L) {
		int n = 2 * k < L ? 2 * k : L;
		int q = m < n + E + 2 ? m : n + E + 2;
		vector<int> c = mul(drop(b, m - q), mul(x, x));
		int e = q + 2 * k + E - n;
		vector<int> d = drop(c, e);
		for (int i = 0; i < e && i < c.size(); i++) {
			if (c[i]) {
				d = add(d, {1});
				break;
			}
		}
		vector<int> y(n - k, 0);
		y.insert(y.end(), x.begin(), x.end());
		x = sub(add(y, y), d);
		k = n;
	}
	return x;
}

vector<int> div(const vector<int> &a, const vector<int> &b) {
	if (cmp(a, b) < 0) {
		return {0};
	}
	int n = a.size(), L = n - b.size() + 1;
	vector<int> x = inv(b, L);
	vector<int> p = mul(a, x);
	vector<int> q = drop(p, n + 1 + E);
	vector<int> d = mul(b, q);
	while (cmp(d, a) > 0) {
		q = sub(q, {1});
		d = sub(d, b);
	}
	vector<int> r = sub(a, d);
	while (cmp(r, b) >= 0) {
		q = add(q, {1});
		r = sub(r, b);
	}
	return q;
}

vector<int> rem(const vector<int> &a, const vector<int> &b) {
	return sub(a, mul(b, div(a, b)));
}
