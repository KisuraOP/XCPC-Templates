/*
圆的反演（Circle_Inverse.cpp）
Circle_Inverse.cpp
└─ Circle.cpp：C
   ├─ Point.cpp：P（+、-、*、/）、T、eps、len、dis
   └─ Line.cpp：L、proj、dis
需 T = double。

pair<C, L> inverse(C c, L l) 返回直线 l 关于圆 c 的反演。
pair<C, L> inverse(C c, C a) 返回圆 a 关于圆 c 的反演。
返回的 L 若 a != b，则是直线，否则是圆。
*/
pair<C, L> inverse(C c, L l) {
	if (len(l.b - l.a) <= eps) {
		return {C(), L()};
	}
	if (dis(c.o, l) <= eps) {
		return {C(), l};
	}
	P u = proj(c.o, l) - c.o;
	double d = len(u);
	P p = c.o + u * (c.r * c.r / (d * d));
	return {C((c.o + p) / 2, dis(c.o, p) / 2), L()};
}

pair<C, L> inverse(C c, C a) {
	P v = a.o - c.o;
	double s = len(v);
	if (s <= eps && a.r <= eps) {
		return {C(c.o, numeric_limits<T>::max()), L()};
	}
	if (fabsl(s - a.r) <= eps) {
		P u = v / s;
		P p = c.o + u * (c.r * c.r / (2 * a.r));
		return {C(), L(p, p + P(-u.y, u.x))};
	}
	if (s <= eps) {
		return {C(c.o, c.r * c.r / a.r), L()};
	}
	double z = (s - a.r) * (s + a.r);
	return {C(c.o + v * (c.r * c.r / z), c.r * c.r * a.r / fabsl(z)), L()};
}
