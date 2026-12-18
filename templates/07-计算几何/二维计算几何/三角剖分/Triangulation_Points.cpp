/*
点集 Delaunay 三角剖分（Triangulation_Points.cpp）
Triangulation_Points.cpp
└─ Point.cpp：P（<、-）、cross、len2
仅支持整数坐标，|x|, |y| <= 10^9。

p[0..n-1] 为无序点集，重复点只保留最小下标。
vector<array<int, 3>> ans = triangulate_points(p);
每个三角形按逆时针返回原下标。共圆时返回任一合法剖分，全共线时返回空集。
时间复杂度 O(n log n)。
*/
using i128 = __int128;
vector<array<int, 3>> triangulate_points(vector<P> p) {
	int n = p.size();
	map<P, int> id;
	for (int i = 0; i < n; i++) {
		id.emplace(p[i], i);
	}
	vector<int> o, h(n, -1);
	for (auto [v, i] : id) {
		o.push_back(i);
	}
	n = o.size();
	auto crs = [&](int a, int b, int c) {
		return cross(p[b] - p[a], p[c] - p[a]);
	};
	vector<int> to(6 * n, -1), pool(3 * n);
	vector<array<int, 2>> t(6 * n);
	iota(pool.begin(), pool.end(), 0);
	auto link = [&](int x, int y, int d) {
		t[x][d] = y;
		t[y][d ^ 1] = x;
	};
	for (int w = 1; w < n; w *= 2) {
		for (int m = w; m < n; m += 2 * w) {
			int v[2] = {o[m - 1], o[m]};
			int u[2] = {h[v[0]], h[v[1]]};
			auto in = [&](int i, int j) {
				P q = p[to[j]];
				P x = p[v[0]] - q, y = p[v[1]] - q, z = p[to[i]] - q;
				return (i128)len2(x) * cross(y, z) + (i128)len2(y) * cross(z, x) + (i128)len2(z) * cross(x, y) > 0;
			};
			auto side = [&](int j) {
				return j < 0 ? 0 : crs(v[0], v[1], to[j]);
			};
			while (side(u[0]) < 0 || side(u[1]) < 0) {
				int d = side(u[0]) >= 0, j = u[d];
				v[d] = to[j];
				u[d] = t[j ^ 1][d ^ 1];
			}
			h[v[0]] = 2 * pool.back();
			h[v[1]] = h[v[0]] + 1;
			while (true) {
				int k = 2 * pool.back(), c = -1, r = -1;
				pool.pop_back();
				for (auto d : {0, 1}) {
					int i = k + d, x = u[d];
					to[i] = v[d ^ 1];
					t[i] = {i, i};
					if (x >= 0) {
						link(i, t[x][d], d);
						link(x, i, d);
					}
					int j = t[i][d];
					while (side(j) > 0 && in(j, t[j][d])) {
						for (auto z : {j, j ^ 1}) {
							link(t[z][1], t[z][0], 0);
							to[z] = -1;
						}
						pool.push_back(j / 2);
						j = t[i][d];
					}
					if (side(j) > 0 && (c < 0 || in(c, j))) {
						c = j;
						r = d;
					}
					u[d] = i;
				}
				if (c < 0) {
					break;
				}
				v[r] = to[c];
				u[r] = c ^ 1;
			}
		}
	}
	vector<array<int, 3>> ans;
	for (int i = 0; i < 6 * n; i++) {
		int a = to[i ^ 1], b = to[i], c = to[t[i][0]];
		if (a < b && a < c && crs(a, b, c) > 0) {
			ans.push_back({a, b, c});
		}
	}
	return ans;
}
