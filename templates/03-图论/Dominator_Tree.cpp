/*
auto idom = dom_tree(adj, rt);
adj 为 1-index 有向图邻接表，rt 为源点，默认为 1。
允许重边、自环和不可达点。
返回 idom，idom[x] 为 x 在支配树中的父节点，rt 与不可达点的 idom 为 0。
对可达点 y，在支配树上 x 是 y 的祖先，等价于从 rt 到 y 的所有路径都必须经过 x。
时间复杂度 O((n + m) log n)。
*/
vector<int> dom_tree(vector<vector<int>> &adj, int rt = 1) {
	int n = adj.size() - 1, tot = 0;
	vector<int> dfn(n + 1), ord(n + 1), pa(n + 1);
	vector<vector<int>> rev(n + 1);
	auto dfs = [&](auto self, int x) -> void {
		dfn[x] = ++tot;
		ord[tot] = x;
		for (auto y : adj[x]) {
			if (!dfn[y]) {
				self(self, y);
				pa[dfn[y]] = dfn[x];
			}
			rev[dfn[y]].push_back(dfn[x]);
		}
	};
	dfs(dfs, rt);
	vector<int> sd(tot + 1), id(tot + 1);
	iota(sd.begin(), sd.end(), 0);
	auto fa = sd, mn = sd;
	auto find = [&](auto self, int x) -> int {
		if (fa[x] == x) {
			return x;
		}
		int p = self(self, fa[x]);
		if (sd[p] < sd[mn[x]]) {
			mn[x] = p;
		}
		fa[x] = fa[fa[x]];
		return mn[x];
	};
	vector<vector<int>> buc(tot + 1);
	for (int w = tot; w >= 2; w--) {
		for (auto v : rev[w]) {
			sd[w] = min(sd[w], sd[find(find, v)]);
		}
		buc[sd[w]].push_back(w);
		fa[w] = pa[w];
		for (auto u : buc[pa[w]]) {
			id[u] = find(find, u);
		}
		buc[pa[w]].clear();
	}
	vector<int> idom(n + 1);
	for (int w = 2; w <= tot; w++) {
		id[w] = sd[id[w]] == sd[w] ? sd[w] : id[id[w]];
		idom[ord[w]] = ord[id[w]];
	}
	return idom;
}
