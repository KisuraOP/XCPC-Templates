/*
顶点 1-index，底层无向图的每个连通块恰有一个环。
允许自环、重边，边的方向任意，每条边按一步计算。

PseudoDir t(n);
t.add(x, y); 加一条 x 到 y 的有向边。
t.work();

t.dist(x, y) 返回从 x 到 y 的最少步数，不可达时返回 -1。
t.walk(x, y, k) 判断能否从 x 恰好走 k 步到 y，允许重复经过点和边。
t.cnt[x] 是从 x 可达的不同点数，包括 x。

每个点出度均为 1 时，t.jump(x, k) 返回走 k 步后的点。

预处理时间复杂度 O(n log n)，dist、walk、jump 时间复杂度 O(log n)。
*/
struct PseudoDir {
	int n;
	vector<int> fa, rt, to, u, d, cnt;
	vector<vector<array<int, 2>>> adj;
	vector<vector<int>> up;
	PseudoDir(int n) : n(n), fa(n + 1, -1), to(n + 1), u(n + 1), d(n + 1), cnt(n + 1), adj(n + 1), up(__lg(n) + 1, vector<int>(n + 1)) {}
	int find(int x) {
		return fa[x] < 0 ? x : fa[x] = find(fa[x]);
	}
	void add(int x, int y) {
		int a = find(x), b = find(y);
		if (a == b) {
			rt.push_back(x);
			to[x] = y;
			return;
		}
		if (fa[a] > fa[b]) {
			swap(a, b);
		}
		fa[a] += fa[b];
		fa[b] = a;
		adj[x].push_back({y, 1});
		adj[y].push_back({x, -1});
	}
	void work() {
		vector<int> ord = rt;
		for (int i = 0; i < n; i++) {
			int x = ord[i];
			for (int j = 1; j <= __lg(n); j++) {
				up[j][x] = up[j - 1][up[j - 1][x]];
			}
			for (auto [y, w] : adj[x]) {
				if (y != up[0][x]) {
					up[0][y] = x;
					u[y] = u[x] + (w == -1);
					d[y] = d[x] + (w == 1);
					to[y] = to[x];
					ord.push_back(y);
				}
			}
		}
		auto cmp = [&](int x, int y) {
			return d[x] - u[x] > d[y] - u[y];
		};
		sort(ord.begin(), ord.end(), cmp);
		vector<int> all(n + 1, 1), ex(n + 1);
		for (auto x : ord) {
			ex[x] = _dist(to[x], x) < 0;
			for (auto [y, w] : adj[x]) {
				if (w == 1) {
					all[x] += all[y];
					ex[x] += ex[y];
				}
			}
		}
		for (int x = 1; x <= n; x++) {
			cnt[x] = d[x] == 0 ? all[to[x]] + ex[x] : all[x];
		}
	}
	int lift(int x, int k) {
		for (int i = 0; k; i++, k >>= 1) {
			if (k & 1) {
				x = up[i][x];
			}
		}
		return x;
	}
	int _dist(int x, int y) {
		int a = u[x] - u[y], b = d[y] - d[x];
		if (a < 0 || b < 0 || lift(x, a) != lift(y, b)) {
			return -1;
		}
		return a + b;
	}
	array<int, 2> ways(int x, int y) {
		if (to[x] != to[y]) {
			return {-1, -1};
		}
		int t = _dist(to[x], y);
		int b = d[x] == 0 && t >= 0 ? u[x] + 1 + t : -1;
		return {_dist(x, y), b};
	}
	int dist(int x, int y) {
		auto [a, b] = ways(x, y);
		return a < 0 || b < 0 ? max(a, b) : min(a, b);
	}
	bool walk(int x, int y, int k) {
		auto [a, b] = ways(x, y);
		if (a == k || b == k) {
			return true;
		}
		int z = to[x];
		return b >= 0 && k > b && d[z] == 0 && (k - b) % (u[z] + 1) == 0;
	}
	int jump(int x, int k) {
		if (k <= u[x]) {
			return lift(x, k);
		}
		int z = to[x];
		return lift(z, (k - u[x] - 1) % (u[z] + 1));
	}
};
