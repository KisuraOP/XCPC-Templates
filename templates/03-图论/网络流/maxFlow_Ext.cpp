/*
Dinic G(n);
int id = G.add(u, v, cap);
添加容量为 cap 的有向边 u -> v，返回正向边编号，G.e[id ^ 1].cap 为流量。

auto [u, v, cap, flow] = G.get(id);
G.set(id, cap, flow);
查询或重设该边的容量与流量（0 <= flow <= cap）。
修改流量后，继续增广前须保持非源汇点流量守恒。

G.reset();
清空所有流量并保留容量，之后可更换源汇，O(m)。

int flow = G.dinic(S, T, lim);
从 S 向 T 至多增广 lim（默认 inf），返回本次增广流量，同一对 (S, T) 可继续增广。

auto vis = G.cut(S);
返回残量网络中 S 的可达标记，vis[x] = 1 表示 S 可达 x，O(n + m)。
若 G.dinic(S, T) 未被 lim 截断，可据此输出最小割：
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
	int add(int x, int y, int cap) {
		adj[x].push_back(e.size());
		e.push_back({y, cap});
		adj[y].push_back(e.size());
		e.push_back({x, 0});
		return e.size() - 2;
	}
	array<int, 4> get(int id) {
		return {e[id ^ 1].x, e[id].x, e[id].cap + e[id ^ 1].cap, e[id ^ 1].cap};
	}
	void set(int id, int cap, int flow) {
		e[id].cap = cap - flow;
		e[id ^ 1].cap = flow;
	}
	void reset() {
		for (int i = 0; i < e.size(); i += 2) {
			e[i].cap += e[i ^ 1].cap;
			e[i ^ 1].cap = 0;
		}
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
	int dinic(int S, int T, int lim = inf) {
		int flow = 0;
		while (flow < lim && bfs(S, T)) {
			cur.assign(n + 1, 0);
			flow += dfs(S, T, lim - flow);
		}
		return flow;
	}
	vector<int> cut(int S) {
		bfs(S, -1);
		auto vis = dep;
		for (auto &x : vis) {
			x = x != -1;
		}
		return vis;
	}
};
