/*
圆的切线（Circle_Tangent.cpp）
Circle_Tangent.cpp
└─ Circle.cpp：C（in、rel）
   ├─ Point.cpp：P（+、-、*、/）、T、eps、len、dis
   └─ Line.cpp：L
需 T = double。

tangent(C c, P p) 返回过点 p 作圆 c 的切线。
tangent(C a, C b) 返回两圆公切线。
*/
vector<L> tangent(C c, P p) {
	if (c.r <= eps) {
		if (dis(p, c.o) <= eps) {
			return {};
		}
		P u = (p - c.o) / len(p - c.o);
		return {L(p, p + u)};
	}
	int t = c.in(p);
	if (t == 1) {
		return {};
	}
	if (t == -1) {
		P v = p - c.o;
		P u = v / len(v);
		return {L(p, p + P(-u.y, u.x))};
	}
	double d = dis(p, c.o);
	P e = (p - c.o) / d;
	P n(-e.y, e.x);
	double h = c.r / d;
	double k = sqrtl(max(0.0L, (1 - h) * (1 + h)));
	P a = c.o + (e * h + n * k) * c.r;
	P b = c.o + (e * h - n * k) * c.r;
	return {L(p, a), L(p, b)};
}

vector<L> tangent(C a, C b) {
	if (a.r <= eps && b.r <= eps) {
		T d = dis(a.o, b.o);
		if (d <= eps) {
			return {};
		}
		return {L(a.o, a.o + (b.o - a.o) / d)};
	}
	if (a.r <= eps || b.r <= eps) {
		return a.r <= eps ? tangent(b, a.o) : tangent(a, b.o);
	}
	int t = a.rel(b);
	if (t == -1 || t == 4) {
		return {};
	}
	double d = dis(a.o, b.o);
	P e = (b.o - a.o) / d;
	P n0(-e.y, e.x);
	vector<L> ls;
	auto add = [&](double k) {
		k = clamp(k, -1.L, 1.L);
		double h = sqrtl(max(0.0L, (1 - k) * (1 + k)));
		for (auto z : {-1, 1}) {
			P n = e * k + n0 * (h * z);
			P p = a.o + n * a.r;
			ls.push_back(L(p, p + P(-n.y, n.x)));
		}
	};
	auto contact = [&](T sa, T sb) {
		P p = (a.o + e * (a.r * sa) + b.o + e * (b.r * sb)) / 2;
		ls.push_back(L(p, p + P(-e.y, e.x)));
	};
	if (t != 3) {
		add((a.r - b.r) / d);
	}
	if (t == 0) {
		add((a.r + b.r) / d);
	} else if (t == 1) {
		contact(1, -1);
	} else if (t == 3) {
		T s = a.r >= b.r ? 1 : -1;
		contact(s, s);
	}
	return ls;
}
