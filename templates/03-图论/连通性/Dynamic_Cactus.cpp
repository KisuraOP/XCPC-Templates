/*
DynamicCactus t(n);
顶点 1-index，边权非负。

t.link(x, y, w); 若加边后仍为仙人掌森林，则加边并返回 true。
t.cut(x, y, w); 删除一条指定的无向边，成功返回 true。
t.query(x, y); 返回最短路长度，不连通返回 -1。

允许重边，不允许自环。单次操作均摊时间复杂度 O(log n)。
*/
struct DynamicCactus {
	struct Node {
		int fa = 0, ch[2] = {}, sum = 0;
		bool rev = false, ring = false;
	};
	int n, tot, head = 0;
	vector<Node> t;
	vector<int> st;

	DynamicCactus(int n) : n(n), tot(n), t(4 * n + 1) {}

	int spawn(int w) {
		int x = head ? head : ++tot;
		head = t[x].fa;
		t[x] = Node{.sum = w};
		return x;
	}
	void reuse(int x) {
		t[x].fa = head;
		head = x;
	}
	bool dir(int x) {
		return t[t[x].fa].ch[1] == x;
	}
	bool root(int x) {
		int y = t[x].fa;
		return t[y].ch[0] != x && t[y].ch[1] != x;
	}
	void set(int x, int d, int y) {
		t[x].ch[d] = y;
		if (y) {
			t[y].fa = x;
		}
	}
	void up(int x) {
		auto &l = t[t[x].ch[0]], &r = t[t[x].ch[1]];
		t[x].ring = x > n || l.ring || r.ring;
		t[x].sum = x > n ? min(l.sum, r.sum) : l.sum + r.sum;
	}
	void flip(int x) {
		if (x) {
			swap(t[x].ch[0], t[x].ch[1]);
			t[x].rev ^= 1;
		}
	}
	void replace(int y, int x) {
		int z = t[y].fa;
		if (!root(y)) {
			t[z].ch[dir(y)] = x;
		}
		t[x].fa = z;
	}
	void rot(int x) {
		int y = t[x].fa, d = dir(x);
		replace(y, x);
		set(y, d, t[x].ch[d ^ 1]);
		set(x, d ^ 1, y);
		up(y);
	}
	void splay(int x, int goal = 0) {
		st.clear();
		for (int y = x; ; y = t[y].fa) {
			st.push_back(y);
			if (t[y].fa == goal || t[y].fa > n || root(y)) {
				goal = t[y].fa;
				break;
			}
		}
		for (auto y : views::reverse(st)) {
			if (t[y].rev) {
				flip(t[y].ch[0]);
				flip(t[y].ch[1]);
				t[y].rev = false;
			}
		}
		while (t[x].fa != goal) {
			int y = t[x].fa;
			if (t[y].fa != goal) {
				rot(dir(x) == dir(y) ? y : x);
			}
			rot(x);
		}
		up(x);
	}
	void retwist(int x) {
		int q = t[x].fa, g = t[q].fa;
		splay(g);
		if (t[q].fa != g) {
			splay(t[q].fa, g);
			if (dir(q)) {
				rot(t[q].fa);
			}
		}
		int y = t[q].fa, d = dir(x);
		replace(y, x);
		set(y, d, t[x].ch[d ^ 1]);
		set(y, d ^ 1, t[q].ch[d ^ 1]);
		set(q, d, t[x].ch[d]);
		set(q, d ^ 1, y);
		set(x, 0, q);
		t[x].ch[1] = 0;
		up(y);
		up(q);
		splay(x);
	}
	void access(int x) {
		int y = 0;
		for (int u = x; u; u = t[u].fa) {
			splay(u);
			if (t[u].fa > n) {
				retwist(u);
			}
			t[u].ch[1] = y;
			up(u);
			y = u;
		}
		splay(x);
	}
	int split(int x, int y) {
		access(x);
		flip(x);
		access(y);
		if (!t[x].fa) {
			return 0;
		}
		splay(x, y);
		return t[x].ch[1];
	}
	bool link(int x, int y, int w) {
		int p = split(x, y);
		if (x == y || t[p].ring) {
			return false;
		}
		if (!p) {
			set(x, 0, spawn(w));
			t[x].fa = y;
		} else {
			int q = spawn(0);
			set(q, 0, p);
			set(q, 1, spawn(w));
			set(x, 1, q);
			up(q);
		}
		up(x);
		up(y);
		return true;
	}
	bool cut(int x, int y, int w) {
		int p = split(x, y), r = 0;
		if (p <= n) {
			return false;
		}
		auto match = [&](int u) {
			return u > n && t[u].sum == w;
		};
		if (t[p].ring) {
			int d = match(t[p].ch[1]);
			if (!match(t[p].ch[d])) {
				return false;
			}
			reuse(t[p].ch[d]);
			r = t[p].ch[d ^ 1];
			if (!d) {
				flip(r);
			}
		} else {
			if (!match(p)) {
				return false;
			}
			t[y].ch[0] = t[x].fa = 0;
		}
		reuse(p);
		set(x, 1, r);
		up(x);
		up(y);
		return true;
	}
	int query(int x, int y) {
		if (x == y) {
			return 0;
		}
		int p = split(x, y);
		return p ? t[p].sum : -1;
	}
};

