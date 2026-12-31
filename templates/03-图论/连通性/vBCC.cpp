/*
vBCC G(n); 允许重边，不允许自环。
int eid = G.add(x, y); 加无向边，返回边号，按加边顺序从 1 编号。
G.work();

点双连通分量个数为 cnt，编号 1~cnt。
adj[x] 中的 {y, eid} 表示 x 与 y 之间编号为 eid 的边。
scc[x] 存储第 x 个点双连通分量中的顶点。
c[x] 存储点 x 所属的各个点双连通分量编号。
ebel[eid] 为边 eid 所属的点双连通分量编号。
E[eid] 为边 eid 的两个端点。
iscut[x] 表示 x 是否为割点。

时间复杂度 O(n + m)。
*/
struct vBCC {
	int n, tim = 0, cnt = 0, top = 0;
	vector<vector<array<int, 2>>> adj;
	vector<array<int, 2>> E;
	vector<vector<int>> scc, c;
	vector<int> dfn, low, stk, ebel, iscut;

	vBCC(int n) : n(n), adj(n + 1), E(1), scc(1), c(n + 1),
	dfn(n + 1), low(n + 1), stk(n + 1), ebel(1), iscut(n + 1) {}

	int add(int x, int y) {
		int e = E.size();
		E.push_back({x, y});
		ebel.push_back(0);
		adj[x].push_back({y, e});
		adj[y].push_back({x, e});
		return e;
	}
	void split(int x, int t) {
		scc.push_back({x});
		cnt++;
		while (top > t) {
			scc[cnt].push_back(stk[top--]);
		}
		for (auto y : scc[cnt]) {
			c[y].push_back(cnt);
			iscut[y] = c[y].size() > 1;
		}
	}
	void tarjan(int x, int par) {
		dfn[x] = low[x] = ++tim;
		if (adj[x].empty()) {
			split(x, 0);
		}
		for (auto [y, e] : adj[x]) {
			if (!dfn[y]) {
				int t = top;
				stk[++top] = y;
				tarjan(y, e);
				low[x] = min(low[x], low[y]);
				if (low[y] >= dfn[x]) {
					split(x, t);
				}
			} else if (e != par) {
				low[x] = min(low[x], dfn[y]);
			}
		}
	}
	void work() {
		for (int i = 1; i <= n; i++) {
			if (!dfn[i]) {
				tarjan(i, 0);
			}
		}
		int m = E.size() - 1;
		for (int i = 1; i <= m; i++) {
			auto [x, y] = E[i];
			ebel[i] = c[dfn[x] > dfn[y] ? x : y].back();
		}
	}
};