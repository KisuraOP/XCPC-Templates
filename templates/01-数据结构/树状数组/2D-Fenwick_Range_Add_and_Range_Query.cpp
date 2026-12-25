/*
Fenwick fen(n, m);

fen.add(x1, y1, x2, y2, v);
给左上角 (x1, y1) 右下角 (x2, y2) 围成的矩形 +v。

int res = fen.sum(x1, y1, x2, y2);
返回矩形 [x1, x2] × [y1, y2] 内的元素和。
*/

struct Fenwick {
	int n, m;
	vector<vector<int>> f1, f2, f3, f4;
	Fenwick(int n, int m) : n(n), m(m), f1(n + 1, vector<int>(m + 1)), f2(f1), f3(f1), f4(f1) {}
	void modify(int x, int y, int v) {
		for (int i = x; i <= n; i += i & -i) {
			for (int j = y; j <= m; j += j & -j) {
				f1[i][j] += v;
				f2[i][j] += v * x;
				f3[i][j] += v * y;
				f4[i][j] += v * x * y;
			}
		}
	}
	int get(int x, int y) {
		int res = 0;
		for (int i = x; i > 0; i -= i & -i) {
			for (int j = y; j > 0; j -= j & -j) {
				res += (x + 1) * (y + 1) * f1[i][j]
					- (y + 1) * f2[i][j]
					- (x + 1) * f3[i][j]
					+ f4[i][j];
			}
		}
		return res;
	}
	void add(int x1, int y1, int x2, int y2, int v) {
		modify(x1, y1, v);
		modify(x1, y2 + 1, -v);
		modify(x2 + 1, y1, -v);
		modify(x2 + 1, y2 + 1, v);
	}
	int sum(int x1, int y1, int x2, int y2) {
		return get(x2, y2) - get(x2, y1 - 1) - get(x1 - 1, y2) + get(x1 - 1, y1 - 1);
	}
};