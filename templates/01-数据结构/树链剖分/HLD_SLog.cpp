/*
https://www.luogu.com/article/js2d2tt3
单 log 树链剖分：路径加、路径和。
SLog h(adj, rt, a);  // 均为 1-index
h.add(x, y, v);  h.sum(x, y);
*/
struct SLog {
	int n, tim, tot;
	vector<vector<int>> adj;
	vector<int> a, fa, dep, sz, son, top, dfn, rev, rt, ed, md, tr, tag;
	SLog(vector<vector<int>> &g, int r, vector<int> &val) : n(g.size() - 1), tim(0), tot(0), adj(g), a(val), fa(n + 1), dep(n + 1), sz(n + 1), son(n + 1), top(n + 1), dfn(n + 1), rev(n + 1), rt(n + 1), ed(n + 1), md(2 * n + 5), tr(2 * n + 5), tag(2 * n + 5) {
		dfs1(r);
		dfs2(r, r);
	}
	void dfs1(int x) {
		sz[x] = 1;
		int mx = 0;
		for (auto y : adj[x]) {
			if (y == fa[x]) {
				continue;
			}
			fa[y] = x;
			dep[y] = dep[x] + 1;
			dfs1(y);
			sz[x] += sz[y];
			if (sz[y] > mx) {
				mx = sz[y];
				son[x] = y;
			}
		}
	}
	void dfs2(int x, int t) {
		top[x] = t;
		rev[dfn[x] = ++tim] = x;
		if (son[x]) {
			dfs2(son[x], t);
		} else {
			ed[t] = dfn[x];
			rt[t] = build(dfn[t], dfn[x]);
		}
		for (auto y : adj[x]) {
			if (y != fa[x] && y != son[x]) {
				dfs2(y, y);
			}
		}
	}
	int build(int l, int r) {
		int p = ++tot;
		if (l == r) {
			tr[p] = a[rev[l]];
			return p;
		}
		int s = 0, sum = 0, m;
		for (int i = l; i <= r; i++) {
			s += sz[rev[i]] - sz[son[rev[i]]];
		}
		for (m = l; m < r; m++) {
			sum += sz[rev[m]] - sz[son[rev[m]]];
			if (sum * 2 >= s) {
				break;
			}
		}
		if (m == r) {
			m--;
		}
		md[p] = m;
		int lc = build(l, m), rc = build(m + 1, r);
		tr[p] = tr[lc] + tr[rc];
		return p;
	}
	void pushdown(int p, int l, int r) {
		int m = md[p], rc = p + 2 * (m - l + 1), v = tag[p];
		if (!v) {
			return;
		}
		tr[p + 1] += v * (m - l + 1);
		tag[p + 1] += v;
		tr[rc] += v * (r - m);
		tag[rc] += v;
		tag[p] = 0;
	}
	void mdf(int p, int l, int r, int ql, int qr, int v) {
		if (ql <= l && qr >= r) {
			tr[p] += v * (r - l + 1);
			tag[p] += v;
			return;
		}
		pushdown(p, l, r);
		int m = md[p], rc = p + 2 * (m - l + 1);
		if (ql <= m) {
			mdf(p + 1, l, m, ql, qr, v);
		}
		if (qr > m) {
			mdf(rc, m + 1, r, ql, qr, v);
		}
		tr[p] = tr[p + 1] + tr[rc];
	}
	int qry(int p, int l, int r, int ql, int qr) {
		if (ql <= l && qr >= r) {
			return tr[p];
		}
		pushdown(p, l, r);
		int m = md[p], rc = p + 2 * (m - l + 1), s = 0;
		if (ql <= m) {
			s += qry(p + 1, l, m, ql, qr);
		}
		if (qr > m) {
			s += qry(rc, m + 1, r, ql, qr);
		}
		return s;
	}
	void add(int x, int y, int v) {
		while (top[x] != top[y]) {
			if (dep[top[x]] < dep[top[y]]) {
				swap(x, y);
			}
			mdf(rt[top[x]], dfn[top[x]], ed[top[x]], dfn[top[x]], dfn[x], v);
			x = fa[top[x]];
		}
		if (dfn[x] > dfn[y]) {
			swap(x, y);
		}
		mdf(rt[top[x]], dfn[top[x]], ed[top[x]], dfn[x], dfn[y], v);
	}
	int sum(int x, int y) {
		int s = 0;
		while (top[x] != top[y]) {
			if (dep[top[x]] < dep[top[y]]) {
				swap(x, y);
			}
			s += qry(rt[top[x]], dfn[top[x]], ed[top[x]], dfn[top[x]], dfn[x]);
			x = fa[top[x]];
		}
		if (dfn[x] > dfn[y]) {
			swap(x, y);
		}
		return s + qry(rt[top[x]], dfn[top[x]], ed[top[x]], dfn[x], dfn[y]);
	}
};
