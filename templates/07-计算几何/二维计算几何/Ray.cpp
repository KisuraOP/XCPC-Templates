/*
射线与求交（Ray.cpp）
依赖 Point.cpp、Line.cpp。
需 T = double。

Ray r(a, b) 表示从 a 出发、经过 b 的射线。
on_ray(p, r) 返回点是否在射线上。
ray_inter(r, l) / ray_inter(r, s) 返回 {是否相交, 交点}。
*/
struct Ray {
	P a, b;
	Ray(P a = P(), P b = P()) : a(a), b(b) {}
};

bool on_ray(P p, Ray r) {
	P v = r.b - r.a;
	if (len(v) <= eps) {
		return dis(p, r.a) <= eps;
	}
	if (sgn(cross(v, p - r.a)) != 0) {
		return false;
	}
	return sgn(dot(p - r.a, v)) >= 0;
}

pair<bool, P> ray_inter(Ray r, L l) {
	P v = r.b - r.a, w = l.b - l.a;
	if (len(w) <= eps) {
		return {false, P()};
	}
	if (sgn(cross(v, w)) == 0) {
		if (on_line(r.a, l)) {
			return {true, r.a};
		}
		return {false, P()};
	}
	P z = line_inter(L(r.a, r.b), l);
	if (sgn(dot(z - r.a, v)) >= 0) {
		return {true, z};
	}
	return {false, P()};
}

pair<bool, P> ray_inter(Ray r, S s) {
	P v = r.b - r.a, w = s.b - s.a;
	if (len(v) <= eps) {
		if (on_seg(r.a, s)) {
			return {true, r.a};
		}
		return {false, P()};
	}
	if (len(w) <= eps) {
		if (on_ray(s.a, r)) {
			return {true, s.a};
		}
		return {false, P()};
	}
	if (sgn(cross(v, w)) == 0) {
		if (sgn(cross(v, s.a - r.a)) != 0) {
			return {false, P()};
		}
		if (on_seg(r.a, s)) {
			return {true, r.a};
		}
		P best;
		double d = numeric_limits<T>::max();
		for (auto x : {s.a, s.b}) {
			if (on_ray(x, r) && dis(x, r.a) < d) {
				d = dis(x, r.a);
				best = x;
			}
		}
		if (d < numeric_limits<T>::max()) {
			return {true, best};
		}
		return {false, P()};
	}
	P z = line_inter(L(r.a, r.b), L(s.a, s.b));
	if (on_seg(z, s) && sgn(dot(z - r.a, v)) >= 0) {
		return {true, z};
	}
	return {false, P()};
}
