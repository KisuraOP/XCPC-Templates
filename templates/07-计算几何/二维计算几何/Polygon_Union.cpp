/*
多边形面积并（Polygon_Union.cpp）
依赖 Point.cpp、Line.cpp。
需 T = double。

area_union(pg) 返回 ans，ans[i] 为至少被 i+1 个多边形覆盖的面积。
复杂度 O(E^2 log E)，E 为总边数。
*/
vector<double> area_union(vector<vector<P>> pg) {
	int n = pg.size();
	vector<double> ans(n);
	P base(0, 0);
	bool has = false;
	for (auto &v : pg) {
		for (P &x : v) {
			if (!has) {
				base = x;
				has = true;
			}
			x = x - base;
		}
	}
	for (int i = 0; i < n; i++) {
		int m = pg[i].size();
		T a2 = 0;
		for (int k = 0; k < m; k++) {
			a2 += cross(pg[i][k] - pg[i][0], pg[i][(k + 1) % m] - pg[i][0]);
		}
		int o = sgn(a2);
		if (o == 0) {
			pg[i].clear();
		} else if (o < 0) {
			reverse(pg[i].begin(), pg[i].end());
		}
	}
	struct Seg {
		P a, b;
		bool up;
	};
	struct Ev {
		T t;
		P p;
		int d;
	};
	vector<vector<Seg>> segs(n);
	for (int i = 0; i < n; i++) {
		int m = pg[i].size();
		for (int k = 0; k < m; k++) {
			P a = pg[i][k], b = pg[i][(k + 1) % m];
			if (len(b - a) <= eps) {
				continue;
			}
			L le(a, b);
			vector<Ev> ev = {{0, a, 0}, {1, b, 0}};
			for (int j = 0; j < n; j++) {
				if (j == i) {
					continue;
				}
				int mj = pg[j].size();
				for (int l = 0; l < mj; l++) {
					P u = pg[j][l], v = pg[j][(l + 1) % mj];
					if (len(v - u) <= eps) {
						continue;
					}
					int ca = side(le, u), cb = side(le, v);
					if (ca == 0 && cb == 0) {
						ev.push_back({0, u, 0});
						ev.push_back({0, v, 0});
					} else if (ca < 0 && cb >= 0) {
						ev.push_back({0, cb == 0 ? v : line_inter(le, L(u, v)), -1});
					} else if (ca >= 0 && cb < 0) {
						ev.push_back({0, ca == 0 ? u : line_inter(le, L(u, v)), 1});
					}
				}
			}
			P dir = b - a;
			T dd = dot(dir, dir), elen = len(dir);
			int sz = ev.size();
			for (int l = 0; l < sz; l++) {
				ev[l].t = dot(ev[l].p - a, dir) / dd;
			}
			sort(ev.begin(), ev.end(), [](Ev x, Ev y) {
				return x.t < y.t;
			});
			vector<Ev> g;
			for (int l = 0; l < sz; ) {
				int r = l + 1;
				while (r < sz && fabsl(ev[r].t - ev[l].t) * elen <= eps) {
					r++;
				}
				P s;
				int d = 0;
				for (int q = l; q < r; q++) {
					s = s + ev[q].p;
					d += ev[q].d;
				}
				s = s / (r - l);
				T t = (ev[l].t + ev[r - 1].t) / 2;
				if (fabsl(t) * elen <= eps) {
					s = a;
					t = 0;
				} else if (fabsl(1 - t) * elen <= eps) {
					s = b;
					t = 1;
				}
				g.push_back({t, s, d});
				l = r;
			}
			int sum = 0;
			int ng = g.size();
			for (int l = 0; l + 1 < ng; l++) {
				sum += g[l].d;
				if (sum >= 0 && sum < n && g[l].t >= 0 && g[l + 1].t <= 1 && g[l].t < g[l + 1].t) {
					segs[sum].push_back({g[l].p, g[l + 1].p, false});
				}
			}
		}
	}
	double CELL = 4 * eps;
	auto cell = [&](T z) {
		return (int)floorl(z / CELL);
	};
	for (int i = 0; i < n; i++) {
		auto &v = segs[i];
		int m = v.size();
		vector<int> fa(m), rep(m, -1);
		iota(fa.begin(), fa.end(), 0);
		auto find = [&](auto self, int x) -> int {
			return fa[x] == x ? x : fa[x] = self(self, fa[x]);
		};
		map<pair<int, int>, vector<int>> buck;
		for (int j = 0; j < m; j++) {
			int ax = cell(v[j].a.x), ay = cell(v[j].a.y);
			for (int dx = -1; dx <= 1; dx++) {
				for (int dy = -1; dy <= 1; dy++) {
					auto it = buck.find({ax + dx, ay + dy});
					if (it == buck.end()) {
						continue;
					}
					for (auto k : it->second) {
						bool same = dis(v[j].a, v[k].a) <= eps && dis(v[j].b, v[k].b) <= eps;
						bool rev = dis(v[j].a, v[k].b) <= eps && dis(v[j].b, v[k].a) <= eps;
						if (same || rev) {
							fa[find(find, j)] = find(find, k);
						}
					}
				}
			}
			buck[{ax, ay}].push_back(j);
			int bx = cell(v[j].b.x), by = cell(v[j].b.y);
			if (bx != ax || by != ay) {
				buck[{bx, by}].push_back(j);
			}
		}
		vector<int> bp(m), bm(m), pp(m), pm(m);
		for (int j = 0; j < m; j++) {
			int r = find(find, j);
			if (rep[r] == -1) {
				rep[r] = j;
			}
			int k = rep[r];
			bool same = dis(v[j].a, v[k].a) <= eps && dis(v[j].b, v[k].b) <= eps;
			if (same) {
				if (v[j].up) {
					pp[r]++;
				} else {
					bp[r]++;
				}
			} else {
				if (v[j].up) {
					pm[r]++;
				} else {
					bm[r]++;
				}
			}
		}
		for (int j = 0; j < m; j++) {
			if (rep[j] == -1) {
				continue;
			}
			int k = rep[j];
			int up = (bp[j] > 0 ? 1 : 0) + pp[j];
			int dn = (bm[j] > 0 ? 1 : 0) + pm[j];
			int net = up - dn;
			if (net != 0) {
				ans[i] += cross(v[k].a, v[k].b) * net;
			}
			for (int t = 1; t < bp[j] && i + t < n; t++) {
				segs[i + t].push_back({v[k].a, v[k].b, true});
			}
			for (int t = 1; t < bm[j] && i + t < n; t++) {
				segs[i + t].push_back({v[k].b, v[k].a, true});
			}
		}
	}
	for (int i = 0; i < n; i++) {
		ans[i] = fabsl(ans[i]) / 2;
	}
	return ans;
}
