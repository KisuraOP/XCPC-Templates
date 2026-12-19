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
	set<P3> seen;
	vector<int> id;
	for (int i = 0; i < n; i++) {
		if (seen.insert(p[i]).second) {
			id.push_back(i);
		}
	}
	if (id.size() < 4) {
		return {};
	}
	int a = 0, b = id[1], c = -1, d = -1;
	P3 u = p[b] - p[a];
	for (auto i : id) {
		if (!is_zero(cross(u, p[i] - p[a]))) {
			c = i;
			break;
		}
	}
	if (c < 0) {
		return {};
	}
	for (auto i : id) {
		if (i != a && i != b && i != c && det(u, p[c] - p[a], p[i] - p[a]) != 0) {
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
	for (auto i : id) {
		if (i == a || i == b || i == c || i == d) {
			continue;
		}
		vector<array<int, 3>> nf;
		set<pair<int, int>> hz;
		auto cut = [&](int x, int y) {
			if (!hz.erase({y, x})) {
				hz.insert({x, y});
			}
		};
		for (auto [x, y, z] : f) {
			if (det(p[y] - p[x], p[z] - p[x], p[i] - p[x]) > 0) {
				cut(x, y);
				cut(y, z);
				cut(z, x);
			} else {
				nf.push_back({x, y, z});
			}
		}
		for (auto [x, y] : hz) {
			nf.push_back({x, y, i});
		}
		f.swap(nf);
	}
	return f;
}
