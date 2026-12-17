/*
vector<array<int, 3>> ans = dmst(n, rt, e);
点编号 1..n，根为 rt，e[i] = (w, x, y) 表示 x -> y。
返回 n - 1 条边，无解返回空 vector。
时间复杂度 O(m log n)。
*/
using i128 = __int128;
vector<array<int, 3>> dmst(int n, int rt, vector<array<int, 3>> e) {
	int m = e.size();
	vector<i128> w(m + 1), tg(m + 1);
	vector<int> l(m + 1), r(m + 1), ds(m + 1);
	auto add = [&](int x, i128 v) {
		if (x) {
			w[x] += v;
			tg[x] += v;
		}
	};
	auto down = [&](int x) {
		if (tg[x]) {
			add(l[x], tg[x]);
			add(r[x], tg[x]);
			tg[x] = 0;
		}
	};
	auto merge = [&](auto self, int x, int y) -> int {
		if (!x || !y) {
			return x | y;
		}
		if (w[x] > w[y]) {
			swap(x, y);
		}
		down(x);
		r[x] = self(self, r[x], y);
		if (ds[l[x]] < ds[r[x]]) {
			swap(l[x], r[x]);
		}
		ds[x] = ds[r[x]] + 1;
		return x;
	};
	auto pop = [&](int x) {
		down(x);
		return merge(merge, l[x], r[x]);
	};
	vector<int> h(2 * n + 1);
	for (int i = 1; i <= m; i++) {
		w[i] = e[i - 1][0];
		h[e[i - 1][2]] = merge(merge, h[e[i - 1][2]], i);
	}
	vector<int> uf(2 * n + 1);
	iota(uf.begin(), uf.end(), 0);
	auto find = [&](auto self, int x) -> int {
		return uf[x] == x ? x : uf[x] = self(self, uf[x]);
	};
	vector<int> in(2 * n + 1), fa(2 * n + 1), seen(2 * n + 1, -1), pos(2 * n + 1);
	seen[rt] = 0;
	int tot = n;
	vector<int> st;
	for (int s = 1; s <= n; s++) {
		if (seen[s] >= 0) {
			continue;
		}
		st.clear();
		st.push_back(s);
		seen[s] = s;
		while (!st.empty()) {
			int u = st.back();
			while (h[u] && find(find, e[h[u] - 1][1]) == u) {
				h[u] = pop(h[u]);
			}
			if (!h[u]) {
				return {};
			}
			int p = h[u];
			h[u] = pop(h[u]);
			add(h[u], -w[p]);
			in[u] = p;
			int v = find(find, e[p - 1][1]);
			if (seen[v] == s) {
				int k = ++tot;
				for (int z = pos[v], S = st.size(); z < S; z++) {
					int c = st[z];
					h[k] = merge(merge, h[k], h[c]);
					fa[c] = k;
					uf[c] = k;
				}
				seen[k] = s;
				pos[k] = pos[v];
				st.resize(pos[v]);
				st.push_back(k);
			} else if (seen[v] < 0) {
				seen[v] = s;
				pos[v] = st.size();
				st.push_back(v);
			} else {
				break;
			}
		}
	}
	vector<vector<int>> up(__lg(tot) + 1, vector<int>(tot + 1));
	vector<int> dep(tot + 1);
	for (int x = tot; x >= 1; x--) {
		up[0][x] = fa[x];
		dep[x] = dep[fa[x]] + 1;
	}
	for (int j = 1; j <= __lg(tot); j++) {
		for (int x = 1; x <= tot; x++) {
			up[j][x] = up[j - 1][up[j - 1][x]];
		}
	}
	for (int i = tot; i > n; i--) {
		int p = in[i], v = e[p - 1][2];
		int d = dep[v] - dep[i] - 1;
		for (int j = 0; d; j++, d >>= 1) {
			if (d & 1) {
				v = up[j][v];
			}
		}
		in[v] = p;
	}
	vector<array<int, 3>> ans;
	for (int y = 1; y <= n; y++) {
		if (y != rt) {
			ans.push_back(e[in[y] - 1]);
		}
	}
	return ans;
}
