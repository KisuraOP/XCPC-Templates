/*
依赖 maxFlow_minCost_Ext.cpp，不使用 0 号点，允许负费用与负环。

BCFlow G(n);
int id = G.add(x, y, l, r, c);
添加有向边 x -> y，流量范围 [l, r]（0 <= l <= r），单位费用 c，返回原边编号。

bool ok = G.work();
求无源汇最小费用可行流。

G.add(t, s, F, F, 0);
bool ok = G.work();
指定 s 到 t 的流量为 F，求最小费用（F < 0 时交换 s、t 并取 -F）。

bool ok = G.work(s, t);
流量不限，求 s 到 t 的最小费用可行流，最优流量存于 G.val（可为负）。

上述调用无解返回 false，有解返回 true，此时 G.cost 为最小费用，G.get(id) 为原边流量。
加完边后，每个 BCFlow 对象仅限调用一次 work 或 maxfl。
时间复杂度 O(n + m + k(n + m log m))，k 为 Dijkstra 次数。
*/
struct BCFlow {
	int n, val = 0, cost = 0;
	Dinic g;
	vector<int> d, lo;
	BCFlow(int n) : n(n), g(n + 2), d(n + 1), lo(1) {}
	int add(int x, int y, int l, int r, int c) {
		int f = c < 0 ? r : l;
		int id = g.add(x, y, r - f, c);
		g.e[id ^ 1].cap = f - l;
		d[x] -= f;
		d[y] += f;
		cost += f * c;
		lo.push_back(l);
		return lo.size() - 1;
	}
	int get(int i) {
		return lo[i] + g.e[2 * i - 1].cap;
	}
	bool work(int s = 0, int t = 0) {
		int sum = 0, a = 0, b = 0;
		for (int i = 1; i <= n; i++) {
			if (d[i] > 0) {
				g.add(n + 1, i, d[i], 0);
				sum += d[i];
			} else if (d[i] < 0) {
				g.add(i, n + 2, -d[i], 0);
			}
		}
		if (s) {
			a = g.add(t, s, sum, 0);
			b = g.add(s, t, sum, 0);
		}
		auto [f, c] = g.dinic(n + 1, n + 2, sum);
		cost += c;
		if (s) {
			val = g.e[a ^ 1].cap - g.e[b ^ 1].cap;
			g.set(a, 0, 0, 0);
			g.set(b, 0, 0, 0);
		}
		return f == sum;
	}
};
