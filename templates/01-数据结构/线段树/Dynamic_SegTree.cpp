/*
SegmentTree t(n);

t.add(x, v); 单点加 v，均摊 O(log n)。
t.query(l, r); 返回区间和，O(log n)。

t.build(a);
a 为 1-index。
*/
struct Node {
	int sum = 0, l = 0, r = 0;
};
struct SegmentTree {
	int n, rt = 0;
	vector<Node> tr;
	SegmentTree(int n) : n(n), tr(1) {}
  
	#define ls(p) (tr[p].l)
	#define rs(p) (tr[p].r)
	#define sum(p) (tr[p].sum)
  
	void pushup(int p) {
		sum(p) = sum(ls(p)) + sum(rs(p));
	}
	int build(int l, int r, const vector<int> &a) {
		int p = tr.size();
		tr.push_back({});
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
	int add(int p, int l, int r, int pos, int val) {
		if (!p) {
			p = tr.size();
			tr.push_back({});
		}
		if (l == r) {
			sum(p) += val;
			return p;
		}
		int mid = l + r >> 1;
		if (pos <= mid) {
			ls(p) = add(ls(p), l, mid, pos, val);
		} else {
			rs(p) = add(rs(p), mid + 1, r, pos, val);
		}
		pushup(p);
		return p;
	}
	int query(int p, int l, int r, int ql, int qr) {
		if (!p || ql > r || qr < l) {
			return 0;
		}
		if (ql <= l && r <= qr) {
			return sum(p);
		}
		int mid = l + r >> 1;
		return query(ls(p), l, mid, ql, qr) + query(rs(p), mid + 1, r, ql, qr);
	}
	void build(const vector<int> &a) {
		tr.assign(1, {});
		rt = build(1, n, a);
	}
	void add(int pos, int val) {
		rt = add(rt, 1, n, pos, val);
	}
	int query(int l, int r) {
		return query(rt, 1, n, l, r);
	}
};
