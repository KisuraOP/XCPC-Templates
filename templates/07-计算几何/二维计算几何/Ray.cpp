/*
射线与求交（Ray.cpp）
Ray.cpp
├─ Point.cpp：P（-）、T、cross、dis、dot、eps、len、sgn
└─ Line.cpp：L、S、dis、line_inter、on_line、on_seg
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
	return sgn(cross(v, p - r.a)) == 0 && sgn(dot(p - r.a, v)) >= 0;
}

pair<bool, P> ray_inter(Ray r, L l) {
	P v = r.b - r.a, w = l.b - l.a;
	if (len(w) <= eps) {
		return {false, P()};
	}
	if (sgn(cross(v, w)) == 0) {
		bool ok = on_line(r.a, l);
		return {ok, ok ? r.a : P()};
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
		bool ok = on_seg(r.a, s);
		return {ok, ok ? r.a : P()};
	}
	if (len(w) <= eps) {
		bool ok = on_ray(s.a, r);
		return {ok, ok ? s.a : P()};
	}
	if (sgn(cross(v, w)) == 0) {
		if (sgn(cross(v, s.a - r.a)) != 0) {
			return {false, P()};
		}
		if (on_seg(r.a, s)) {
			return {true, r.a};
		}
		if (dis(s.b, r.a) < dis(s.a, r.a)) {
			swap(s.a, s.b);
		}
		for (auto x : {s.a, s.b}) {
			if (on_ray(x, r)) {
				return {true, x};
			}
		}
		return {false, P()};
	}
	P z = line_inter(L(r.a, r.b), L(s.a, s.b));
	if (on_seg(z, s) && sgn(dot(z - r.a, v)) >= 0) {
		return {true, z};
	}
	return {false, P()};
}
