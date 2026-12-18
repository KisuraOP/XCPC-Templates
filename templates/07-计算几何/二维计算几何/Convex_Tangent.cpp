/*
凸多边形切线与极值点（Convex_Tangent.cpp）
Convex_Tangent.cpp
├─ Point.cpp：P（-）、T、cross、dot、sgn
└─ Line.cpp：L

extreme(p, v) 返回使 dot(p[i], v) 最大的顶点下标。
tangent(p, a) 返回过点 a 的两条切线 {右切点, 左切点}。
右切点 i 表示多边形在射线 a -> p[i] 右侧的切点。
左切点 j 表示多边形在射线 a -> p[j] 左侧的切点。
tangent(p, l) 返回与直线 l 平行的两条切线的 {右侧切点, 左侧切点} 下标，左右按 l 的方向判断。
要求 p 为逆时针严格凸，a 在凸包外，l.a != l.b。
复杂度 O(log n)。

T = double 时注意精度问题。
*/
template<class F>
int peak(int n, F cmp) {
	bool c0 = cmp(0, 1 % n) >= 0;
	if (!c0 && cmp(n - 1, 0) >= 0) {
		return 0;
	}
	int l = 1, r = n - 1;
	while (l < r) {
		int i = (l + r) / 2;
		bool c = cmp(i, i + 1) >= 0;
		int t = cmp(0, i);
		if ((i == 1 && c == c0 && !t) || c != (c == c0 && t <= 0)) {
			l = i + 1;
		} else {
			r = i;
		}
	}
	return l % n;
}

int extreme(vector<P> &p, P v) {
	auto cmp = [&](int i, int j) {
		return sgn(dot(p[j] - p[i], v));
	};
	return peak(p.size(), cmp);
}

int tangent_one(vector<P> &p, P a, int s) {
	auto cmp = [&](int i, int j) {
		return s * sgn(cross(p[i] - a, p[j] - p[i]));
	};
	return peak(p.size(), cmp);
}

pair<int, int> tangent(vector<P> &p, P a) {
	int n = p.size();
	if (n == 2) {
		if (sgn(cross(p[1] - p[0], a - p[0])) == 0) {
			return {0, 1};
		}
		return sgn(cross(p[1] - a, p[0] - a)) <= 0 ? make_pair(1, 0) : make_pair(0, 1);
	}
	return {tangent_one(p, a, 1), tangent_one(p, a, -1)};
}

pair<int, int> tangent(vector<P> &p, L l) {
	P d = l.b - l.a;
	P n(d.y, -d.x);
	return {extreme(p, n), extreme(p, -n)};
}
