/*
旋转卡壳（Rotating_Calipers.cpp）
依赖 Point.cpp。

diameter(p) 返回 p 的直径平方。
width(p) 返回 p 的最小宽度。
p 为逆时针凸多边形。
复杂度 O(n)。

T = double 时注意精度问题。
*/
T diameter(vector<P> &p) {
	int n = p.size();
	if (n == 0) {
		return 0;
	}
	T ar = 0;
	for (int i = 0; i < n; i++) {
		ar += cross(p[i] - p[0], p[(i + 1) % n] - p[0]);
	}
	if (sgn(ar) == 0) {
		P lo = p[0], hi = p[0];
		for (auto x : p) {
			if (x < lo) {
				lo = x;
			}
			if (hi < x) {
				hi = x;
			}
		}
		return dis2(lo, hi);
	}
	T ans = 0;
	int j = 1;
	for (int i = 0; i < n; i++) {
		int ni = (i + 1) % n;
		P e = p[ni] - p[i];
		if (sgn(len2(e)) == 0) {
			continue;
		}
		ans = max(ans, max(dis2(p[j], p[i]), dis2(p[j], p[ni])));
		while (sgn(cross(e, p[(j + 1) % n] - p[i]) - cross(e, p[j] - p[i])) >= 0) {
			j = (j + 1) % n;
			ans = max(ans, max(dis2(p[j], p[i]), dis2(p[j], p[ni])));
		}
	}
	return ans;
}

double width(vector<P> &p) {
	int n = p.size();
	T ar = 0;
	for (int i = 0; i < n; i++) {
		ar += cross(p[i] - p[0], p[(i + 1) % n] - p[0]);
	}
	if (sgn(ar) == 0) {
		return 0;
	}
	double ans = numeric_limits<double>::max();
	int j = 1;
	for (int i = 0; i < n; i++) {
		int ni = (i + 1) % n;
		P e = p[ni] - p[i];
		if (sgn(len2(e)) == 0) {
			continue;
		}
		T h = cross(e, p[j] - p[i]);
		while (sgn(cross(e, p[(j + 1) % n] - p[i]) - h) >= 0) {
			j = (j + 1) % n;
			h = cross(e, p[j] - p[i]);
		}
		ans = min(ans, h / len(e));
	}
	return ans;
}
