/*
依赖 Poly_Mul.cpp，每次卷积的结果长度不能超过 2^23。
Big 按十进制低位在前存储非负整数，零为 {0}，无多余前导零。

cmp(a, b) 返回 -1、0 或 1，分别表示 a < b、a = b 或 a > b。
add(a, b)、sub(a, b)、mul(a, b) 分别求和、差、积，减法要求 a >= b。
auto [q, r] = divmod(a, b);  商和余数，要求 b > 0。

n 为较大位数，比较、加减时间复杂度 O(n)，乘除时间复杂度 O(n log n)。
*/
using Big = vector<int>;

int cmp(const Big &a, const Big &b) {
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

Big norm(Big a, bool neg = false) {
	int t = 0;
	for (auto &x : a) {
		x += t;
		t = neg ? -(x < 0) : x / 10;
		x -= t * 10;
	}
	while (t) {
		a.push_back(t % 10);
		t /= 10;
	}
	while (a.size() > 1 && !a.back()) {
		a.pop_back();
	}
	return a;
}

Big add(Big a, const Big &b, int s = 1) {
	a.resize(max(a.size(), b.size()));
	int i = 0;
	for (auto x : b) {
		a[i++] += s * x;
	}
	return norm(move(a), s < 0);
}
Big sub(Big a, const Big &b) {
	return add(move(a), b, -1);
}
Big mul(const Big &a, const Big &b) {
	return norm(a * b);
}

Big drop(const Big &a, int k) {
	int n = a.size();
	if (k >= n) {
		return {0};
	}
	return Big(a.begin() + k, a.end());
}

Big inv(const Big &b, int k) {
	int m = b.size(), t = min(m, k + 3);
	Big c = drop(b, m - t);
	if (m > t) {
		c = add(c, {1});
	}
	if (k <= 7) {
		int u = 0, p = 1;
		for (int i = c.size() - 1; i >= 0; i--) {
			u = u * 10 + c[i];
		}
		for (int i = 0; i < k + t; i++) {
			p *= 10;
		}
		return norm({p / u});
	}
	int j = k / 2 + 1;
	Big x = inv(b, j);
	Big y(t + j + 1);
	y.back() = 2;
	return drop(mul(x, sub(y, mul(x, c))), t + 2 * j - k);
}

pair<Big, Big> divmod(const Big &a, const Big &b) {
	if (cmp(a, b) < 0) {
		return {{0}, a};
	}
	int n = a.size(), m = b.size();
	Big q = drop(mul(a, inv(b, n - m + 1)), n + 1);
	Big r = sub(a, mul(b, q));
	if (cmp(r, b) >= 0) {
		q = add(q, {1});
		r = sub(r, b);
	}
	return {move(q), move(r)};
}
