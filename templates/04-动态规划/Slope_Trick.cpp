/*
Slope f; 维护分段线性凸函数 F(x)，初始 F(x) = 0。
f.mn 为最小值，取到最小值的 x 构成区间 [f.left(), f.right()]。
无界端点用 -inf 或 inf 表示。

f.mn += c; F(x) 加上常数 c。
f.add_l(a); F(x) 加上 max(a - x, 0)。
f.add_r(a); F(x) 加上 max(x - a, 0)。
f.add_abs(a); F(x) 加上 |x - a|。

f.prefix_min(); F(x) 变为 F 在 (-inf, x] 上的最小值。
f.suffix_min(); F(x) 变为 F 在 [x, inf) 上的最小值。
f.slide_min(a, b); F(x) 变为 F 在 [x - b, x - a] 上的最小值，a <= b。

n 次操作的总时间复杂度 O(n log n)。
*/
struct Slope {
	priority_queue<int> L;
	priority_queue<int, vector<int>, greater<int>> R;
	int l = 0, r = 0, mn = 0;

	int left() {
		return L.empty() ? -inf : L.top() + l;
	}
	int right() {
		return R.empty() ? inf : R.top() + r;
	}
	void add_l(int a) {
		R.push(a - r);
		int b = right();
		mn += a - b;
		L.push(b - l);
		R.pop();
	}
	void add_r(int a) {
		L.push(a - l);
		int b = left();
		mn += b - a;
		R.push(b - r);
		L.pop();
	}
	void add_abs(int a) {
		add_l(a);
		add_r(a);
	}
	void prefix_min() {
		R = {};
	}
	void suffix_min() {
		L = {};
	}
	void slide_min(int a, int b) {
		l += a;
		r += b;
	}
};
