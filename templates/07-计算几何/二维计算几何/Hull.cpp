/*
凸包（Hull.cpp）
Hull.cpp
└─ Point.cpp：P（-、<、==、!=）、toleft

hull(p) 返回 p 的凸包顶点下标（0-index），逆时针、无共线中间点。
从 x 最小、再 y 最小的点开始，重复点只保留编号最小的下标。
时间复杂度 O(n log n)。

T = double 时注意精度问题。
*/
vector<int> hull(vector<P> p) {
	int n = p.size();
	vector<int> id(n);
	iota(id.begin(), id.end(), 0);
	sort(id.begin(), id.end(), [&](int a, int b) {
		return p[a] != p[b] ? p[a] < p[b] : a < b;
	});
	id.erase(unique(id.begin(), id.end(), [&](int a, int b) {
		return p[a] == p[b];
	}), id.end());
	n = id.size();
	if (n <= 1) {
		return id;
	}
	vector<int> h;
	for (int i = 0; i < n; i++) {
		while (h.size() > 1 && toleft(p[h[h.size() - 2]] - p[h.back()], p[id[i]] - p[h.back()]) >= 0) {
			h.pop_back();
		}
		h.push_back(id[i]);
	}
	int k = h.size();
	for (int i = n - 2; i >= 0; i--) {
		int m = h.size();
		while (m > k && toleft(p[h[h.size() - 2]] - p[h.back()], p[id[i]] - p[h.back()]) >= 0) {
			h.pop_back();
			m--;
		}
		h.push_back(id[i]);
	}
	h.pop_back();
	return h;
}
