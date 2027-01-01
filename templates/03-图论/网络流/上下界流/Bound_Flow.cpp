/*
依赖 Max_Flow_Ext.cpp，不使用 0 号点。

BFlow t(n);
int id = t.add(x, y, l, r);
添加有向边 x -> y，流量范围 [l, r]（l <= r），返回原边编号。

bool ok = t.work();
求无源汇可行流，无解返回 false。

bool ok = t.work(s, f);
求 s 到 f 的有源汇可行流，无解返回 false，有解时 s 的净流出量存于 t.val。

int flow = t.get(id);
有解时读取该边实际流量。

加完边后，每个 BFlow 对象仅限调用一次 work、maxfl 或 minfl。
*/
struct BFlow {
	int n, val = 0;
	Dinic g;
	vector<int> d, lo, id;
	BFlow(int n) : n(n), g(n + 2), d(n + 1), lo(1), id(1) {}
	int add(int x, int y, int l, int r) {
		id.push_back(g.add(x, y, r - l));
		lo.push_back(l);
		d[x] -= l;
		d[y] += l;
		return id.size() - 1;
	}
	int get(int i) {
		return lo[i] + g.e[id[i] ^ 1].cap;
	}
	bool work(int s = 0, int t = 0) {
		int p = g.e.size(), sum = 0;
		if (s) {
			g.add(t, s, inf);
			g.add(s, t, inf);
		}
		for (int i = 1; i <= n; i++) {
			if (d[i] > 0) {
				g.add(n + 1, i, d[i]);
				sum += d[i];
			} else if (d[i] < 0) {
				g.add(i, n + 2, -d[i]);
			}
		}
		bool ok = g.dinic(n + 1, n + 2) == sum;
		if (s) {
			val = g.e[p + 1].cap - g.e[p + 3].cap;
		}
		for (int i = p; i < g.e.size(); i++) {
			g.e[i].cap = 0;
		}
		return ok;
	}
};
