/*
总点数不超过 n，若同时使用 0..n 须构造 HLPP G(n + 1)。

HLPP G(n);
int id = G.adj[x].size();
G.add(x, y, cap);
添加容量为 cap 的有向边 x -> y，如需查询该边流量则在加边前记录下标 id。

int ans = G.flow(s, t);
返回 s 到 t 的最大流（要求 s != t）。

G.restore(s);
int f = cap - G.adj[x][id].cap;
求完最大流后先调用一次 restore，即可查询任意原边的流量。

最小割（无需 restore）：从 t 在残量网络中反向 BFS，!vis[x] && vis[y] 的输入边 (x, y) 构成一组最小割。
vector<int> vis(n + 1);
queue<int> q;
q.push(t);
vis[t] = 1;
while (!q.empty()) {
	int x = q.front();
	q.pop();
	for (auto [y, rev, cap] : G.adj[x]) {
		if (!vis[y] && G.adj[y][rev].cap > 0) {
			vis[y] = 1;
			q.push(y);
		}
	}
}

时间复杂度 O(n^2 sqrt(m))。
*/
struct HLPP {
	struct Edge {
		int y, rev, cap;
	};
	int n;
	vector<int> ex;
	vector<vector<Edge>> adj;
	HLPP(int n) : n(n), ex(n + 1), adj(n + 1) {}

	void add(int x, int y, int cap) {
		int i = adj[x].size(), j = adj[y].size();
		adj[x].push_back({y, j + (x == y), cap});
		adj[y].push_back({x, i, 0});
	}
	int flow(int s, int t) {
		vector<int> h, cur, head;
		vector<int> nxt(n + 1), q(n + 1);
		vector<int> pre(2 * n + 1), to(2 * n + 1);
		int top, work;
		auto push = [&](int x) {
			int d = h[x];
			nxt[x] = head[d];
			head[d] = x;
			top = max(top, d);
		};
		auto label = [&](int x, int d) {
			h[x] = d;
			if (d < n) {
				pre[x] = n + d;
				to[x] = to[n + d];
				pre[to[x]] = x;
				to[n + d] = x;
				if (ex[x]) {
					push(x);
				}
			}
		};
		auto bfs = [&]() {
			top = work = 0;
			h.assign(n + 1, n);
			head.assign(n + 1, -1);
			cur.assign(n + 1, 0);
			iota(to.begin() + n + 1, to.end(), n + 1);
			int r = 0;
			q[r++] = t;
			h[t] = 0;
			for (int i = 0; i < r; i++) {
				int x = q[i];
				for (auto [y, rev, cap] : adj[x]) {
					if (h[y] == n && y != s && adj[y][rev].cap) {
						label(y, h[x] + 1);
						q[r++] = y;
					}
				}
			}
		};
		auto send = [&](Edge &e, int f) {
			if (!ex[e.y] && e.y != t) {
				push(e.y);
			}
			ex[e.y] += f;
			e.cap -= f;
			adj[e.y][e.rev].cap += f;
		};
		bfs();
		if (s >= 0) {
			for (auto &e : adj[s]) {
				if (e.cap && h[e.y] < n) {
					send(e, e.cap);
				}
			}
		}
		while (top) {
			int x = head[top];
			if (x == -1) {
				top--;
				continue;
			}
			head[top] = nxt[x];
			int d = n, sz = adj[x].size();
			for (int i = cur[x]; i < sz; i++) {
				auto &e = adj[x][i];
				if (e.cap) {
					if (h[e.y] + 1 != top) {
						d = min(d, h[e.y] + 1);
					} else {
						int f = min(ex[x], e.cap);
						send(e, f);
						ex[x] -= f;
						if (!ex[x]) {
							cur[x] = i;
							break;
						}
					}
				}
			}
			if (!ex[x]) {
				continue;
			}
			for (int i = 0; i < cur[x]; i++) {
				auto &e = adj[x][i];
				if (e.cap) {
					d = min(d, h[e.y] + 1);
				}
			}
			cur[x] = 0;
			to[pre[x]] = to[x];
			pre[to[x]] = pre[x];
			if (to[n + top] == n + top) {
				h[x] = n;
				for (int p = n + top + 1; to[p] != p; p++) {
					for (int y = to[p]; y != p; y = to[y]) {
						h[y] = n;
					}
					to[p] = p;
				}
			} else {
				label(x, d);
			}
			if (++work == 4 * n) {
				bfs();
			}
		}
		return exchange(ex[t], 0);
	}
	void restore(int s) {
		flow(-1, s);
	}
};