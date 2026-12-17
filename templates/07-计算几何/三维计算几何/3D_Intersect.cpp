/*
三维相交与交点（3D_Intersect.cpp）
3D_Intersect.cpp
├─ 3D_Base.cpp：P3（+、-、*、/、<）、L3、Plane、is_zero、dot、cross、det、len2、len、dis、normal、far_pair
│  └─ ../二维计算几何/Point.cpp：T、eps、sgn
└─ 3D_Relation.cpp：on_seg、axis、proj_ori、in_tri
   └─ 3D_Base.cpp
      └─ ../二维计算几何/Point.cpp：T、eps、sgn
需 T = double。

line_inter(u, v) 返回两直线交点，要求共面不平行。
line_plane(l, s) 返回直线与平面交点，要求不平行。
plane_inter(u, v) 返回两平面交线，方向为单位向量。
seg_inter(u, v) 返回 0 不交，1 严格相交，2 端点相交，3 共线重叠。
seg_inter(u, v, p, q) 同上，并输出交点或重叠两端。
seg_inter_strict(u, v) 返回是否严格相交。
seg_tri(l, s) 返回线段与三角形是否相交。
seg_tri_strict(l, s) 返回线段是否严格穿过三角形。
*/
P3 line_inter(L3 u, L3 v) {
	P3 a = u.b - u.a, b = v.b - v.a;
	P3 n = cross(a, b);
	T t = dot(cross(v.a - u.a, b), n) / dot(n, n);
	return u.a + a * t;
}

P3 line_plane(L3 l, Plane s) {
	P3 n = normal(s), a = l.b - l.a;
	T t = dot(n, s.a - l.a) / dot(n, a);
	return l.a + a * t;
}

L3 plane_inter(Plane u, Plane v) {
	P3 nu = normal(u), nv = normal(v);
	P3 r = cross(nu, nv);
	T c1 = dot(nu, u.a), c2 = dot(nv, v.a);
	P3 p = (cross(nv, r) * c1 + cross(r, nu) * c2) / len2(r);
	return L3(p, p + r / len(r));
}

int seg_inter(L3 u, L3 v, P3 &p, P3 &q) {
	p = q = P3();
	P3 a = u.b - u.a, b = v.b - v.a;
	double la = len(a), lb = len(b);
	if (la <= eps && lb <= eps) {
		if (dis(u.a, v.a) <= eps) {
			p = q = u.a;
			return 2;
		}
		return 0;
	}
	if (la <= eps) {
		if (on_seg(u.a, v)) {
			p = q = u.a;
			return 2;
		}
		return 0;
	}
	if (lb <= eps) {
		if (on_seg(v.a, u)) {
			p = q = v.a;
			return 2;
		}
		return 0;
	}
	P3 n = cross(a, b);
	if (is_zero(n)) {
		if (!is_zero(cross(a, v.a - u.a))) {
			return 0;
		}
		vector<P3> c;
		for (auto x : {u.a, u.b, v.a, v.b}) {
			if (on_seg(x, u) && on_seg(x, v)) {
				c.push_back(x);
			}
		}
		sort(c.begin(), c.end());
		vector<P3> d;
		for (auto x : c) {
			if (d.empty() || dis(d.back(), x) > eps) {
				d.push_back(x);
			}
		}
		if (d.empty()) {
			return 0;
		}
		if (d.size() == 1) {
			p = q = d[0];
			return 2;
		}
		p = d.front(), q = d.back();
		return dis(p, q) <= eps ? 2 : 3;
	}
	if (sgn(det(a, b, v.a - u.a)) != 0) {
		return 0;
	}
	if (on_seg(u.a, v)) {
		p = q = u.a;
		return 2;
	}
	if (on_seg(u.b, v)) {
		p = q = u.b;
		return 2;
	}
	if (on_seg(v.a, u)) {
		p = q = v.a;
		return 2;
	}
	if (on_seg(v.b, u)) {
		p = q = v.b;
		return 2;
	}
	int k = axis(n);
	int x1 = sgn(proj_ori(u.a, u.b, v.a, k)), x2 = sgn(proj_ori(u.a, u.b, v.b, k));
	int y1 = sgn(proj_ori(v.a, v.b, u.a, k)), y2 = sgn(proj_ori(v.a, v.b, u.b, k));
	if (x1 * x2 < 0 && y1 * y2 < 0) {
		p = q = line_inter(u, v);
		return 1;
	}
	return 0;
}

int seg_inter(L3 u, L3 v) {
	P3 p, q;
	return seg_inter(u, v, p, q);
}

bool seg_inter_strict(L3 u, L3 v) {
	P3 p, q;
	return seg_inter(u, v, p, q) == 1;
}

bool seg_tri_imp(L3 l, Plane s, bool strict) {
	P3 n = normal(s);
	if (is_zero(n)) {
		return !strict && seg_inter(l, far_pair(s.a, s.b, s.c)) != 0;
	}
	T fa = det(s.b - s.a, s.c - s.a, l.a - s.a);
	T fb = det(s.b - s.a, s.c - s.a, l.b - s.a);
	int ta = sgn(fa), tb = sgn(fb);
	if (strict ? ta * tb >= 0 : ta * tb > 0) {
		return false;
	}
	if (!strict && ta == 0 && tb == 0) {
		return in_tri(l.a, s) || in_tri(l.b, s)
			|| seg_inter(l, L3(s.a, s.b)) != 0
			|| seg_inter(l, L3(s.b, s.c)) != 0
			|| seg_inter(l, L3(s.c, s.a)) != 0;
	}
	P3 d = l.b - l.a;
	auto fail = [&](P3 z, P3 x, P3 y) {
		T u = det(d, z - l.a, x - l.a), v = det(d, z - l.a, y - l.a);
		int su = sgn(u), sv = sgn(v);
		return strict ? su * sv >= 0 : su != 0 && su == sv;
	};
	return !fail(s.c, s.a, s.b) && !fail(s.a, s.b, s.c) && !fail(s.b, s.c, s.a);
}

bool seg_tri(L3 l, Plane s) {
	return seg_tri_imp(l, s, false);
}

bool seg_tri_strict(L3 l, Plane s) {
	return seg_tri_imp(l, s, true);
}
