/*
点与向量（Point.cpp）
无依赖。

T 是坐标类型，默认 long long，改成 double 时注意精度问题。

dot(a, b) 点积
cross(a, b) 叉积
len2(a) 长度平方
len(a) 长度
dis2(a, b) 距离平方
dis(a, b) 距离
ang(a, b) 向量夹角
rot(a, rad) / rot(a, c, s) 逆时针旋转，需 T = double
toleft(a, b) cross 的符号
half(a) / ang_cmp(a, b) 用于极角排序
*/
using T = long long;
// using T = double;
const T eps = 1e-9;   // T=long long 时为 0
constexpr double pi = 3.141592653589793238462643383279502884L;

int sgn(T x) {
	return (x > eps) - (x < -eps);
}

struct P {
	T x, y;
	P(T x = 0, T y = 0) : x(x), y(y) {}
	friend P operator + (P a, P b) {
		return P(a.x + b.x, a.y + b.y);
	}
	friend P operator - (P a, P b) {
		return P(a.x - b.x, a.y - b.y);
	}
	friend P operator - (P a) {
		return P(-a.x, -a.y);
	}
	friend P operator * (P a, T k) {
		return P(a.x * k, a.y * k);
	}
	friend P operator * (T k, P a) {
		return P(a.x * k, a.y * k);
	}
	friend P operator / (P a, T k) {
		return P(a.x / k, a.y / k);
	}
	friend bool operator == (P a, P b) {
		return a.x == b.x && a.y == b.y;
	}
	friend bool operator != (P a, P b) {
		return !(a == b);
	}
	friend bool operator < (P a, P b) {
		return a.x != b.x ? a.x < b.x : a.y < b.y;
	}
	void read() {
		cin >> x >> y;
	}
};

T dot(P a, P b) {
	return a.x * b.x + a.y * b.y;
}

T cross(P a, P b) {
	return a.x * b.y - a.y * b.x;
}

T len2(P a) {
	return dot(a, a);
}

double len(P a) {
	return sqrtl(len2(a));
}

T dis2(P a, P b) {
	return len2(a - b);
}

double dis(P a, P b) {
	return sqrtl(dis2(a, b));
}

double ang(P a, P b) {
	if (len2(a) == 0 || len2(b) == 0) {
		return 0;
	}
	return atan2l(fabsl(cross(a, b)), dot(a, b));
}

P rot(P a, double c, double s) {
	return P(a.x * c - a.y * s, a.x * s + a.y * c);
}

P rot(P a, double rad) {
	return rot(a, cosl(rad), sinl(rad));
}

int toleft(P a, P b) {
	return sgn(cross(a, b));
}

int half(P a) {
	return a.y > 0 || (a.y == 0 && a.x > 0) ? 0 : 1;
}

bool ang_cmp(P a, P b) {
	int ha = half(a), hb = half(b);
	if (ha != hb) {
		return ha < hb;
	}
	T c = cross(a, b);
	if (c != 0) {
		return c > 0;
	}
	return len2(a) < len2(b);
}
