/*
依赖 maxFlow_minCost_Ext.cpp。

int delta = cancel(G);
在总流量不变的条件下反复消去残量网络中的负环，返回流量调整带来的费用变化量（<= 0）。
修改某边单位费用后，先将原总费用加上 flow * (new_cost - old_cost)，再加上 delta 即得新最小费用。
也可在零流量时调用以消除初始负环。返回后 G.h 已更新，可直接继续调用 G.aug。

时间复杂度 O(n + (k + 1)nm)，k 为消去的负环数（整数费用、有限容量下必终止，但 k 可能较大）。
*/
int cancel(Dinic &G) {
	int ans = 0;
	while (true) {
		G.h.assign(G.n + 1, 0);
		vector<int> pre(G.n + 1, -1);
		int x = -1;
		for (int k = 0; k <= G.n; k++) {
			x = -1;
			for (int i = 0; i < G.e.size(); i++) {
				auto [v, cap, cost] = G.e[i];
				int u = G.e[i ^ 1].x;
				if (cap > 0 && G.h[v] > G.h[u] + cost) {
					G.h[v] = G.h[u] + cost;
					pre[v] = i;
					x = v;
				}
			}
			if (x == -1) {
				return ans;
			}
		}
		for (int i = 0; i <= G.n; i++) {
			x = G.e[pre[x] ^ 1].x;
		}
		int f = inf, v = x;
		do {
			f = min(f, G.e[pre[v]].cap);
			v = G.e[pre[v] ^ 1].x;
		} while (v != x);
		do {
			int id = pre[v];
			ans += f * G.e[id].cost;
			G.e[id].cap -= f;
			G.e[id ^ 1].cap += f;
			v = G.e[id ^ 1].x;
		} while (v != x);
	}
}
