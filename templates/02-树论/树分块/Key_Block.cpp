/*
adj 为 1-index 无向树的邻接表，根为 1，块长为 B。
id[x] 为关键点编号（1 到 m），非关键点为 0。
up[x] 为 x 最近的关键点祖先，不含自身。

时间复杂度 O(n)。
*/
vector<int> fa(n + 1), dep(n + 1), id(n + 1), up(n + 1), ord;
int m = 0;
auto dfs = [&](auto &&self, int x, int p) -> int {
	fa[x] = p;
	dep[x] = dep[p] + 1;
	ord.push_back(x);
	int h = 0;
	for (auto y : adj[x]) {
		if (y != p) {
			h = max(h, self(self, y, x) + 1);
		}
	}
	if (h + 1 == B || !p) {
		id[x] = ++m;
		return -1;
	}
	return h;
};
dfs(dfs, 1, 0);
for (auto x : ord) {
	int p = fa[x];
	up[x] = id[p] ? p : up[p];
}
