/*
依赖 Max_Flow.cpp，要求 S != T 且所有边容量不超过 1。

auto ans = paths(G, S, T);
在 G.dinic(S, T) 后调用，返回各条路径的点序列，条数等于最大流。

边不相交路径：原图每条有向边连容量 1，直接调用 paths(G, S, T)。

点不相交路径：不使用 0 号点，构造 Dinic G(2 * n)。
点 u 拆为入点 u 与出点 u + n，连 (u, u + n, 1)，原边 u -> v 连 (u + n, v, 1)。
对 (S + n, T) 求最大流后还原：
auto ans = paths(G, S + n, T);
for (auto &p : ans) {
	for (auto &x : p) {
		x = x > n ? x - n : x;
	}
	p.erase(unique(p.begin(), p.end()), p.end());
}

时间复杂度 O(n + m)。
*/
vector<vector<int>> paths(const Dinic &G, int S, int T) {
	vector<vector<int>> ans;
	vector<int> it(G.n + 1), pos(G.n + 1, -1), p;
	while (true) {
		p.assign(1, S);
		pos[S] = 0;
		while (p.back() != T) {
			int x = p.back();
			while (it[x] < G.adj[x].size()) {
				int j = G.adj[x][it[x]];
				if (!(j & 1) && G.e[j ^ 1].cap > 0) {
					break;
				}
				it[x]++;
			}
			if (it[x] == G.adj[x].size()) {
				return ans;
			}
			int y = G.e[G.adj[x][it[x]++]].x;
			if (pos[y] != -1) {
				while (p.size() > pos[y] + 1) {
					pos[p.back()] = -1;
					p.pop_back();
				}
			} else {
				pos[y] = p.size();
				p.push_back(y);
			}
		}
		for (auto x : p) {
			pos[x] = -1;
		}
		ans.push_back(p);
	}
}
