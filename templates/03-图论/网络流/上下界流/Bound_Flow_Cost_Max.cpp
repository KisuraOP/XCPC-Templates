/*
依赖 Bound_Flow_Cost.cpp。

auto [ok, flow, cost] = maxfl(G, s, t);
求 s 到 t 的有源汇最小费用最大流（flow 可为负），无解时 ok = 0，有解时可用 G.get(id) 读取方案。
时间复杂度 O(nm + k(n + m log m))，k 为 Dijkstra 次数。
*/
array<int, 3> maxfl(BCFlow &G, int s, int t) {
	if (!G.work(s, t)) {
		return {};
	}
	auto [f, c] = G.g.dinic(s, t, LLONG_MAX);
	G.val += f;
	G.cost += c;
	return {1, G.val, G.cost};
}
