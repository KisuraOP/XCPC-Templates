/*
带权并查集：维护若干形如 (a[u] - a[v]) % m = w 的约束，w 可为任意整数。

DSU d(n, m);
模 m 意义，m = 0 时为精确整数差。

bool ok = d.merge(u, v, w);
加入约束，返回是否与已有约束相容。矛盾时返回 false，且不修改结构。

int x = d.val(u);
返回根取 0 时的 a[u]。
所有 merge 均返回 true 时，val(1..n) 是一组合法赋值。

int res = d.diff(u, v);
要求 u, v 连通，返回 a[u] - a[v]。模 m 时返回 [0, m) 内的余数。

d[x] 为 x 与父节点的差，find 后为 x 与根的差。
单次操作时间复杂度 O(alpha(n))。
*/
struct DSU {
	vector<int> f, siz, d;
	int mod;
	DSU(int n, int m = 0) : f(n + 1), siz(n + 1, 1), d(n + 1), mod(m) {
		iota(f.begin(), f.end(), 0);
	}
	int norm(int x) {
		return mod ? (x % mod + mod) % mod : x;
	}
	int find(int x) {
		if (x == f[x]) {
			return x;
		}
		int y = find(f[x]);
		d[x] = norm(d[x] + d[f[x]]);
		return f[x] = y;
	}
	bool same(int x, int y) {
		return find(x) == find(y);
	}
	bool merge(int x, int y, int w) {
		w = norm(w);
		int fx = find(x), fy = find(y);
		if (fx == fy) {
			return norm(d[x] - d[y] - w) == 0;
		}
		if (siz[fx] < siz[fy]) {
			swap(fx, fy);
			swap(x, y);
			w = norm(-w);
		}
		f[fy] = fx;
		d[fy] = norm(d[x] - d[y] - w);
		siz[fx] += siz[fy];
		return true;
	}
	int val(int x) {
		return find(x), d[x];
	}
	int diff(int x, int y) {
		return norm(val(x) - val(y));
	}
};
