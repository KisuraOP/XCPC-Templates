/*
eBCC G(n); 允许重边和自环。
int eid = G.add(x, y); 加无向边，返回边号，按加边顺序从 1 编号。
G.work(); 返回 c。
G.shrinkPoint(); 返回缩点得到的森林，以邻接表存储。

边双连通分量个数为 cnt，编号 1~cnt。
scc[x] 存储第 x 个边双连通分量中的顶点。
c[x] 为点 x 所属的边双连通分量编号。
iscut[eid] 表示边 eid 是否为割边。

时间复杂度 O(n + m)。
*/
struct eBCC {
	int n, tim = 0, cnt = 0, top = 0;
	vector<vector<array<int, 2>>> adj;
	vector<vector<int>> scc;
	vector<int> dfn, low, stk, c, iscut;

	eBCC(int n) : n(n), adj(n + 1), scc(1), dfn(n + 1),
	low(n + 1), stk(n + 1), c(n + 1), iscut(1) {}

	int add(int x, int y) {
		int e = iscut.size();
		iscut.push_back(0);
		adj[x].push_back({y, e});
		adj[y].push_back({x, e});
		return e;
	}
	void tarjan(int x, int par) {
		dfn[x] = low[x] = ++tim;
		stk[++top] = x;
		for (auto [y, e] : adj[x]) {
			if (!dfn[y]) {
				tarjan(y, e);
				iscut[e] = low[y] > dfn[x];
				low[x] = min(low[x], low[y]);
			} else if (e != par) {
				low[x] = min(low[x], dfn[y]);
			}
		}
		if (low[x] == dfn[x]) {
			scc.push_back({});
			cnt++;
			int y;
			do {
				y = stk[top--];
				c[y] = cnt;
				scc[cnt].push_back(y);
			} while (y != x);
		}
	}
	vector<int> work() {
		for (int i = 1; i <= n; i++) {
			if (!dfn[i]) {
				tarjan(i, 0);
			}
		}
		return c;
	}
	vector<vector<int>> shrinkPoint() {
		vector<vector<int>> g(n + 1);
		for (int x = 1; x <= n; x++) {
			for (auto [y, e] : adj[x]) {
				if (iscut[e]) {
					g[c[x]].push_back(c[y]);
				}
			}
		}
		return g;
	}
};