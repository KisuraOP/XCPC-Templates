/*
依赖 maxFlow_minCost_Ext.cpp，用于边费用为凸函数的最小费用流。
fee(id, f) 返回正向边 id 第 f 单位流（1 <= f <= cap）的费用，要求随 f 非递减。

auto [flow, cost] = convex(G, S, T, fee);
沿最短路增广 1 单位流，返回本次增广的流量和费用，无增广路返回 {0, 0}。
建图时须将各边初始费用设为 fee(id, 1) 并调用 G.init()，此后每次增广均须通过 convex 完成。
调用 G.reset() 后须先将各正向边费用恢复为 fee(id, 1)，再重新 G.init()。

示例：两条边第 1、2、3 单位流的费用分别为 {1, 2, 10} 和 {3, 3, 3}。
vector<vector<int>> a = {{1, 2, 10}, {3, 3, 3}};
auto fee = [&](int id, int f) {
	return a[id / 2][f - 1];
};
Dinic G(2);
G.add(1, 2, 3, a[0][0]);
G.add(1, 2, 3, a[1][0]);
G.init();
int ans = 0;
for (int i = 0; i < 3; i++) {
	auto [flow, cost] = convex(G, 1, 2, fee);
	ans += cost;
}
// ans = 6

时间复杂度：初始化 O(n + nm)，单次增广 O(n + m log m)。
*/
template<class F>
array<int, 2> convex(Dinic &G, int S, int T, F fee) {
	auto ans = G.aug(S, T, 1);
	if (ans[0]) {
		for (int x = T; x != S;) {
			int id = G.pre[x], j = id / 2 * 2;
			int f = G.e[j ^ 1].cap;
			if (G.e[j].cap) {
				G.e[j].cost = fee(j, f + 1);
			}
			if (f) {
				G.e[j ^ 1].cost = -fee(j, f);
			}
			x = G.e[id ^ 1].x;
		}
	}
	return ans;
}
