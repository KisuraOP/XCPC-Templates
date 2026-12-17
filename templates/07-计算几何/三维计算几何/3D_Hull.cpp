/*
三维凸包（3D_Hull.cpp）
3D_Hull.cpp
└─ 3D_Base.cpp：P3（-、<）、cross、det、is_zero
   └─ ../二维计算几何/Point.cpp：T、eps、sgn

hull(p) 返回三维凸包的三角面，每个面为三个输入点下标（0-index），法向量朝外。
重复点只保留编号最小的下标。
时间复杂度 O(n^2 log n)。

T = double 时注意精度问题。
*/
vector<array<int, 3>> hull(vector<P3> p) {
	int n = p.size();
	vector<char> dup(n);
	set<P3> seen;
	for (int i = 0; i < n; i++) {
		if (!seen.insert(p[i]).second) {
			dup[i] = 1;
		}
	}
	int a = 0, b = -1, c = -1, d = -1;
	for (int i = 1; i < n; i++) {
		if (!dup[i]) {
			b = i;
			break;
		}
	}
	if (b < 0) {
		return {};
	}
	for (int i = 0; i < n; i++) {
		if (dup[i] || i == a || i == b) {
			continue;
		}
		if (!is_zero(cross(p[b] - p[a], p[i] - p[a]))) {
			c = i;
			break;
		}
	}
	if (c < 0) {
		return {};
	}
	for (int i = 0; i < n; i++) {
		if (dup[i] || i == a || i == b || i == c) {
			continue;
		}
		if (det(p[b] - p[a], p[c] - p[a], p[i] - p[a]) != 0) {
			d = i;
			break;
		}
	}
	if (d < 0) {
		return {};
	}
	vector<array<int, 3>> f;
	auto add = [&](int x, int y, int z, int w) {
		if (det(p[y] - p[x], p[z] - p[x], p[w] - p[x]) > 0) {
			swap(y, z);
		}
		f.push_back({x, y, z});
	};
	add(a, b, c, d);
	add(a, b, d, c);
	add(a, c, d, b);
	add(b, c, d, a);
	for (int i = 0; i < n; i++) {
		if (dup[i] || i == a || i == b || i == c || i == d) {
			continue;
		}
		int F = f.size();
		vector<char> vis(F);
		set<pair<int, int>> hz;
		auto cut = [&](int x, int y) {
			if (!hz.erase({y, x})) {
				hz.insert({x, y});
			}
		};
		for (int j = 0; j < F; j++) {
			int x = f[j][0], y = f[j][1], z = f[j][2];
			if (det(p[y] - p[x], p[z] - p[x], p[i] - p[x]) > 0) {
				vis[j] = 1;
				cut(x, y);
				cut(y, z);
				cut(z, x);
			}
		}
		if (hz.empty()) {
			continue;
		}
		vector<array<int, 3>> nf;
		for (int j = 0; j < F; j++) {
			if (!vis[j]) {
				nf.push_back(f[j]);
			}
		}
		for (auto [x, y] : hz) {
			nf.push_back({x, y, i});
		}
		f.swap(nf);
	}
	return f;
}
