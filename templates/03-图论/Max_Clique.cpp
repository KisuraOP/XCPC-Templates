/*
无向简单图，顶点 1-index。
vector<bitset<101>> g(n + 1);
g[x][y] = g[y][x] = 1;

auto [cnt, ans] = clique(g); 求最大团。
auto [cnt, ans] = independent(g); 求最大独立集。
cnt 为最优方案数，ans 存储一组最优方案的顶点编号。

时间复杂度 O(n 3^(n/3))，按定长位集计算。
*/
template<class T>
auto clique(vector<T> &g) {
	int n = g.size() - 1, cnt = 0;
	vector<int> cur, ans;
	auto dfs = [&](auto &self, T s, int w) -> void {
		if (s.none()) {
			if (cur.size() > ans.size()) {
				ans = cur;
				cnt = w;
			} else if (cur.size() == ans.size()) {
				cnt += w;
			}
			return;
		}
		T t = s;
		auto lim = cur.size();
		for (T r = s; r.any(); lim++) {
			for (T q = r; q.any();) {
				int x = q._Find_first();
				T u = s & ~g[x];
				if (u.count() < t.count()) {
					t = u;
				}
				r.reset(x);
				q &= r & u;
			}
		}
		if (lim < ans.size()) {
			return;
		}
		T u = s ^ t;
		int k = 0, y = 0;
		for (int x = t._Find_first(); x <= n; x = t._Find_next(x)) {
			s.reset(x);
			if ((s & g[x]) == u) {
				k++;
				y = x;
			} else {
				cur.push_back(x);
				self(self, s & g[x], w);
				cur.pop_back();
			}
		}
		cur.push_back(y);
		self(self, u, w * k);
		cur.pop_back();
	};
	T s;
	for (int i = 1; i <= n; i++) {
		s.set(i);
	}
	dfs(dfs, s, 1);
	return pair{cnt, ans};
}
template<class T>
auto independent(vector<T> g) {
	int n = g.size() - 1;
	for (int i = 1; i <= n; i++) {
		g[i].flip().reset(i);
	}
	return clique(g);
}
