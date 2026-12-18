/*
三角剖分（Triangulation_NLogN.cpp）
Triangulation_NLogN.cpp
└─ Point.cpp：P（<、-）
仅支持整数坐标。

p[0..n-1] 为逆时针简单多边形，n >= 3，边界无三连续共线，允许非连续共线。
vector<array<int, 3>> ans = triangulate(p);
返回 n - 2 个三角形，顶点编号为 0..n-1，按逆时针排列。
时间复杂度 O(n log n)。
*/
using i128 = __int128;
vector<array<int, 3>> triangulate(vector<P> p) {
	int n = p.size();
	vector<array<int, 3>> ans;
	auto crs = [&](int a, int b, int c) {
		P u = p[b] - p[a], v = p[c] - p[a];
		return (i128)u.x * v.y - (i128)u.y * v.x;
	};
	vector<int> o(n);
	iota(o.begin(), o.end(), 0);
	auto cmp = [&](int a, int b) {
		return p[a] < p[b];
	};
	sort(o.begin(), o.end(), cmp);
	using E = pair<int, int>;
	auto less = [&](E a, E b) {
		auto [x, y] = a;
		auto [u, v] = b;
		if (x == u) {
			return crs(x, y, v) > 0;
		}
		return cmp(x, u) ? crs(x, y, u) > 0 : crs(u, v, x) < 0;
	};
	set<E, decltype(less)> s(less);
	vector<vector<int>> q(n);
	auto add = [&](E e, int v) {
		auto [a, b] = e;
		bool low = (a + 1) % n == b;
		auto &t = q[low ? a : b];
		while (t.size() > 1) {
			int x = t.back(), y = t[t.size() - 2];
			if (!low) {
				swap(x, y);
			}
			if (crs(v, x, y) <= 0) {
				break;
			}
			ans.push_back({v, x, y});
			t.pop_back();
		}
		t.push_back(v);
	};
	for (auto v : o) {
		int a = (v + n - 1) % n, b = (v + 1) % n;
		bool l = cmp(a, v), r = cmp(b, v);
		for (auto u : {a, b}) {
			if (cmp(u, v)) {
				add({u, v}, v);
				s.erase({u, v});
			}
		}
		if (l != r || crs(a, v, b) < 0) {
			auto it = s.lower_bound({v, v});
			if (!l || r) {
				add(*prev(it), v);
			}
			if (!r || l) {
				add(*it, v);
			}
		}
		for (auto u : {a, b}) {
			if (cmp(v, u)) {
				s.emplace(v, u);
				add({v, u}, v);
			}
		}
	}
	return ans;
}
