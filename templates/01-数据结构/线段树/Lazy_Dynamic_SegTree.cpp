/*
SegmentTree t(n); 值域为 [1, n]，初始全 0。

t.add(x, v); 单点加 v，O(log n)。
t.add(l, r, v); 区间加 v，O(log n)，每次操作最多新增 O(log n) 个节点。
t.query(l, r); 返回区间和，O(log n)。

t.build(a);
a 为 1-index。
*/
struct Node {
	int sum = 0, tag = 0, l = 0, r = 0;
};
struct SegmentTree {
	int n, rt = 0;
	vector<Node> tr;
	SegmentTree(int n) : n(n), tr(1) {}
  
	#define ls(p) (tr[p].l)
	#define rs(p) (tr[p].r)
	#define sum(p) (tr[p].sum)
	#define tag(p) (tr[p].tag)
  
	void pushup(int p) {
		sum(p) = sum(ls(p)) + sum(rs(p));
	}
	int newNode() {
		tr.push_back({});
		return tr.size() - 1;
	}
	int build(int l, int r, const vector<int> &a) {
		int p = newNode();
		if (l == r) {
			sum(p) = a[l];
			return p;
		}
		int mid = l + r >> 1;
		ls(p) = build(l, mid, a);
		rs(p) = build(mid + 1, r, a);
		pushup(p);
		return p;
	}
	void apply(int p, int l, int r, int v) {
		sum(p) += v * (r - l + 1);
		tag(p) += v;
	}
	void pushdown(int p, int l, int r) {
		if (!tag(p)) {
			return;
		}
		int mid = l + r >> 1;
		if (!ls(p)) {
			ls(p) = newNode();
		}
		if (!rs(p)) {
			rs(p) = newNode();
		}
		apply(ls(p), l, mid, tag(p));
		apply(rs(p), mid + 1, r, tag(p));
		tag(p) = 0;
	}
	int add(int p, int l, int r, int ql, int qr, int v) {
		if (!p) {
			p = newNode();
		}
		if (ql <= l && r <= qr) {
			apply(p, l, r, v);
			return p;
		}
		pushdown(p, l, r);
		int mid = l + r >> 1;
		if (ql <= mid) {
			ls(p) = add(ls(p), l, mid, ql, qr, v);
		}
		if (qr > mid) {
			rs(p) = add(rs(p), mid + 1, r, ql, qr, v);
		}
		pushup(p);
		return p;
	}
	int query(int p, int l, int r, int ql, int qr) {
		if (!p) {
			return 0;
		}
		if (ql <= l && r <= qr) {
			return sum(p);
		}
		pushdown(p, l, r);
		int mid = l + r >> 1, s = 0;
		if (ql <= mid) {
			s += query(ls(p), l, mid, ql, qr);
		}
		if (qr > mid) {
			s += query(rs(p), mid + 1, r, ql, qr);
		}
		return s;
	}
	void build(const vector<int> &a) {
		tr.assign(1, {});
		rt = build(1, n, a);
	}
	void add(int pos, int v) {
		rt = add(rt, 1, n, pos, pos, v);
	}
	void add(int l, int r, int v) {
		rt = add(rt, 1, n, l, r, v);
	}
	int query(int l, int r) {
		return query(rt, 1, n, l, r);
	}
};
