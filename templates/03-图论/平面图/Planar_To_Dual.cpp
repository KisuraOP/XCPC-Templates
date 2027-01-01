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
	using E = array<int, 2>;
	int cnt = 1, rt = 1;
	vector<vector<int>> face, Adj;

	Planar2Dual(auto &a, vector<vector<int>> adj) : face(2) {
		auto less = [&](int u, int v) {
			return a[u] < a[v];
		};
		auto crs = [&](int u, int v, int w) {
			return (a[v].x - a[u].x) * (a[w].y - a[u].y) - (a[v].y - a[u].y) * (a[w].x - a[u].x);
		};
		vector<int> ord;
		map<E, int> nxt, id;
		int n = a.size() - 1;
		for (int u = 1; u <= n; u++) {
			if (adj[u].empty()) {
				continue;
			}
			ord.push_back(u);
			auto ang = [&](int v, int w) {
				return less(u, v) != less(u, w) ? less(v, u) : crs(u, v, w) < 0;
			};
			sort(adj[u].begin(), adj[u].end(), ang);
			int lst = adj[u].back();
			for (auto v : adj[u]) {
				nxt[{lst, u}] = v;
				lst = v;
			}
		}
		auto cmp = [&](E p, E q) {
			auto [u, v] = p;
			auto [x, y] = q;
			if (u == x) {
				return crs(u, v, y) > 0;
			}
			return less(u, x) ? crs(u, v, x) > 0 : crs(x, y, u) < 0;
		};
		set<E, decltype(cmp)> st(cmp);
		sort(ord.begin(), ord.end(), less);
		for (auto u : ord) {
			for (auto v : adj[u]) {
				if (less(v, u)) {
					st.erase({v, u});
					continue;
				}
				auto it = st.insert({u, v}).first;
				if (id[{u, v}]) {
					continue;
				}
				int f;
				if (v == adj[u].front()) {
					f = it == st.begin() ? rt : id[*prev(it)];
				} else {
					f = ++cnt;
					face.emplace_back();
				}
				int x = u, y = v;
				while (!id[{x, y}]) {
					id[{x, y}] = f;
					face[f].push_back(x);
					int z = nxt[{x, y}];
					x = y;
					y = z;
				}
			}
		}
		Adj.resize(cnt + 1);
		for (auto [e, f] : id) {
			auto [u, v] = e;
			Adj[f].push_back(id[{v, u}]);
		}
		for (auto &v : Adj) {
			sort(v.begin(), v.end());
			v.erase(unique(v.begin(), v.end()), v.end());
		}
	}
};
