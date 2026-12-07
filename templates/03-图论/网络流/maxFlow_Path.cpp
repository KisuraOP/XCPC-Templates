/*
依赖 maxFlow.cpp。

auto ans = paths(G, S, T);
在 G.dinic(S, T) 之后调用，返回每条路径的顶点序列，条数等于最大流。
时间复杂度 O(n + m)。

边不相交路径：原图每条有向边连容量 1，S、T 不变，ans 即一组方案。

点不相交路径：拆成 2n 个点，x 为入点、x + n 为出点。
每个点 u 连 (u, u + n, 1)，原边 u -> v 连 (u + n, v, 1)。
源点取 S + n、汇点取 T，求完最大流后
auto ans = paths(G, S + n, T);
for (auto &p : ans) {
	for (auto &x : p) {
		x = x > n ? x - n : x;
	}
	p.erase(unique(p.begin(), p.end()), p.end());
}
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
