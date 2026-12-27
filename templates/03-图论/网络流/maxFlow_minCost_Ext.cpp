/*
原始对偶算法，允许负费用边，增广前要求残量网络无负环。

Dinic G(n);
int id = G.add(x, y, cap, cost);
添加容量为 cap、单位费用为 cost 的有向边 x -> y，返回正向边编号，G.e[id ^ 1].cap 为流量。

auto [u, v, cap, flow, cost] = G.get(id);
G.set(id, cap, flow, cost);
查询或重设该边的容量、流量（0 <= flow <= cap）与单位费用。
修改流量后，继续增广前须保持非源汇点流量守恒。

G.reset();
清空所有流量并保留容量与单位费用，O(m)。

auto [flow, cost] = G.dinic(S, T, lim);
从 S 向 T 至多增广 lim（默认 inf），内部自动初始化势函数，返回本次增广的流量和费用。

G.init();
auto [flow, cost] = G.aug(S, T, lim);
先初始化势函数 G.h，再沿单条最短路至多增广 lim（默认 inf），返回本次增广的流量和费用，无增广路返回 {0, 0}。
所有有剩余容量的边费用非负时，可直接 G.h.assign(n + 1, 0)。
须以同一源点反复调用 aug，更换源点，或调用 reset、add、set 后须重新 G.init()。
若残量网络出现负环，先用 maxFlow_minCost_Cancel.cpp 的 cancel(G) 消除。

逐次增广并回溯路径：
G.init();
while (true) {
	auto [flow, cost] = G.aug(S, T, 1);
	if (!flow) {
		break;
	}
	for (int x = T; x != S;) {
		int id = G.pre[x];
		x = G.e[id ^ 1].x;
	}
}

时间复杂度：init 为 O(n + nm)，单次 aug 为 O(n + m log m)。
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
	int add(int x, int y, int w, int f) {
		adj[x].push_back(e.size());
		e.push_back({y, w, f});
		adj[y].push_back(e.size());
		e.push_back({x, 0, -f});
		return e.size() - 2;
	}
	array<int, 5> get(int id) {
		return {e[id ^ 1].x, e[id].x, e[id].cap + e[id ^ 1].cap, e[id ^ 1].cap, e[id].cost};
	}
	void set(int id, int cap, int flow, int cost) {
		e[id].cap = cap - flow;
		e[id ^ 1].cap = flow;
		e[id].cost = cost;
		e[id ^ 1].cost = -cost;
	}
	void reset() {
		for (int i = 0; i < e.size(); i += 2) {
			e[i].cap += e[i ^ 1].cap;
			e[i ^ 1].cap = 0;
		}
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
	void init() {
		h.assign(n + 1, 0);
		for (int k = 0; k < n; k++) {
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
	}
	array<int, 2> aug(int S, int T, int lim = inf) {
		if (!lim || !dijkstra(S, T)) {
			return {0, 0};
		}
		for (int i = 0; i <= n; i++) {
			if (dis[i] != inf) {
				h[i] += dis[i];
			}
		}
		int res = lim;
		for (int i = T; i != S; i = e[pre[i] ^ 1].x) {
			res = min(res, e[pre[i]].cap);
		}
		for (int i = T; i != S; i = e[pre[i] ^ 1].x) {
			e[pre[i]].cap -= res;
			e[pre[i] ^ 1].cap += res;
		}
		return {res, res * (h[T] - h[S])};
	}
	array<int, 2> dinic(int S, int T, int lim = inf) {
		init();
		int flow = 0, cost = 0;
		while (flow < lim) {
			auto [f, c] = aug(S, T, lim - flow);
			if (!f) {
				break;
			}
			flow += f;
			cost += c;
		}
		return {flow, cost};
	}
};