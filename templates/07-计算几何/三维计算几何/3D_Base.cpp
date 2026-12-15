/*
三维基础与向量（3D_Base.cpp）
依赖 ../二维计算几何/Point.cpp。
需 T = double。

P3 a(x, y, z) 表示点或向量。
L3 l(a, b) 表示过 a、b 的直线或线段。
Plane s(a, b, c) 表示过三点的平面。
is_zero(a) 返回向量是否为零向量。
dot(a, b) 点积。
cross(a, b) 叉积。
cross_len(a, b) 返回 |a x b|。
det(a, b, c) 混合积。
len2(a) / len(a) 模长平方、模长。
dis(a, b) 两点距离。
normal(s) 平面法向量。
far_pair(a, b, c) 返回三点中距离最远的一对。
tri_area(a, b, c) 三角形面积。
tetra_vol(a, b, c, d) 四面体体积。
*/
struct P3 {
	T x, y, z;
	P3(T x = 0, T y = 0, T z = 0) : x(x), y(y), z(z) {}
	friend P3 operator + (P3 a, P3 b) {
		return P3(a.x + b.x, a.y + b.y, a.z + b.z);
	}
	friend P3 operator - (P3 a, P3 b) {
		return P3(a.x - b.x, a.y - b.y, a.z - b.z);
	}
	friend P3 operator - (P3 a) {
		return P3(-a.x, -a.y, -a.z);
	}
	friend P3 operator * (P3 a, T k) {
		return P3(a.x * k, a.y * k, a.z * k);
	}
	friend P3 operator * (T k, P3 a) {
		return P3(a.x * k, a.y * k, a.z * k);
	}
	friend P3 operator / (P3 a, T k) {
		return P3(a.x / k, a.y / k, a.z / k);
	}
	friend bool operator == (P3 a, P3 b) {
		return a.x == b.x && a.y == b.y && a.z == b.z;
	}
	friend bool operator != (P3 a, P3 b) {
		return !(a == b);
	}
	friend bool operator < (P3 a, P3 b) {
		return a.x != b.x ? a.x < b.x : (a.y != b.y ? a.y < b.y : a.z < b.z);
	}
};

struct L3 {
	P3 a, b;
	L3(P3 a = P3(), P3 b = P3()) : a(a), b(b) {}
};

struct Plane {
	P3 a, b, c;
	Plane(P3 a = P3(), P3 b = P3(), P3 c = P3()) : a(a), b(b), c(c) {}
};

bool is_zero(P3 a) {
	return sgn(a.x) == 0 && sgn(a.y) == 0 && sgn(a.z) == 0;
}

T dot(P3 a, P3 b) {
	return a.x * b.x + a.y * b.y + a.z * b.z;
}

P3 cross(P3 a, P3 b) {
	return P3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

T det(P3 a, P3 b, P3 c) {
	return a.x * (b.y * c.z - b.z * c.y)
		- a.y * (b.x * c.z - b.z * c.x)
		+ a.z * (b.x * c.y - b.y * c.x);
}

T len2(P3 a) {
	return dot(a, a);
}

double len(P3 a) {
	return sqrtl(len2(a));
}

double dis(P3 a, P3 b) {
	return sqrtl(len2(a - b));
}

double cross_len(P3 a, P3 b) {
	return len(cross(a, b));
}

P3 normal(Plane s) {
	return cross(s.b - s.a, s.c - s.a);
}

L3 far_pair(P3 a, P3 b, P3 c) {
	T ab = len2(a - b), bc = len2(b - c), ca = len2(c - a);
	if (ab >= bc && ab >= ca) {
		return L3(a, b);
	}
	if (bc >= ca) {
		return L3(b, c);
	}
	return L3(c, a);
}

double tri_area(P3 a, P3 b, P3 c) {
	return cross_len(b - a, c - a) / 2;
}

double tetra_vol(P3 a, P3 b, P3 c, P3 d) {
	return fabsl(det(b - a, c - a, d - a)) / 6;
}
