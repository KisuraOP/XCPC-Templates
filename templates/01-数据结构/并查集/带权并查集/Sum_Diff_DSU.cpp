/*
和差并查集：维护 a[u] + a[v] = w 与 a[u] - a[v] = w，w 为整数。
变量按有理数处理，允许半整数解。

DSU d(n);

bool ok = d.add(u, v, w);
加入 a[u] + a[v] = w，返回是否与已有约束相容。

bool ok = d.sub(u, v, w);
加入 a[u] - a[v] = w，返回是否相容。

矛盾时返回 false，不加入该约束。单次操作均摊 O(alpha(n))。
*/
using i128 = __int128;
struct DSU {
	vector<int> f, siz, s;
	vector<i128> b, val;
	vector<char> fix;
	DSU(int n) : f(n + 1), siz(n + 1, 1), s(n + 1, 1), b(n + 1), val(n + 1), fix(n + 1) {
		iota(f.begin(), f.end(), 0);
	}
	int find(int x) {
		if (x == f[x]) {
			return x;
		}
		int p = f[x];
		int r = find(p);
		b[x] += s[x] * b[p];
		s[x] *= s[p];
		return f[x] = r;
	}
	bool same(int x, int y) {
		return find(x) == find(y);
	}
	bool add(int u, int v, int w) {
		return _merge(u, v, w, 1);
	}
	bool sub(int u, int v, int w) {
		return _merge(u, v, w, -1);
	}
	bool _merge(int u, int v, int w, int c) {
		int ru = find(u), rv = find(v);
		i128 t = (i128)2 * w - b[u] - (i128)c * b[v];
		if (ru == rv) {
			int d = s[u] + c * s[v];
			if (d == 0) {
				return t == 0;
			}
			i128 need = t / d;
			if (fix[ru]) {
				return val[ru] == need;
			}
			fix[ru] = 1;
			val[ru] = need;
			return true;
		}
		int x = -c * s[v] * s[u];
		i128 y = t * s[u];
		i128 z = t * c * s[v];
		if (fix[ru] && fix[rv] && val[ru] != x * val[rv] + y) {
			return false;
		}
		if (siz[ru] <= siz[rv]) {
			if (fix[ru] && !fix[rv]) {
				fix[rv] = 1;
				val[rv] = (val[ru] - y) * x;
			}
			f[ru] = rv;
			s[ru] = x;
			b[ru] = y;
			siz[rv] += siz[ru];
			fix[ru] = 0;
		} else {
			if (fix[rv] && !fix[ru]) {
				fix[ru] = 1;
				val[ru] = (val[rv] - z) * x;
			}
			f[rv] = ru;
			s[rv] = x;
			b[rv] = z;
			siz[ru] += siz[rv];
			fix[rv] = 0;
		}
		return true;
	}
};
