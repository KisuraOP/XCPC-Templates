/*
Dinic G(n);
G.add(u, v, cap);
添加容量为 cap 的有向边 u -> v。

int flow = G.dinic(S, T);
返回本次从 S 到 T 的增广流量，同一对 (S, T) 可继续增广。

输出最小割方案：
vector<int> vis(n + 1);
auto dfs = [&](auto self, int x) -> void {
	vis[x] = 1;
	for (auto i : G.adj[x]) {
		auto [y, cap] = G.e[i];
		if (!vis[y] && cap > 0) {
			self(self, y);
		}
	}
};
dfs(dfs, S);
for (int x = 0; x <= n; x++) {
	for (auto i : G.adj[x]) {
		auto [y, _] = G.e[i];
		if (vis[x] && !vis[y] && !(i & 1)) {
			// 边 (x, y) 在方案中
		}
	}
}

时间复杂度：一般图 O(n^2 m)，二分图匹配 O(m sqrt(n))。
*/
struct Dinic {
	struct Edge {
		int x, cap;
		Edge(int x, int cap) : x(x), cap(cap) {}
	};
	int n;
	vector<Edge> e;
	vector<vector<int>> adj;
	vector<int> dep, cur;
	Dinic(int n) : n(n), adj(n + 1) {}
	void add(int x, int y, int cap) {
		adj[x].push_back(e.size());
		e.push_back({y, cap});
		adj[y].push_back(e.size());
		e.push_back({x, 0});
	}
	int bfs(int S, int T) {
		dep.assign(n + 1, -1);
		queue<int> q;
		q.push(S);
		dep[S] = 0;
		while (!q.empty()) {
			int x = q.front();
			q.pop();
			for (auto i : adj[x]) {
				auto [y, cap] = e[i];
				if (cap > 0 && dep[y] == -1) {
					dep[y] = dep[x] + 1;
					if (y == T) {
						return true;
					}
					q.push(y);
				}
			}
		}
		return false;
	}
	int dfs(int x, int T, int limit) {
		if (x == T) {
			return limit;
		}
		int r = limit;
		for (int &i = cur[x]; i < adj[x].size(); i++) {
			const int j = adj[x][i];
			auto [y, cap] = e[j];
			if (cap > 0 && dep[y] == dep[x] + 1) {
				int t = dfs(y, T, min(r, cap));
				e[j].cap -= t;
				e[j ^ 1].cap += t;
				r -= t;
				if (r == 0) {
					return limit;
				}
			}
		}
		return limit - r;
	}
	int dinic(int S, int T) {
		int flow = 0;
		while (bfs(S, T)) {
			cur.assign(n + 1, 0);
			flow += dfs(S, T, inf);
		}
		return flow;
	}
};
