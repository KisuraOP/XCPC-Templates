/*
Planar G(n);
n 为点数，顶点编号 1~n。

G.add(x, y);
加入一条无向边，要求无重边和自环。

bool ok = G.work();
判定 G 是否是平面图。
Left-Right Planarity Test 算法。
时间复杂度 O(n + m)。
*/

struct Planar {
	using Block = array<list<int>, 2>;
	int n;
	vector<vector<int>> g;
	vector<int> d, low, lst, ord;
	vector<vector<pair<int, int>>> bin, out;
	Planar(int _n) : n(_n), g(n + 1), d(n + 1), low(n + 1), lst(n + 1, -1), bin(n + 1), out(n + 1) {}
	void add(int x, int y) {
		g[x].push_back(y);
		g[y].push_back(x);
	}
	int dfs(int u, int h) {
		d[u] = low[u] = h;
		for (auto v : g[u]) {
			int x = d[v] ? d[v] : dfs(v, h + 1);
			if (x < h) {
				bin[x].emplace_back(u, v);
				low[u] = min(low[u], x);
			}
		}
		ord.push_back(u);
		return low[u];
	}
	bool work() {
		for (int u = 1; u <= n; u++) {
			if (!d[u]) {
				dfs(u, 1);
			}
		}
		for (int x = 1; x < n; x++) {
			for (auto [u, v] : bin[x]) {
				out[u].emplace_back(v, x);
			}
		}
		vector<list<Block>> s(n + 1);
		for (auto u : ord) {
			for (auto [v, x] : out[u]) {
				if (lst[u] < 0) {
					lst[u] = 0;
					s[u].swap(s[v]);
					continue;
				}
				Block p;
				for (int k = 1; k >= 0; k--) {
					auto &t = s[k ? v : u];
					while (!t.empty()) {
						auto &q = t.back();
						for (auto &l : q) {
							while (!l.empty() && l.back() >= d[u]) {
								l.pop_back();
							}
						}
						auto hit = [&](int i) {
							return !q[i].empty() && (k || q[i].back() > x);
						};
						if (hit(1)) {
							swap(q[0], q[1]);
						}
						if (hit(1)) {
							return false;
						}
						if (!hit(0) && !(q[0].empty() && q[1].empty())) {
							break;
						}
						for (int i = 0; i < 2; i++) {
							p[i ^ k].splice(p[i ^ k].begin(), q[i]);
						}
						t.pop_back();
					}
					if (k) {
						int old = lst[u];
						lst[u] = x;
						if (old == x && p[0].empty() && p[1].empty()) {
							break;
						}
					}
					if (k && x > low[u]) {
						p[1].push_front(x);
					}
				}
				if (!p[0].empty() || !p[1].empty()) {
					s[u].push_back(move(p));
				}
			}
		}
		return true;
	}
};
