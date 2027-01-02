/*
vector<bitset<N>> g(n + 1);
对每一条有向边 x -> y，令 g[x][y] = 1。
对每个 i，令 g[i][i] = 1。

跑完之后 g[x][y] 表示 x 是否可达 y。
时间复杂度 O(n^3 / w)。
*/
for (int k = 1; k <= n; k++) {
	for (int i = 1; i <= n; i++) {
		if (g[i][k]) {
			g[i] |= g[k];
		}
	}
}
