/*
adj 为 1-index 无向树的邻接表，根为 1，块长为 B。

block 按子块在前的顺序存放。
每块的上界点为 a，下界点为 b（没有则为 0）。
e 按 DFS 后序存放块内的边，x 表示边 (fa[x], x)。
id[x] 为边 (fa[x], x) 所在块的下标。

时间复杂度 O(n)。
*/
struct Block {
	int a, b;
	vector<int> e;
};
vector<Block> block;
vector<int> fa(n + 1), id(n + 1), stk;
auto dfs = [&](auto &&self, int x, int p) -> int {
	fa[x] = p;
	auto l = stk.size();
	int b = 0;
	bool cut = !p;
	auto split = [&](int pos, int y) {
		vector<int> e(stk.begin() + pos, stk.end());
		stk.resize(pos);
		for (auto v : e) {
			id[v] = block.size();
		}
		block.push_back({x, y, move(e)});
		cut = true;
	};
	for (auto y : adj[x]) {
		if (y == p) {
			continue;
		}
		int pos = stk.size();
		int z = self(self, y, x);
		stk.push_back(y);
		if (b && z) {
			split(pos, z);
			continue;
		}
		if (z) {
			b = z;
		}
		if (stk.size() >= l + B) {
			split(l, b);
			b = 0;
		}
	}
	if (cut && stk.size() > l) {
		split(l, b);
	}
	return cut ? x : b;
};
dfs(dfs, 1, 0);
