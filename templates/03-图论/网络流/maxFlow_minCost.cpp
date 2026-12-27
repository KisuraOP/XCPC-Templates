/*
原始对偶算法，不使用 0 号点，允许负费用边但要求初始无负环。

Dinic G(n);
G.add(x, y, cap, cost);
添加有向边 x -> y，容量 cap，单位费用 cost。

auto [flow, cost] = G.dinic(S, T);
返回从 S 到 T 的 {最大流量, 最小费用}。

时间复杂度 O(nm + k(n + m log m))，k 为 Dijkstra 次数。
*/
struct Dinic {
	struct Edge {
		int x, cap, cost;
		Edge(int x, int cap, int cost) : x(x), cap(cap), cost(cost) {}
	};
	int n;
	vector<Edge> e;
	vector<vector<int>> adj;
	vector<int> dis, pre;
	vector<int> h;
	Dinic(int n) : n(n), adj(n + 1) {}
	void add(int x, int y, int w, int f) {
		adj[x].push_back(e.size());
		e.push_back({y, w, f});
		adj[y].push_back(e.size());
		e.push_back({x, 0, -f});
	}
	bool dijkstra(int S, int T) {
		dis.assign(n + 1, inf);
		pre.assign(n + 1, -1);
		using Pair = array<int, 2>;
		priority_queue<Pair, vector<Pair>, greater<Pair>> q;
		dis[S] = 0;
		q.push({0, S});
		while (!q.empty()) {
			auto [d, x] = q.top();
			q.pop();
			if (dis[x] != d) {
				continue;
			}
			for (auto i : adj[x]) {
				auto [y, cap, cost] = e[i];
				if (cap > 0 && dis[y] > d + h[x] - h[y] + cost) {
					dis[y] = d + h[x] - h[y] + cost;
					pre[y] = i;
					q.push({dis[y], y});
				}
			}
		}
		return (dis[T] != inf);
	}
	array<int, 2> dinic(int S, int T) {
		int flow = 0, cost = 0;
		h.assign(n + 1, 0);
		for (int k = 1; k < n; k++) {
			bool ok = false;
			for (int i = 0; i < e.size(); i++) {
				auto [y, cap, w] = e[i];
				int x = e[i ^ 1].x;
				if (cap > 0 && h[y] > h[x] + w) {
					h[y] = h[x] + w;
					ok = true;
				}
			}
			if (!ok) {
				break;
			}
		}
		while (dijkstra(S, T)) {
			for (int i = 1; i <= n; i++) {
				if (dis[i] != inf) {
					h[i] += dis[i];
				}
			}
			int res = inf;
			for (int i = T; i != S; i = e[pre[i] ^ 1].x) {
				res = min(res, e[pre[i]].cap);
			}
			for (int i = T; i != S; i = e[pre[i] ^ 1].x) {
				e[pre[i]].cap -= res;
				e[pre[i] ^ 1].cap += res;
			}
			flow += res;
			cost += res * (h[T] - h[S]);

		}
		return {flow, cost};
	}
};