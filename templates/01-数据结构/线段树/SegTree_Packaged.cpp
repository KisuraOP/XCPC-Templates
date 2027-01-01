template<class Info>
struct SegTree {
	int n = 1;
	vector<Info> tr;
	template<class T>
	SegTree(vector<T> &a) {
		int m = a.size() - 1;
		while (n < m) {
			n <<= 1;
		}
		tr.resize(n * 2);
		for (int i = 1; i <= m; i++) {
			tr[n + i - 1] = a[i];
		}
		for (int p = n - 1; p; p--) {
			pushup(p);
		}
	}
	void pushup(int p) {
		tr[p] = tr[p << 1] + tr[p << 1 | 1];
	}
	void modify(int x, Info v) {
		int p = n + x - 1;
		tr[p] = v;
		for (p >>= 1; p; p >>= 1) {
			pushup(p);
		}
	}
	Info query(int l, int r) {
		Info a{}, b{};
		for (l += n - 1, r += n - 1; l <= r; l >>= 1, r >>= 1) {
			if (l & 1) {
				a = a + tr[l++];
			}
			if (!(r & 1)) {
				b = tr[r--] + b;
			}
		}
		return a + b;
	}
	template<class F>
	int find(int p, int l, int r, int ql, int qr, F &pred, bool last) {
		if (l > qr || r < ql || (ql <= l && r <= qr && !pred(tr[p]))) {
			return -1;
		}
		if (l == r) {
			return l;
		}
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

struct Info {
	int sum = 0, mx = -inf;
	Info() {}
	Info(int x) : sum(x), mx(x) {}
};
Info operator+(const Info &a, const Info &b) {
	Info c;
	c.sum = a.sum + b.sum;
	c.mx = max(a.mx, b.mx);
	return c;
}