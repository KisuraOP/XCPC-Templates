/*
圆（Circle.cpp）
Circle.cpp
├─ Point.cpp：P（+、-、*、/）、T、eps、pi、dis、len
└─ Line.cpp：L、dis、proj
需 T = double。

area() / perim() 返回面积和周长。
in(p) 返回 -1 圆上，0 圆外，1 圆内。
rel(l) 返回 0 相离，1 相切，2 相交。
rel(c) 返回 -1 相同，0 相离，1 外切，2 相交，3 内切，4 内含。
inter(l) 返回直线与圆的交点。
inter(c) 返回两圆交点。
inter_area(c) 返回两圆交面积。
*/
struct C {
	P o;
	T r;
	C(P o = P(), T r = 0) : o(o), r(r) {}
	double area() {
		return pi * r * r;
	}
	double perim() {
		return 2 * pi * r;
	}
	int in(P p) {
		double d = dis(o, p);
		if (fabsl(d - r) <= eps) {
			return -1;
		}
		return d < r ? 1 : 0;
	}
	int rel(L l) {
		if (len(l.b - l.a) <= eps) {
			return 0;
		}
		double d = dis(o, l);
		if (d > r + eps) {
			return 0;
		}
		return fabsl(d - r) <= eps ? 1 : 2;
	}
	int rel(C c) {
		double d = dis(o, c.o), w = fabsl(r - c.r);
		if (d <= eps && w <= eps) {
			return -1;
		}
		if (d > r + c.r + eps) {
			return 0;
		}
		if (fabsl(d - r - c.r) <= eps) {
			return 1;
		}
		if (fabsl(d - w) <= eps) {
			return 3;
		}
		return d < w - eps ? 4 : 2;
	}
	vector<P> inter(L l) {
		int t = rel(l);
		if (t == 0) {
			return {};
		}
		P u = (l.b - l.a) / len(l.b - l.a);
		P p = proj(o, l);
		if (t == 1) {
			return {p};
		}
		double d = dis(o, l);
		double h = sqrtl(max(0.0L, (r - d) * (r + d)));
		return {p - u * h, p + u * h};
	}
	pair<T, T> chord(C c, T d) {
		T u = d - r;
		T a = (c.r - u) * (c.r + u);
		T h = sqrtl(max(0.L, a * (4 * r * d - a))) / (2 * d);
		return {(r - c.r) * (r + c.r) / (2 * d), h};
	}
	vector<P> inter(C c) {
		int t = rel(c);
		if (t == -1 || t == 0 || t == 4) {
			return {};
		}
		double d = dis(o, c.o);
		P e = (c.o - o) / d;
		auto [p, h] = chord(c, d);
		double x = d / 2 + p;
		if (t == 1 || t == 3) {
			return {o + e * x};
		}
		P q(-e.y * h, e.x * h);
		return {o + e * x - q, o + e * x + q};
	}
	double inter_area(C c) {
		int t = rel(c);
		if (t == -1 || t == 3 || t == 4) {
			return min(area(), c.area());
		}
		if (t == 0 || t == 1) {
			return 0;
		}
		double d = dis(o, c.o);
		auto [p, h] = chord(c, d);
		double x1 = d / 2 + p;
		double x2 = d / 2 - p;
		auto seg = [](double a) {
			if (a < 0.01L) {
				double z = a * a;
				return a * z * (2.0L / 3 - z * (2.0L / 15 - z * 4.0L / 315));
			}
			return a - sinl(a) * cosl(a);
		};
		return r * r * seg(atan2l(h, x1)) + c.r * c.r * seg(atan2l(h, x2));
	}
};
