/*
依赖 Fenwick.cpp。

Fenwick2D t(a);
a 存放所有可能的加点位置 {x, y}，初始点权均为 0。

t.add(x, y, w); 将 (x, y) 的点权增加 w。

t.sum(x1, y1, x2, y2);
返回闭矩形 [x1, x2] × [y1, y2] 内的点权和。

n 为 a 的长度。预处理时间复杂度 O(n log n)，单次操作 O(log^2 n)。
*/
struct Fenwick2D {
	int n;
	vector<int> x;
	vector<vector<int>> y;
	vector<Fenwick> t;

	int le(auto &a, int v) {
		return upper_bound(a.begin(), a.end(), v) - a.begin();
	}
	int lt(auto &a, int v) {
		return lower_bound(a.begin(), a.end(), v) - a.begin();
	}
	Fenwick2D(auto a) : n(a.size()), y(n + 1) {
		for (auto p : a) {
			x.push_back(p[0]);
		}
		sort(x.begin(), x.end());
		auto cmp = [](auto a, auto b) {
			return a[1] < b[1];
		};
		sort(a.begin(), a.end(), cmp);
		for (auto [u, v] : a) {
			for (int i = le(x, u); i <= n; i += i & -i) {
				y[i].push_back(v);
			}
		}
		for (auto &b : y) {
			t.emplace_back(b.size());
		}
	}
	void add(int u, int v, int w) {
		for (int i = le(x, u); i <= n; i += i & -i) {
			t[i].add(le(y[i], v), w);
		}
	}
	int sum(int x1, int y1, int x2, int y2) {
		auto query = [&](int i) {
			int res = 0;
			for (; i; i -= i & -i) {
				res += t[i].sum(le(y[i], y2)) - t[i].sum(lt(y[i], y1));
			}
			return res;
		};
		return query(le(x, x2)) - query(lt(x, x1));
	}
};
