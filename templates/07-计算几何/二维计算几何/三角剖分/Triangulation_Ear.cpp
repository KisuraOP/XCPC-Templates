/*
耳切法（Triangulation_Ear.cpp）
Triangulation_Ear.cpp
└─ Point.cpp：P（-）、cross
仅支持整数坐标。

p[0..n-1] 为逆时针简单多边形，n >= 3，边界无三连续共线，允许非连续共线。
vector<array<int, 3>> ans = triangulate(p);
返回 n - 2 个三角形，顶点编号为 0..n-1，按逆时针排列。
时间复杂度 O(n^2)。
*/
vector<array<int, 3>> triangulate(vector<P> p) {
	int n = p.size();
	vector<array<int, 3>> ans;
	vector<int> L(n), R(n), q;
	vector<char> ok(n, 1);
	for (int i = 0; i < n; i++) {
		L[i] = (i + n - 1) % n;
		R[i] = (i + 1) % n;
	}
	auto in = [&](int a, int b, int c, int w) {
		return cross(p[b] - p[a], p[w] - p[a]) >= 0
			&& cross(p[c] - p[b], p[w] - p[b]) >= 0
			&& cross(p[a] - p[c], p[w] - p[c]) >= 0;
	};
	auto ear = [&](int v) {
		int a = L[v], b = R[v];
		if (cross(p[v] - p[a], p[b] - p[a]) <= 0) {
			return false;
		}
		for (int w = R[a]; w != a; w = R[w]) {
			if (w != v && w != b && in(a, v, b, w)) {
				return false;
			}
		}
		return true;
	};
	for (int i = 0; i < n; i++) {
		if (ear(i)) {
			q.push_back(i);
		}
	}
	int cnt = n;
	while (cnt > 3) {
		while (!q.empty() && (!ok[q.back()] || !ear(q.back()))) {
			q.pop_back();
		}
		int v = q.back();
		q.pop_back();
		int a = L[v], b = R[v];
		ans.push_back({a, v, b});
		ok[v] = 0;
		R[a] = b;
		L[b] = a;
		cnt--;
		if (cnt > 3) {
			if (ear(a)) {
				q.push_back(a);
			}
			if (ear(b)) {
				q.push_back(b);
			}
		}
	}
	int i = 0;
	while (!ok[i]) {
		i++;
	}
	ans.push_back({i, R[i], R[R[i]]});
	return ans;
}
