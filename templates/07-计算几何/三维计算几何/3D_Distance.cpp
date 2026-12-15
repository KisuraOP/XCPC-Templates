/*
三维距离与夹角（3D_Distance.cpp）
依赖 3D_Base.cpp（其依赖 ../二维计算几何/Point.cpp）。
需 T = double。

dis(p, l) 点到直线距离。
dis(p, s) 点到平面距离。
dis(p, a, b) 点到线段距离。
dis(u, v) 两直线距离。
angle(a, b) 两向量夹角，范围 [0, pi]。
angle(u, v) 两直线夹角，范围 [0, pi / 2]。
angle(u, v) 两平面夹角，范围 [0, pi / 2]。
angle(l, s) 直线与平面夹角，范围 [0, pi / 2]。
*/
double dis(P3 p, L3 l) {
	P3 v = l.b - l.a;
	double d = len(v);
	if (d <= eps) {
		return dis(p, l.a);
	}
	return cross_len(v, p - l.a) / d;
}

double dis(P3 p, Plane s) {
	P3 n = normal(s);
	double d = len(n);
	if (d <= eps) {
		return dis(p, far_pair(s.a, s.b, s.c));
	}
	return fabsl(dot(n, p - s.a)) / d;
}

double dis(P3 p, P3 a, P3 b) {
	P3 v = b - a;
	double d = len(v);
	if (d <= eps) {
		return dis(p, a);
	}
	T t = dot(p - a, v);
	if (sgn(t) <= 0) {
		return dis(p, a);
	}
	if (sgn(t - dot(v, v)) >= 0) {
		return dis(p, b);
	}
	return cross_len(v, p - a) / d;
}

double dis(L3 u, L3 v) {
	P3 a = u.b - u.a, b = v.b - v.a;
	double la = len(a), lb = len(b);
	if (la <= eps && lb <= eps) {
		return dis(u.a, v.a);
	}
	if (la <= eps) {
		return dis(u.a, v);
	}
	if (lb <= eps) {
		return dis(v.a, u);
	}
	P3 n = cross(a, b);
	double ln = len(n);
	if (ln <= eps) {
		return dis(u.a, v);
	}
	return fabsl(dot(u.a - v.a, n)) / ln;
}

double angle(P3 a, P3 b) {
	if (dot(a, a) == 0 || dot(b, b) == 0) {
		return 0;
	}
	return atan2l(cross_len(a, b), dot(a, b));
}

double angle(L3 u, L3 v) {
	P3 a = u.b - u.a, b = v.b - v.a;
	if (is_zero(a) || is_zero(b)) {
		return 0;
	}
	return atan2l(cross_len(a, b), fabsl(dot(a, b)));
}

double angle(Plane u, Plane v) {
	P3 a = normal(u), b = normal(v);
	if (is_zero(a) || is_zero(b)) {
		return 0;
	}
	return atan2l(cross_len(a, b), fabsl(dot(a, b)));
}

double angle(L3 l, Plane s) {
	P3 a = l.b - l.a, b = normal(s);
	if (is_zero(a) || is_zero(b)) {
		return 0;
	}
	return atan2l(fabsl(dot(a, b)), cross_len(a, b));
}
