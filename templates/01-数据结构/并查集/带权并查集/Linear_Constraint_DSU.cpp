/*
线性约束并查集：维护 a[u] - k * a[v] = w (mod p)，p 为素数，k、w 为整数。
k 在模 p 下为 0 时，约束只与 a[u] 有关，不会合并 u、v。

DSU d(n, p);

bool ok = d.merge(u, v, k, w);
加入约束，返回是否与已有约束相容。矛盾时返回 false，不加入该约束。

单次操作均摊 O(alpha(n) + log p)。
*/
using i128 = __int128;
int norm(int x, int mod) {
	return (x %= mod) < 0 ? x + mod : x;
}
int add(int a, int b, int mod) {
	return a >= mod - b ? a - (mod - b) : a + b;
}
int sub(int a, int b, int mod) {
	return a >= b ? a - b : a - b + mod;
}
int mul(int a, int b, int mod) {
	return (i128)a * b % mod;
}
int qpow(int k, int n, int p) {
	int s = 1;
	for ( ; n; n >>= 1, k = mul(k, k, p)) {
		if (n & 1) {
			s = mul(s, k, p);
		}
	}
	return s;
}
int inv(int a, int mod) {
	return qpow(a, mod - 2, mod);
}
struct DSU {
	vector<int> f, siz, g, b, val;
	vector<char> fix;
	int mod;
	DSU(int n, int p) : f(n + 1), siz(n + 1, 1), g(n + 1, 1), b(n + 1), val(n + 1), fix(n + 1), mod(p) {
		iota(f.begin(), f.end(), 0);
	}
	int find(int x) {
		if (x == f[x]) {
			return x;
		}
		int q = f[x];
		int r = find(q);
		int og = g[x];
		g[x] = mul(og, g[q], mod);
		b[x] = add(mul(og, b[q], mod), b[x], mod);
		return f[x] = r;
	}
	bool same(int x, int y) {
		return find(x) == find(y);
	}
	bool merge(int u, int v, int k, int w) {
		k = norm(k, mod);
		w = norm(w, mod);
		int ru = find(u), rv = find(v);
		int gu = g[u], gv = g[v], bu = b[u], bv = b[v];
		int t = add(sub(w, bu, mod), mul(k, bv, mod), mod);
		if (ru == rv) {
			int d = sub(gu, mul(k, gv, mod), mod);
			if (d == 0) {
				return t == 0;
			}
			int need = mul(t, inv(d, mod), mod);
			if (fix[ru]) {
				return val[ru] == need;
			}
			fix[ru] = 1;
			val[ru] = need;
			return true;
		}
		if (k == 0) {
			int need = mul(t, inv(gu, mod), mod);
			if (fix[ru]) {
				return val[ru] == need;
			}
			fix[ru] = 1;
			val[ru] = need;
			return true;
		}
		if (fix[ru] != fix[rv] ? fix[rv] : siz[ru] <= siz[rv]) {
			int ig = inv(gu, mod);
			int x = mul(mul(k, gv, mod), ig, mod);
			int y = mul(t, ig, mod);
			if (fix[ru] && fix[rv] && val[ru] != add(mul(x, val[rv], mod), y, mod)) {
				return false;
			}
			f[ru] = rv;
			g[ru] = x;
			b[ru] = y;
			siz[rv] += siz[ru];
			fix[ru] = 0;
		} else {
			int ik = inv(mul(k, gv, mod), mod);
			int x = mul(gu, ik, mod);
			int y = sub(0, mul(t, ik, mod), mod);
			if (fix[ru] && fix[rv] && val[rv] != add(mul(x, val[ru], mod), y, mod)) {
				return false;
			}
			f[rv] = ru;
			g[rv] = x;
			b[rv] = y;
			siz[ru] += siz[rv];
			fix[rv] = 0;
		}
		return true;
	}
};
