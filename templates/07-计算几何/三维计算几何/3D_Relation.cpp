/*
三维位置关系（3D_Relation.cpp）
3D_Relation.cpp
└─ 3D_Base.cpp：P3（-）、L3、Plane、is_zero、cross、det、dot、len、dis、normal、far_pair
   └─ ../二维计算几何/Point.cpp：T、eps、sgn
需 T = double。

collinear(a, b, c) 返回三点是否共线。
coplanar(a, b, c, d) 返回四点是否共面。
on_line(p, l) / on_seg(p, l) / on_plane(p, s) 返回点是否在直线、线段、平面上。
on_seg_strict(p, l) 返回点是否在线段内部。
side(s, p) 返回 p 相对平面 s 的侧，-1 法向反侧，0 在平面上，1 法向同侧。
axis(a) 返回绝对值最大的分量下标。
proj_ori(a, b, c, k) 返回去掉第 k 个坐标后的二维叉积。
in_tri(p, a, b, c) / in_tri(p, s) 返回点是否在三角形上，含边界。
in_tri_strict(p, a, b, c) / in_tri_strict(p, s) 返回点是否在三角形内部。
same_side / opposite_side 判断两点在直线或平面同侧、异侧。
parallel / perpendicular 判断线线、线面、面面是否平行、垂直。
*/
bool collinear(P3 a, P3 b, P3 c) {
	return is_zero(cross(b - a, c - a));
}

bool coplanar(P3 a, P3 b, P3 c, P3 d) {
	return sgn(det(b - a, c - a, d - a)) == 0;
}

bool on_line(P3 p, L3 l) {
	return collinear(l.a, l.b, p);
}

bool on_seg(P3 p, L3 l) {
	if (!on_line(p, l)) {
		return false;
	}
	return min(l.a.x, l.b.x) - eps <= p.x && p.x <= max(l.a.x, l.b.x) + eps
		&& min(l.a.y, l.b.y) - eps <= p.y && p.y <= max(l.a.y, l.b.y) + eps
		&& min(l.a.z, l.b.z) - eps <= p.z && p.z <= max(l.a.z, l.b.z) + eps;
}

bool on_seg_strict(P3 p, L3 l) {
	if (len(l.b - l.a) <= eps) {
		return false;
	}
	return dis(p, l.a) > eps && dis(p, l.b) > eps && on_seg(p, l);
}

bool on_plane(P3 p, Plane s) {
	return coplanar(s.a, s.b, s.c, p);
}

int side(Plane s, P3 p) {
	return sgn(det(s.b - s.a, s.c - s.a, p - s.a));
}

int axis(P3 a) {
	if (abs(a.y) > abs(a.x)) {
		return abs(a.z) > abs(a.y) ? 2 : 1;
	}
	return abs(a.z) > abs(a.x) ? 2 : 0;
}

T proj_ori(P3 a, P3 b, P3 c, int k) {
	P3 n = cross(b - a, c - a);
	if (k == 1) {
		return -n.y;
	}
	return k == 0 ? n.x : n.z;
}

bool in_tri_impl(P3 p, P3 a, P3 b, P3 c, bool strict) {
	P3 n = cross(b - a, c - a);
	if (is_zero(n)) {
		return !strict && on_seg(p, far_pair(a, b, c));
	}
	if (!coplanar(a, b, c, p)) {
		return false;
	}
	int k = axis(n), o = sgn(proj_ori(a, b, c, k));
	int x = sgn(proj_ori(a, b, p, k));
	int y = sgn(proj_ori(b, c, p, k));
	int z = sgn(proj_ori(c, a, p, k));
	return min({o * x, o * y, o * z}) >= strict;
}

bool in_tri(P3 p, P3 a, P3 b, P3 c) {
	return in_tri_impl(p, a, b, c, false);
}

bool in_tri(P3 p, Plane s) {
	return in_tri(p, s.a, s.b, s.c);
}

bool in_tri_strict(P3 p, P3 a, P3 b, P3 c) {
	return in_tri_impl(p, a, b, c, true);
}

bool in_tri_strict(P3 p, Plane s) {
	return in_tri_strict(p, s.a, s.b, s.c);
}

bool same_side(P3 p1, P3 p2, L3 l) {
	P3 v = l.b - l.a;
	P3 a = cross(v, p1 - l.a), b = cross(v, p2 - l.a);
	return !is_zero(a) && !is_zero(b) && sgn(dot(a, b)) > 0;
}

bool opposite_side(P3 p1, P3 p2, L3 l) {
	P3 v = l.b - l.a;
	P3 a = cross(v, p1 - l.a), b = cross(v, p2 - l.a);
	return !is_zero(a) && !is_zero(b) && sgn(dot(a, b)) < 0;
}

bool same_side(P3 p1, P3 p2, Plane s) {
	return side(s, p1) * side(s, p2) > 0;
}

bool opposite_side(P3 p1, P3 p2, Plane s) {
	return side(s, p1) * side(s, p2) < 0;
}

bool parallel(L3 u, L3 v) {
	return is_zero(cross(u.b - u.a, v.b - v.a));
}

bool parallel(L3 l, Plane s) {
	return sgn(dot(l.b - l.a, normal(s))) == 0;
}

bool parallel(Plane u, Plane v) {
	return is_zero(cross(normal(u), normal(v)));
}

bool perpendicular(L3 u, L3 v) {
	return sgn(dot(u.b - u.a, v.b - v.a)) == 0;
}

bool perpendicular(L3 l, Plane s) {
	return is_zero(cross(l.b - l.a, normal(s)));
}

bool perpendicular(Plane u, Plane v) {
	return sgn(dot(normal(u), normal(v))) == 0;
}
