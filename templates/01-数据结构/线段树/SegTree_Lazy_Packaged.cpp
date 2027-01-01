template<class Info, class Tag>
struct LazySegTree {
	int n = 1;
	vector<Info> tr;
	vector<Tag> tag;
	LazySegTree(vector<Info> &a) {
		int m = a.size() - 1;
		while (n < m) {
			n <<= 1;
		}
		tr.resize(n * 2);
		tag.resize(n);
		copy(a.begin() + 1, a.end(), tr.begin() + n);
		for (int p = n - 1; p; p--) {
			pushup(p);
		}
	}
	void pushup(int p) {
		tr[p] = tr[p << 1] + tr[p << 1 | 1];
	}
	void apply(int p, Tag v) {
		tr[p].apply(v);
		if (p < n) {
			tag[p].apply(v);
		}
	}
	void pushdown(int p) {
		apply(p << 1, tag[p]);
		apply(p << 1 | 1, tag[p]);
		tag[p] = Tag();
	}
	void modify(int x, Info v) {
		int p = n + x - 1;
		for (int i = __lg(n); i; i--) {
			pushdown(p >> i);
		}
		tr[p] = v;
		for (p >>= 1; p; p >>= 1) {
			pushup(p);
		}
	}
	void modify(int p, int l, int r, int ql, int qr, Tag v) {
		if (l > qr || r < ql) {
			return;
		}
		if (ql <= l && r <= qr) {
			apply(p, v);
			return;
		}
		pushdown(p);
		int mid = (l + r) >> 1;
		modify(p << 1, l, mid, ql, qr, v);
		modify(p << 1 | 1, mid + 1, r, ql, qr, v);
		pushup(p);
	}
	void modify(int l, int r, Tag v) {
		modify(1, 1, n, l, r, v);
	}
	Info query(int p, int l, int r, int ql, int qr) {
		if (ql <= l && r <= qr) {
			return tr[p];
		}
		pushdown(p);
		int mid = (l + r) >> 1;
		if (qr <= mid) {
			return query(p << 1, l, mid, ql, qr);
		}
		if (ql > mid) {
			return query(p << 1 | 1, mid + 1, r, ql, qr);
		}
		return query(p << 1, l, mid, ql, qr) + query(p << 1 | 1, mid + 1, r, ql, qr);
	}
	Info query(int l, int r) {
		return query(1, 1, n, l, r);
	}
	template<class F>
	int find(int p, int l, int r, int ql, int qr, F &pred, bool last) {
		if (l > qr || r < ql || (ql <= l && r <= qr && !pred(tr[p]))) {
			return -1;
		}
		if (l == r) {
			return l;
		}
		pushdown(p);
		int mid = (l + r) >> 1;
		auto go = [&](bool dir) {
			if (dir) {
				return find(p << 1 | 1, mid + 1, r, ql, qr, pred, last);
			}
			return find(p << 1, l, mid, ql, qr, pred, last);
		};
		int x = go(last);
		return x == -1 ? go(!last) : x;
	}
	template<class F>
	int findFirst(int l, int r, F &&pred) {
		return find(1, 1, n, l, r, pred, false);
	}
	template<class F>
	int findLast(int l, int r, F &&pred) {
		return find(1, 1, n, l, r, pred, true);
	}
};

struct Tag {
	int mul = 1, add = 0;
	void apply(Tag t) {
		mul *= t.mul;
		add = add * t.mul + t.add;
	}
};
struct Info {
	int sum = 0, len = 1;
	void apply(Tag t) {
		sum = sum * t.mul + len * t.add;
	}
};
Info operator+(const Info &a, const Info &b) {
	return {a.sum + b.sum, a.len + b.len};
}