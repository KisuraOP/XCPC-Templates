/*
圆（Circle.cpp）
依赖 Point.cpp、Line.cpp。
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
		if (fabsl(d - r) <= eps) {
			return 1;
		}
		return 2;
	}
	int rel(C c) {
		double d = dis(o, c.o);
		if (d <= eps && fabsl(r - c.r) <= eps) {
			return -1;
		}
		if (d > r + c.r + eps) {
			return 0;
		}
		if (fabsl(d - r - c.r) <= eps) {
			return 1;
		}
		if (fabsl(d - fabsl(r - c.r)) <= eps) {
			return 3;
		}
		if (d < fabsl(r - c.r) - eps) {
			return 4;
		}
		return 2;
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
	vector<P> inter(C c) {
		int t = rel(c);
		if (t == -1 || t == 0 || t == 4) {
			return {};
		}
		double d = dis(o, c.o);
		P e = (c.o - o) / d;
		double p = (r - c.r) * (r + c.r) / (2 * d);
		double x = d / 2 + p;
		if (t == 1 || t == 3) {
			return {o + e * x};
		}
		double u = d - r;
		double A = (c.r - u) * (c.r + u);
		double B = 4 * r * d - A;
		double h = sqrtl(max(0.0L, A * B)) / (2 * d);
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
		double p = (r - c.r) * (r + c.r) / (2 * d);
		double x1 = d / 2 + p;
		double x2 = d / 2 - p;
		double u = d - r;
		double A = (c.r - u) * (c.r + u);
		double B = 4 * r * d - A;
		double h = sqrtl(max(0.0L, A * B)) / (2 * d);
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
