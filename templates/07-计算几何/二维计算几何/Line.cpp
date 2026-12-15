/*
直线与线段（Line.cpp）
依赖 Point.cpp。

L l(p, q) 表示过 p、q 的有向直线，p -> q 左侧为正向半平面。
S s(p, q) 表示线段 pq。
side(l, p) 返回点在直线哪侧，-1 右侧，0 在线上，1 左侧
on_line(p, l) 返回点是否在直线 l 上
on_seg(p, s) 返回点是否在线段 s 上
on_seg_strict(p, s) 返回点是否在线段内部
seg_line(s, l) 返回线段与直线是否相交
seg_inter(s1, s2) 返回 0 不交，1 严格相交，2 端点相交，3 共线重叠
seg_inter(s1, s2, p, q) 同上，并输出交点或重叠两端，交点坐标需 T = double
parallel(l1, l2) / perpendicular(l1, l2) 判断平行、垂直
dis(p, l) / dis(p, s) / dis(s1, s2) 返回点线、点段、线段距离
line_inter(l1, l2) / proj(p, l) 返回交点和投影，需 T = double

T = double 时注意精度问题。
*/
struct L {
	P a, b;
	L(P a = P(), P b = P()) : a(a), b(b) {}
};

struct S {
	P a, b;
	S(P a = P(), P b = P()) : a(a), b(b) {}
};

int side(L l, P p) {
	return sgn(cross(l.b - l.a, p - l.a));
}

bool on_line(P p, L l) {
	return sgn(cross(l.b - l.a, p - l.a)) == 0;
}

bool on_seg(P p, S s) {
	if (sgn(cross(s.b - s.a, p - s.a)) != 0) {
		return false;
	}
	return min(s.a.x, s.b.x) - eps <= p.x && p.x <= max(s.a.x, s.b.x) + eps
		&& min(s.a.y, s.b.y) - eps <= p.y && p.y <= max(s.a.y, s.b.y) + eps;
}

bool on_seg_strict(P p, S s) {
	if (len(s.b - s.a) <= eps) {
		return false;
	}
	return dis(p, s.a) > eps && dis(p, s.b) > eps && on_seg(p, s);
}

P line_inter(L a, L b) {
	P u = a.b - a.a, v = b.b - b.a;
	T t = cross(b.a - a.a, v) / cross(u, v);
	return a.a + u * t;
}

P proj(P p, L l) {
	P v = l.b - l.a;
	T t = dot(p - l.a, v) / dot(v, v);
	return l.a + v * t;
}

bool parallel(L a, L b) {
	return sgn(cross(a.b - a.a, b.b - b.a)) == 0;
}

bool perpendicular(L a, L b) {
	return sgn(dot(a.b - a.a, b.b - b.a)) == 0;
}

bool seg_line(S s, L l) {
	return side(l, s.a) * side(l, s.b) <= 0;
}

int seg_inter(S a, S b, P &p, P &q) {
	p = q = P();
	P u = a.b - a.a, v = b.b - b.a;
	if (len(u) <= eps && len(v) <= eps) {
		if (dis(a.a, b.a) <= eps) {
			p = q = a.a;
			return 2;
		}
		return 0;
	}
	if (len(u) <= eps) {
		if (on_seg(a.a, b)) {
			p = q = a.a;
			return 2;
		}
		return 0;
	}
	if (len(v) <= eps) {
		if (on_seg(b.a, a)) {
			p = q = b.a;
			return 2;
		}
		return 0;
	}
	if (sgn(cross(u, v)) == 0) {
		if (sgn(cross(u, b.a - a.a)) != 0) {
			return 0;
		}
		vector<P> c;
		for (auto x : {a.a, a.b, b.a, b.b}) {
			if (on_seg(x, a) && on_seg(x, b)) {
				c.push_back(x);
			}
		}
		sort(c.begin(), c.end());
		vector<P> d;
		for (auto x : c) {
			if (d.empty() || dis(d.back(), x) > eps) {
				d.push_back(x);
			}
		}
		if (d.empty()) {
			return 0;
		}
		if (d.size() == 1) {
			p = q = d[0];
			return 2;
		}
		p = d.front(), q = d.back();
		return dis(p, q) <= eps ? 2 : 3;
	}
	if (on_seg(a.a, b)) {
		p = q = a.a;
		return 2;
	}
	if (on_seg(a.b, b)) {
		p = q = a.b;
		return 2;
	}
	if (on_seg(b.a, a)) {
		p = q = b.a;
		return 2;
	}
	if (on_seg(b.b, a)) {
		p = q = b.b;
		return 2;
	}
	int x1 = sgn(cross(u, b.a - a.a)), x2 = sgn(cross(u, b.b - a.a));
	int y1 = sgn(cross(v, a.a - b.a)), y2 = sgn(cross(v, a.b - b.a));
	if (x1 * x2 < 0 && y1 * y2 < 0) {
		p = q = line_inter(L(a.a, a.b), L(b.a, b.b));
		return 1;
	}
	return 0;
}

int seg_inter(S a, S b) {
	P p, q;
	return seg_inter(a, b, p, q);
}

double dis(P p, L l) {
	P v = l.b - l.a;
	double d = len(v);
	if (d <= eps) {
		return dis(p, l.a);
	}
	return fabsl(cross(v, p - l.a)) / d;
}

double dis(P p, S s) {
	P v = s.b - s.a;
	double d = len(v);
	if (d <= eps) {
		return dis(p, s.a);
	}
	T t = dot(p - s.a, v);
	if (sgn(t) <= 0) {
		return dis(p, s.a);
	}
	if (sgn(t - dot(v, v)) >= 0) {
		return dis(p, s.b);
	}
	return fabsl(cross(v, p - s.a)) / d;
}

double dis(S a, S b) {
	if (seg_inter(a, b) != 0) {
		return 0;
	}
	return min({dis(a.a, b), dis(a.b, b), dis(b.a, a), dis(b.b, a)});
}
