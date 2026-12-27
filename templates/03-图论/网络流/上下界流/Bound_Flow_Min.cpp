/*
依赖 Bound_Flow.cpp。

auto [ok, flow] = minfl(t, s, f);
求 s 到 f 的有源汇最小流（flow 可为负），无解时 ok = 0，有解时可用 t.get(id) 读取方案。
*/
array<int, 2> minfl(BFlow &t, int s, int f) {
	if (!t.work(s, f)) {
		return {0, 0};
	}
	t.val -= t.g.dinic(f, s);
	return {1, t.val};
}
