/*
倍增并查集：一次合并两段等长区间中对应位置的点。

DSU d(n);
点编号 1~n。

int c = d.merge(l1, l2, len);
合并 l1+i 与 l2+i (0 <= i < len)，返回本次新连通的点对数。
要求 1 <= l1, l2 <= n-len+1。

总时间复杂度 O((n log n + q) alpha(n))，其中 q 为 merge 的调用次数。
*/
struct DSU {
	vector<vector<int>> f;
	DSU(int n) {
		for (int k = 0; (1 << k) <= n; k++) {
			f.emplace_back(n - (1 << k) + 2, -1);
		}
	}
	int find(int x, int k = 0) {
		return f[k][x] < 0 ? x : f[k][x] = find(f[k][x], k);
	}
	int _merge(int k, int x, int y) {
		x = find(x, k);
		y = find(y, k);
		if (x == y) {
			return 0;
		}
		if (k == 0) {
			if (f[0][x] > f[0][y]) {
				swap(x, y);
			}
			f[0][x] += f[0][y];
			f[0][y] = x;
			return 1;
		}
		int h = 1 << (k - 1);
		int res = _merge(k - 1, x, y) + _merge(k - 1, x + h, y + h);
		if (f[k][x] > f[k][y]) {
			swap(x, y);
		}
		f[k][x] += f[k][y];
		f[k][y] = x;
		return res;
	}
	int merge(int l1, int l2, int len) {
		int k = __lg(len), res = _merge(k, l1, l2);
		if (len > (1 << k)) {
			res += _merge(k, l1 + len - (1 << k), l2 + len - (1 << k));
		}
		return res;
	}
};
