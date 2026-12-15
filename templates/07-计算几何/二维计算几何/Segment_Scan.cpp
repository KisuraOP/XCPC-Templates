/*
线段相交扫描（Segment_Scan.cpp）
依赖 Point.cpp、Line.cpp。
需 T = double。

segs_inter(seg) 返回线段集合中是否存在两条相交的线段。
复杂度 O(n log n)。
*/
bool segs_inter(vector<S> seg) {
	int n = seg.size();
	if (n < 2) {
		return false;
	}
	struct E {
		T x;
		int id, t;
	};
	vector<E> ev;
	for (int i = 0; i < n; i++) {
		S s = seg[i];
		if (sgn(s.a.x - s.b.x) == 0) {
			T xm = (s.a.x + s.b.x) / 2;
			if (s.a.y > s.b.y) {
				swap(s.a, s.b);
			}
			s = S(P(xm, s.a.y), P(xm, s.b.y));
			seg[i] = s;
			ev.push_back({xm, i, 2});
		} else {
			if (sgn(s.a.x - s.b.x) > 0) {
				swap(s.a, s.b);
			}
			seg[i] = s;
			ev.push_back({s.a.x, i, 0});
			ev.push_back({s.b.x, i, 1});
		}
	}
	sort(ev.begin(), ev.end(), [](E a, E b) {
		return a.x < b.x;
	});
	T curx = 0;
	auto yat = [&](S s) -> T {
		return s.a.y + (s.b.y - s.a.y) * (curx - s.a.x) / (s.b.x - s.a.x);
	};
	auto cmp = [&](S u, S v) -> bool {
		T yu = yat(u), yv = yat(v);
		if (yu != yv) {
			return yu < yv;
		}
		T ku = (u.b.y - u.a.y) * (v.b.x - v.a.x);
		T kv = (v.b.y - v.a.y) * (u.b.x - u.a.x);
		if (ku != kv) {
			return ku > kv;
		}
		if (u.a.x != v.a.x) {
			return u.a.x < v.a.x;
		}
		if (u.a.y != v.a.y) {
			return u.a.y < v.a.y;
		}
		if (u.b.x != v.b.x) {
			return u.b.x < v.b.x;
		}
		return u.b.y < v.b.y;
	};
	using St = set<S, decltype(cmp)>;
	St st(cmp);
	vector<St::iterator> pos(n);
	auto bad = [](S u, S v) {
		return seg_inter(u, v) != 0;
	};
	int ne = ev.size();
	for (int l = 0; l < ne; ) {
		T x0 = ev[l].x;
		int r = l;
		while (r < ne && sgn(ev[r].x - x0) == 0) {
			r++;
		}
		curx = (x0 + ev[r - 1].x) / 2;
		for (int i = l; i < r; i++) {
			if (ev[i].t != 0) {
				continue;
			}
			S s = seg[ev[i].id];
			auto it = st.lower_bound(s);
			if (it != st.end() && bad(s, *it)) {
				return true;
			}
			if (it != st.begin() && bad(s, *prev(it))) {
				return true;
			}
			pos[ev[i].id] = st.insert(it, s);
		}
		vector<int> vs;
		for (int i = l; i < r; i++) {
			if (ev[i].t == 2) {
				vs.push_back(ev[i].id);
			}
		}
		sort(vs.begin(), vs.end(), [&](int i, int j) {
			return seg[i].a.y < seg[j].a.y;
		});
		int m = vs.size();
		bool first = true;
		T maxy = 0;
		for (int i = 0; i < m; i++) {
			S s = seg[vs[i]];
			if (!first && sgn(s.a.y - maxy) <= 0) {
				return true;
			}
			if (first || sgn(s.b.y - maxy) > 0) {
				maxy = s.b.y;
			}
			first = false;
		}
		for (int i = 0; i < m; i++) {
			S s = seg[vs[i]];
			S probe(P(curx, s.a.y), P(curx + 1, s.a.y));
			auto it = st.lower_bound(probe);
			for (int k = 0; k < 2 && it != st.end(); k++, it++) {
				if (bad(s, *it)) {
					return true;
				}
			}
			it = st.lower_bound(probe);
			for (int k = 0; k < 2 && it != st.begin(); k++) {
				it--;
				if (bad(s, *it)) {
					return true;
				}
			}
		}
		for (int i = l; i < r; i++) {
			if (ev[i].t != 1) {
				continue;
			}
			int id = ev[i].id;
			auto it = pos[id];
			auto nx = next(it);
			bool hp = it != st.begin();
			auto pv = hp ? prev(it) : st.end();
			st.erase(it);
			if (hp && nx != st.end() && bad(*pv, *nx)) {
				return true;
			}
		}
		l = r;
	}
	return false;
}
