/*
RMQ G(arr);
arr 为 1-index。
预处理 O(n + (n / 16) log n)，查询 O(1)。

int res = G(l, r);
返回 [l, r] 内的最大值。
若查询最小值，则将第一行 greater<T> 修改为 less<T>。
*/

template<class T, class Cmp = greater<T>>
struct RMQ {
	const Cmp cmp = Cmp();
	vector<T> a, t[32];
	vector<int> s;
	RMQ() {}
	RMQ(const vector<T> &v) {
		init(v);
	}
	T best(T x, T y) const {
		return cmp(x, y) ? x : y;
	}
	T ask(int l, int r) const {
		if (r - l < 32) {
			int m = (s[r] << (31 - r + l)) & 0xffffffffLL;
			return a[l + 31 - __lg(m)];
		}
		int x = l / 16 + 1, y = r / 16, k = __lg(y - x);
		return best(best(ask(l, l + 31), ask(r - 31, r)), best(t[k][x], t[k][y - (1 << k)]));
	}
	void init(const vector<T> &v) {
		a.assign(v.begin() + (v.empty() ? 0 : 1), v.end());
		s.assign(a.size(), 0);
		for (int i = 0; i < 32; i++) {
			t[i].clear();
		}
		int x = 0;
		for (int i = 0; i < a.size(); i++) {
			while (x && !cmp(a[i - 1 - __lg(x & -x)], a[i])) {
				x &= x - 1;
			}
			s[i] = x = ((x << 1) | 1) & 0xffffffffLL;
			if (i % 16 == 15) {
				for (int k = 0; (16LL << k) <= i + 1; k++) {
					t[k].push_back(ask(i + 1 - (16 << k), i));
				}
			}
		}
	}
	T operator()(int l, int r) const {
		return ask(l - 1, r - 1);
	}
};
