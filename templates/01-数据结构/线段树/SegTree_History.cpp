/*
SegTree t(a);
a 为 1-index。

t.add(l, r, v);    区间加 v。
t.assign(l, r, v); 区间赋值为 v。

auto x = t.query(l, r);
x.mx、x.mn 为当前最大值、最小值。
x.hmx、x.hmn 为历史最大值、最小值，包含初始值。

建树时间复杂度 O(n)，单次操作时间复杂度 O(log n)。
*/
struct Node {
	int mx, mn, hmx, hmn;
};
Node operator+(Node a, Node b) {
	return {max(a.mx, b.mx), min(a.mn, b.mn), max(a.hmx, b.hmx), min(a.hmn, b.hmn)};
}

struct SegTree {
	struct Tag {
		int v = 0, hi = 0, lo = 0, mx = -inf, mn = inf;
	};
	int n;
	vector<Node> tr;
	vector<Tag> tg;
	SegTree(const vector<int> &a) : n(a.size() - 1), tr(4 * n), tg(4 * n) {
		build(1, 1, n, a);
	}

	void apply(int p, Tag t) {
		auto &x = tr[p];
		x.hmx = max({x.hmx, x.mx + t.hi, t.mx});
		x.hmn = min({x.hmn, x.mn + t.lo, t.mn});
		auto &s = tg[p];
		if (s.mx < s.mn) {
			s.hi = max(s.hi, s.v + t.hi);
			s.lo = min(s.lo, s.v + t.lo);
		} else {
			s.mx = max(s.mx, s.v + t.hi);
			s.mn = min(s.mn, s.v + t.lo);
		}
		s.mx = max(s.mx, t.mx);
		s.mn = min(s.mn, t.mn);
		if (t.mx < t.mn) {
			x.mx += t.v;
			x.mn += t.v;
			s.v += t.v;
		} else {
			x.mx = x.mn = s.v = t.v;
		}
	}
	void pushdown(int p) {
		auto &t = tg[p];
		if (t.hi || t.lo || t.mx >= t.mn) {
			apply(p << 1, t);
			apply(p << 1 | 1, t);
			t = {};
		}
	}
	void build(int p, int l, int r, const vector<int> &a) {
		if (l == r) {
			tr[p] = {a[l], a[l], a[l], a[l]};
			return;
		}
		int mid = (l + r) / 2;
		build(p << 1, l, mid, a);
		build(p << 1 | 1, mid + 1, r, a);
		tr[p] = tr[p << 1] + tr[p << 1 | 1];
	}
	void modify(int p, int l, int r, int ql, int qr, Tag t) {
		if (ql <= l && r <= qr) {
			return apply(p, t);
		}
		pushdown(p);
		int mid = (l + r) / 2;
		if (ql <= mid) {
			modify(p << 1, l, mid, ql, qr, t);
		}
		if (qr > mid) {
			modify(p << 1 | 1, mid + 1, r, ql, qr, t);
		}
		tr[p] = tr[p << 1] + tr[p << 1 | 1];
	}
	Node query(int p, int l, int r, int ql, int qr) {
		if (ql <= l && r <= qr) {
			return tr[p];
		}
		pushdown(p);
		int mid = (l + r) / 2;
		if (qr <= mid) {
			return query(p << 1, l, mid, ql, qr);
		}
		if (ql > mid) {
			return query(p << 1 | 1, mid + 1, r, ql, qr);
		}
		return query(p << 1, l, mid, ql, qr) + query(p << 1 | 1, mid + 1, r, ql, qr);
	}
	void add(int l, int r, int v) {
		modify(1, 1, n, l, r, {v, max(0LL, v), min(0LL, v)});
	}
	void assign(int l, int r, int v) {
		modify(1, 1, n, l, r, {v, 0, 0, v, v});
	}
	Node query(int l, int r) {
		return query(1, 1, n, l, r);
	}
};
