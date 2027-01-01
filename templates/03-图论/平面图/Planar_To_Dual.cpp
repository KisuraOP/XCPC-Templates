/*
Planar2Dual g(a, adj)，点和面均从 1 编号。
a 为整数坐标，adj 为无重边的无向直线平面图，可不连通。
cnt 为面数，rt 为无限面编号。
face[i] 为面 i 的边界点，多个边界依次拼接。
Adj[i] 为去重后的邻面，桥对应自环。
时间复杂度 O(n + m log n)。
*/
struct P {
	int x = 0, y = 0;
	bool operator < (P p) const {
		return tie(x, y) < tie(p.x, p.y);
	}
};

struct Planar2Dual {
	using E = pair<int, int>;
	int n, cnt = 1, rt = 1;
	vector<P> a;
	vector<vector<int>> adj, face, Adj;

	int crs(int u, int v, int w) {
		return (a[v].x - a[u].x) * (a[w].y - a[u].y) - (a[v].y - a[u].y) * (a[w].x - a[u].x);
	}
	Planar2Dual(const vector<P> &_a, const vector<vector<int>> &_adj) : n(_a.size() - 1), a(_a), adj(_adj), face(2) {
		vector<int> ord, ext(n + 1);
		map<E, int> nxt, vis;
		for (int u = 1; u <= n; u++) {
			if (adj[u].empty()) {
				continue;
			}
			ord.push_back(u);
			auto half = [&](int v) {
				return a[v].y > a[u].y || (a[v].y == a[u].y && a[v].x > a[u].x);
			};
			auto ang = [&](int v, int w) {
				return half(v) != half(w) ? half(v) : crs(u, v, w) > 0;
			};
			sort(adj[u].begin(), adj[u].end(), ang);
			int last = adj[u].back();
			for (auto v : adj[u]) {
				nxt[{v, u}] = last;
				last = v;
			}
		}
		vector<vector<int>> path(1);
		for (auto x : ord) {
			for (auto y : adj[x]) {
				if (vis[{x, y}]) {
					continue;
				}
				int i = path.size(), l = x;
				bool outer = false;
				path.emplace_back();
				int u = x, v = y;
				while (!vis[{u, v}]) {
					vis[{u, v}] = i;
					path[i].push_back(u);
					int w = nxt[{u, v}];
					if (a[v] < a[l]) {
						l = v;
						outer = false;
					}
					if (v == l && crs(v, w, u) <= 0) {
						outer = true;
					}
					u = v;
					v = w;
				}
				if (outer) {
					ext[l] = i;
				}
			}
		}
		auto cmp = [&](E p, E q) {
			auto [u, v] = p;
			auto [x, y] = q;
			if (u == x) {
				return crs(u, v, y) > 0;
			}
			return a[u] < a[x] ? crs(u, v, x) > 0 : crs(x, y, u) < 0;
		};
		set<E, decltype(cmp)> st(cmp);
		auto less = [&](int u, int v) {
			return a[u] < a[v];
		};
		sort(ord.begin(), ord.end(), less);
		int m = path.size();
		vector<int> root(m), id(m);
		iota(root.begin(), root.end(), 0);
		for (auto u : ord) {
			if (ext[u]) {
				auto it = st.lower_bound({u, u});
				root[ext[u]] = it == st.begin() ? 0 : root[vis[*prev(it)]];
			}
			for (auto v : adj[u]) {
				if (a[v] < a[u]) {
					st.erase({v, u});
				}
			}
			for (auto v : adj[u]) {
				if (a[u] < a[v]) {
					st.insert({u, v});
				}
			}
		}
		id[0] = rt;
		for (int i = 1; i < m; i++) {
			int r = root[i];
			if (!id[r]) {
				id[r] = ++cnt;
				face.emplace_back();
			}
			id[i] = id[r];
			auto &f = face[id[i]];
			f.insert(f.end(), path[i].begin(), path[i].end());
		}
		Adj.resize(cnt + 1);
		for (auto [e, i] : vis) {
			auto [u, v] = e;
			Adj[id[i]].push_back(id[vis[{v, u}]]);
		}
		for (auto &v : Adj) {
			sort(v.begin(), v.end());
			v.erase(unique(v.begin(), v.end()), v.end());
		}
	}
};
