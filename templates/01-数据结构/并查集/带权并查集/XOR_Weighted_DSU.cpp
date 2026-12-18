// ok 表示图中边权异或约束是否一致。
struct DSU {
	vector<int> f, siz;
	vector<int> g;
	int cnt, ok;
	DSU() {}
	DSU(int n) : f(n + 1), siz(n + 1, 1), g(n + 1), cnt(n), ok(1) {
		iota(f.begin(), f.end(), 0);
	}
	int find(int x) {
		if (x == f[x]) {
			return x;
		}
		int y = find(f[x]);
		g[x] ^= g[f[x]];
		return f[x] = y;
	}
	bool same(int x, int y) {
		return find(x) == find(y);
	}
	bool merge(int x, int y, int w) {
		int a = find(x), b = find(y);
		if (a == b) {
			if ((g[x] ^ g[y]) != w) {
				ok = 0;
			}
			return false;
		}
		if (siz[a] < siz[b]) {
			swap(a, b);
		}
		siz[a] += siz[b];
		f[b] = a;
		g[b] = g[x] ^ g[y] ^ w;
		cnt--;
		return true;
	}
	int size(int x) {
		return siz[find(x)];
	}
};