/*
SegTree t(a);
a 为 1-index。

t.add(l, r, v);   区间加 v。
t.chmin(l, r, v); 将区间内每个数与 v 取较小值。
t.chmax(l, r, v); 将区间内每个数与 v 取较大值。

auto x = t.query(l, r);
x.sum、x.mx、x.mn 分别为区间和、最大值、最小值。

建树后执行 m 次操作，总时间复杂度 O((n + m) log^2 n)。
*/
struct SegTree {
	struct Node {
		int len, sum, mx, mn, sx, sn, cx, cn, add = 0;

		void set(int v) {
			*this = {len, len * v, v, v, -inf, inf, len, len};
		}
		void apply(int v, int lo, int hi) {
			if (!v && mn >= lo && mx <= hi) {
				return;
			}
			if (mx == mn || lo == hi || mx + v <= lo || mn + v >= hi) {
				return set(clamp(mn + v, lo, hi));
			}
			sum += len * v;
			add += v;
			mx += v;
			mn += v;
			sx += v;
			sn += v;
			if (mx > hi) {
				sum += (hi - mx) * cx;
				if (sn == mx) {
					sn = hi;
				}
				mx = hi;
			}
			if (mn < lo) {
				sum += (lo - mn) * cn;
				if (sx == mn) {
					sx = lo;
				}
				mn = lo;
			}
		}
	};
	int n;
	vector<Node> tr;
	SegTree(vector<int> &a) : n(a.size() - 1), tr(4 * n) {
		build(1, 1, n, a);
	}

	void pushup(int p) {
		auto &x = tr[p], &a = tr[p << 1], &b = tr[p << 1 | 1];
		x.sum = a.sum + b.sum;
		x.mx = max(a.mx, b.mx);
		x.mn = min(a.mn, b.mn);
		x.sx = max(a.mx == x.mx ? a.sx : a.mx, b.mx == x.mx ? b.sx : b.mx);
		x.sn = min(a.mn == x.mn ? a.sn : a.mn, b.mn == x.mn ? b.sn : b.mn);
		x.cx = (a.mx == x.mx ? a.cx : 0) + (b.mx == x.mx ? b.cx : 0);
		x.cn = (a.mn == x.mn ? a.cn : 0) + (b.mn == x.mn ? b.cn : 0);
	}
	void pushdown(int p) {
		auto &x = tr[p];
		for (auto i : {p << 1, p << 1 | 1}) {
			tr[i].apply(x.add, x.mn, x.mx);
		}
		x.add = 0;
	}
	void build(int p, int l, int r, vector<int> &a) {
		tr[p].len = r - l + 1;
		if (l == r) {
			return tr[p].set(a[l]);
		}
		int mid = (l + r) / 2;
		build(p << 1, l, mid, a);
		build(p << 1 | 1, mid + 1, r, a);
		pushup(p);
	}
	void modify(int p, int l, int r, int ql, int qr, int v, int lo, int hi) {
		auto &x = tr[p];
		if (!v && lo <= x.mn && x.mx <= hi) {
			return;
		}
		if (ql <= l && r <= qr && (x.mx <= lo || x.mn >= hi || (x.sx < hi && x.sn > lo))) {
			return x.apply(v, lo, hi);
		}
		pushdown(p);
		int mid = (l + r) / 2;
		if (ql <= mid) {
			modify(p << 1, l, mid, ql, qr, v, lo, hi);
		}
		if (qr > mid) {
			modify(p << 1 | 1, mid + 1, r, ql, qr, v, lo, hi);
		}
		pushup(p);
	}
	struct Info {
		int sum, mx, mn;
	};
	Info query(int p, int l, int r, int ql, int qr) {
		if (ql <= l && r <= qr) {
			auto &x = tr[p];
			return {x.sum, x.mx, x.mn};
		}
		pushdown(p);
		int mid = (l + r) / 2;
		if (qr <= mid) {
			return query(p << 1, l, mid, ql, qr);
		}
		if (ql > mid) {
			return query(p << 1 | 1, mid + 1, r, ql, qr);
		}
		auto a = query(p << 1, l, mid, ql, qr);
		auto b = query(p << 1 | 1, mid + 1, r, ql, qr);
		return {a.sum + b.sum, max(a.mx, b.mx), min(a.mn, b.mn)};
	}
	void add(int l, int r, int v) {
		modify(1, 1, n, l, r, v, -inf, inf);
	}
	void chmin(int l, int r, int v) {
		modify(1, 1, n, l, r, 0, -inf, v);
	}
	void chmax(int l, int r, int v) {
		modify(1, 1, n, l, r, 0, v, inf);
	}
	Info query(int l, int r) {
		return query(1, 1, n, l, r);
	}
};