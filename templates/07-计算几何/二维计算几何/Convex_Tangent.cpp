/*
凸多边形切线与极值点（Convex_Tangent.cpp）
依赖 Point.cpp、Line.cpp。

extreme(p, v) 返回使 dot(p[i], v) 最大的顶点下标。
tangent(p, a) 返回过点 a 的两条切线 {右切点, 左切点}。
右切点 i 表示多边形在射线 a -> p[i] 右侧的切点。
左切点 j 表示多边形在射线 a -> p[j] 左侧的切点。
tangent(p, l) 返回与直线 l 平行的两条切线的 {右侧切点, 左侧切点} 下标，左右按 l 的方向判断。
要求 p 为逆时针严格凸，a 在凸包外，l.a != l.b。
复杂度 O(log n)。

T = double 时注意精度问题。
*/
int extreme(vector<P> &p, P v) {
	int n = p.size();
	auto check = [&](int i) {
		return sgn(dot(p[(i + 1) % n] - p[i], v)) >= 0;
	};
	bool c0 = check(0);
	if (!c0 && check(n - 1)) {
		return 0;
	}
	auto ok = [&](int i) {
		if (i == 0) {
			return true;
		}
		bool c = check(i);
		T t = dot(p[i] - p[0], v);
		if (i == 1 && c == c0 && sgn(t) == 0) {
			return true;
		}
		return c != (c == c0 && sgn(t) <= 0);
	};
	int l = 0, r = n - 1;
	while (l < r) {
		int m = (l + r) / 2;
		if (ok(m)) {
			l = m + 1;
		} else {
			r = m;
		}
	}
	return l;
}

int tangent_one(vector<P> &p, P a, int s) {
	int n = p.size();
	auto check = [&](int i) {
		T c = cross(p[i] - a, p[(i + 1) % n] - p[i]);
		return s > 0 ? sgn(c) >= 0 : sgn(c) <= 0;
	};
	bool c0 = check(0);
	if (!c0 && check(n - 1)) {
		return 0;
	}
	auto ok = [&](int i) {
		if (i == 0) {
			return true;
		}
		bool c = check(i);
		T t = cross(p[0] - a, p[i] - p[0]);
		if (s < 0) {
			t = -t;
		}
		if (i == 1 && c == c0 && sgn(t) == 0) {
			return true;
		}
		return c != (c == c0 && sgn(t) <= 0);
	};
	int l = 0, r = n - 1;
	while (l < r) {
		int m = (l + r) / 2;
		if (ok(m)) {
			l = m + 1;
		} else {
			r = m;
		}
	}
	return l;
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
