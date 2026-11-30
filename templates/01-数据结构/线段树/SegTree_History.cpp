/*
SegTree t(a);  a 为 1-indexed。

t.add(l, r, v);    区间加 v。
t.assign(l, r, v); 区间赋值 v。
t.query(l, r);     返回 {mx, mn, hmx, hmn}。
t.get_max(l, r);  当前最大值。
t.get_min(l, r);  当前最小值。
t.get_hmax(l, r); 历史最大值。
t.get_hmin(l, r); 历史最小值。

单次操作 O(log n)。
*/

// f(x) = max(x + a, b)
struct MaxF {
	int a = 0, b = -inf;
};
int add_low(int x, int y) {
	return x == -inf || y == -inf ? -inf : x + y;
}
MaxF operator*(MaxF g, MaxF f) {
	return {add_low(f.a, g.a), max(add_low(f.b, g.a), g.b)};
}
MaxF operator+(MaxF x, MaxF y) {
	return {max(x.a, y.a), max(x.b, y.b)};
}

// f(x) = min(x + a, b)
struct MinF {
	int a = 0, b = inf;
};
int add_high(int x, int y) {
	return x == inf || y == inf ? inf : x + y;
}
MinF operator+(MinF x, MinF y) {
	return {min(x.a, y.a), min(x.b, y.b)};
}

struct Tag {
	MaxF cur, hmax;
	MinF hmin;
};

Tag operator*(Tag g, Tag f) {
	Tag w;
	w.cur = g.cur * f.cur;
	w.hmax = f.hmax + (g.hmax * f.cur);
	MinF t;
	if (f.cur.b == -inf) {
		t.a = add_high(f.cur.a, g.hmin.a);
		t.b = g.hmin.b;
	} else {
		t.a = inf;
		t.b = min(add_high(f.cur.b, g.hmin.a), g.hmin.b);
	}
	w.hmin = f.hmin + t;
	return w;
}

struct Node {
	int mx, mn, hmx, hmn;
};
struct SegTree {
	int n;
	vector<Node> tr;
	vector<Tag> tg;
	SegTree(const vector<int> &a) :
		n(a.size() - 1), tr(4 * n + 5), tg(4 * n + 5) {
		build(1, 1, n, a);
	}
  
	#define ls (p << 1)
	#define rs (p << 1 | 1)
	#define mid (l + r >> 1)
  
	void pushup(int p) {
		tr[p] = {max(tr[ls].mx, tr[rs].mx), min(tr[ls].mn, tr[rs].mn),
		         max(tr[ls].hmx, tr[rs].hmx), min(tr[ls].hmn, tr[rs].hmn)};
	}
	void apply(int p, const Tag &t) {
		Node &u = tr[p];
		u.hmx = max(u.hmx, t.hmax.b);
		u.hmn = min(u.hmn, t.hmin.b);
		if (t.hmax.a != -inf) {
			u.hmx = max(u.hmx, u.mx + t.hmax.a);
		}
		if (t.hmin.a != inf) {
			u.hmn = min(u.hmn, u.mn + t.hmin.a);
		}
		if (t.cur.a == -inf) {
			u.mx = u.mn = t.cur.b;
		} else {
			u.mx += t.cur.a;
			u.mn += t.cur.a;
		}
		tg[p] = t * tg[p];
	}
	void pushdown(int p) {
		Tag &t = tg[p];
		if (t.cur.a == 0 && t.cur.b == -inf && t.hmax.a == 0 && t.hmax.b == -inf
			&& t.hmin.a == 0 && t.hmin.b == inf) {
			return;
		}
		apply(ls, t);
		apply(rs, t);
		t = Tag();
	}
	void build(int p, int l, int r, const vector<int> &a) {
		if (l == r) {
			tr[p] = {a[l], a[l], a[l], a[l]};
			return;
		}
		build(ls, l, mid, a);
		build(rs, mid + 1, r, a);
		pushup(p);
	}
	void modify(int p, int l, int r, int ql, int qr, const Tag &t) {
		if (ql <= l && r <= qr) {
			apply(p, t);
			return;
		}
		pushdown(p);
		if (ql <= mid) {
			modify(ls, l, mid, ql, qr, t);
		}
		if (qr > mid) {
			modify(rs, mid + 1, r, ql, qr, t);
		}
		pushup(p);
	}
	Node query(int p, int l, int r, int ql, int qr) {
		if (ql <= l && r <= qr) {
			return tr[p];
		}
		pushdown(p);
		if (qr <= mid) {
			return query(ls, l, mid, ql, qr);
		}
		if (ql > mid) {
			return query(rs, mid + 1, r, ql, qr);
		}
		Node x = query(ls, l, mid, ql, qr);
		Node y = query(rs, mid + 1, r, ql, qr);
		return {max(x.mx, y.mx), min(x.mn, y.mn),
		        max(x.hmx, y.hmx), min(x.hmn, y.hmn)};
	}
	void add(int l, int r, int v) {
		Tag t;
		t.cur.a = v;
		t.hmax.a = max(0LL, v);
		t.hmin.a = min(0LL, v);
		modify(1, 1, n, l, r, t);
	}
	void assign(int l, int r, int v) {
		Tag t;
		t.cur = {-inf, v};
		t.hmax = {-inf, v};
		t.hmin = {inf, v};
		modify(1, 1, n, l, r, t);
	}
	Node query(int l, int r) {
		return query(1, 1, n, l, r);
	}
	int get_max(int l, int r) {
		return query(l, r).mx;
	}
	int get_min(int l, int r) {
		return query(l, r).mn;
	}
	int get_hmax(int l, int r) {
		return query(l, r).hmx;
	}
	int get_hmin(int l, int r) {
		return query(l, r).hmn;
	}
	#undef ls
	#undef rs
	#undef mid
};
