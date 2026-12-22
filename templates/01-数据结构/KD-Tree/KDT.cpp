/*
KDT<Info, Tag, K, T> t;
坐标类型为 array<T, K>，T 默认为 int。

t.insert(p, v);           插入点 p，点权为 v，重合点分别计入。
t.query(l, r, tag);       对闭区域 [l, r] 施加标记 tag。
auto ans = t.query(l, r); 查询该区域，空集返回 Info{}。

插入平均摊还时间复杂度 O(log^2 n)。
修改、查询时间复杂度 O(log^2 n + n^(1 - 1/K))。
*/
template<class Info, class Tag, int K, class T = int>
struct KDT {
	using P = array<T, K>;
	struct Node {
		P x, mn, mx;
		Info v, sum;
		optional<Tag> tag;
		int l, r, sz;
	};
	vector<Node> tr{1};
	vector<int> id, rt;

	void pull(Node &t) {
		t.sum = t.v + tr[t.l].sum + tr[t.r].sum;
	}
	void apply(int u, Tag v) {
		if (!u) {
			return;
		}
		auto &t = tr[u];
		t.v.apply(v, 1);
		t.sum.apply(v, t.sz);
		if (t.tag) {
			t.tag->apply(v);
		} else {
			t.tag = v;
		}
	}
	void down(Node &t) {
		if (t.tag) {
			apply(t.l, *t.tag);
			apply(t.r, *t.tag);
			t.tag.reset();
		}
	}
	void flush(int u) {
		if (u) {
			auto &t = tr[u];
			down(t);
			flush(t.l);
			flush(t.r);
		}
	}
	int build(int l, int r, int d) {
		if (l == r) {
			return 0;
		}
		int m = (l + r) / 2;
		auto cmp = [&](int i, int j) {
			return tr[i].x[d] < tr[j].x[d];
		};
		nth_element(id.begin() + l, id.begin() + m, id.begin() + r, cmp);
		auto &t = tr[id[m]];
		t.sz = r - l;
		t.l = build(l, m, (d + 1) % K);
		t.r = build(m + 1, r, (d + 1) % K);
		t.mn = t.mx = t.x;
		for (auto u : {t.l, t.r}) {
			if (u) {
				for (int i = 0; i < K; i++) {
					t.mn[i] = min(t.mn[i], tr[u].mn[i]);
					t.mx[i] = max(t.mx[i], tr[u].mx[i]);
				}
			}
		}
		pull(t);
		return id[m];
	}
	void insert(P x, Info v) {
		tr.emplace_back();
		tr.back().x = x;
		tr.back().v = v;
		int n = tr.size() - 1;
		id.push_back(n);
		int len = 1;
		while (!rt.empty() && tr[rt.back()].sz == len) {
			flush(rt.back());
			rt.pop_back();
			len *= 2;
		}
		rt.push_back(build(n - len, n, 0));
	}
	Info query(P l, P r, optional<Tag> v = {}) {
		Info ans{};
		auto dfs = [&](auto self, int u) -> void {
			if (!u) {
				return;
			}
			auto &t = tr[u];
			bool all = true, in = true;
			for (int i = 0; i < K; i++) {
				if (t.mn[i] > r[i] || t.mx[i] < l[i]) {
					return;
				}
				all &= l[i] <= t.mn[i] && t.mx[i] <= r[i];
				in &= l[i] <= t.x[i] && t.x[i] <= r[i];
			}
			if (all) {
				if (v) {
					apply(u, *v);
				} else {
					ans = ans + t.sum;
				}
				return;
			}
			down(t);
			if (in) {
				if (v) {
					t.v.apply(*v, 1);
				} else {
					ans = ans + t.v;
				}
			}
			self(self, t.l);
			self(self, t.r);
			if (v) {
				pull(t);
			}
		};
		for (auto u : rt) {
			dfs(dfs, u);
		}
		return ans;
	}
};
