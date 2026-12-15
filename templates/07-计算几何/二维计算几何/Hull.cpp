/*
凸包（Hull.cpp）
依赖 Point.cpp。

hull(p) 返回点集 p 的凸包，逆时针、无共线中间点，从 x 最小、再 y 最小的点开始。
复杂度 O(n log n)。

T = double 时注意精度问题。
*/
vector<P> hull(vector<P> p) {
	sort(p.begin(), p.end());
	p.erase(unique(p.begin(), p.end()), p.end());
	int n = p.size();
	if (n <= 1) {
		return p;
	}
	vector<P> h;
	for (int i = 0; i < n; i++) {
		while (h.size() > 1 && toleft(h[h.size() - 2] - h.back(), p[i] - h.back()) >= 0) {
			h.pop_back();
		}
		h.push_back(p[i]);
	}
	int k = h.size();
	for (int i = n - 2; i >= 0; i--) {
		while (h.size() > k && toleft(h[h.size() - 2] - h.back(), p[i] - h.back()) >= 0) {
			h.pop_back();
		}
		h.push_back(p[i]);
	}
	h.pop_back();
	return h;
}
