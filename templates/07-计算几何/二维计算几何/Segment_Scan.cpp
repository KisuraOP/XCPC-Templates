/*
线段相交扫描（Segment_Scan.cpp）
Segment_Scan.cpp
├─ Point.cpp：P（<）、T
└─ Line.cpp：S

segs_inter(seg) 返回是否存在相交的闭线段，含端点和重叠。
T = double 时注意精度问题，按实际坐标判交，不合并相近端点。
时间复杂度 O(n log n)。
*/
bool segs_inter(vector<S> seg) {
	int n = seg.size();
	vector<pair<P, int>> ev;
	for (int i = 0; i < n; i++) {
		auto &[a, b] = seg[i];
		if (b < a) {
			swap(a, b);
		}
		ev.emplace_back(a, i);
		ev.emplace_back(b, i + n);
	}
	sort(ev.begin(), ev.end());
	auto side = [&](int i, P p) -> int {
		auto [a, b] = seg[i];
		if constexpr (is_floating_point_v<T>) {
			T x = (b.x - a.x) * (p.y - a.y), y = (b.y - a.y) * (p.x - a.x);
			if (abs(x - y) > 8 * numeric_limits<T>::epsilon() * (abs(x) + abs(y))) {
				return x > y ? 1 : -1;
			}
		}
		using i128 = __int128;
		using R = conditional_t<is_integral_v<T>, i128, __float128>;
		R x = R(b.x) - a.x, y = R(b.y) - a.y;
		R u = R(p.x) - a.x, v = R(p.y) - a.y;
		R z = x * v - y * u;
		if (is_floating_point_v<T> && z == 0) {
			auto high = [](R a) {
				R t = a * ((1LL << 57) + 1);
				return t - (t - a);
			};
			auto err = [&](R a, R b) {
				R h = high(a), k = high(b);
				R l = a - h, r = b - k;
				return ((h * k - a * b + h * r) + l * k) + l * r;
			};
			z = err(x, v) - err(y, u);
		}
		return (z > 0) - (z < 0);
	};
	auto cmp = [&](int i, int j) {
		P a = seg[i].a, b = seg[j].a;
		return a < b ? side(i, b) > 0 : side(j, a) < 0;
	};
	auto sep = [&](int i, int j) {
		return side(i, seg[j].a) * side(i, seg[j].b) > 0;
	};
	auto hit = [&](int i, int j) {
		return !sep(i, j) && !sep(j, i);
	};
	set<int, decltype(cmp)> s(cmp);
	vector<decltype(s)::iterator> pos(n);
	for (auto [p, i] : ev) {
		if (i < n) {
			auto [it, ok] = s.insert(i);
			pos[i] = it;
			if (!ok || (it != s.begin() && hit(*prev(it), i)) || (next(it) != s.end() && hit(i, *next(it)))) {
				return true;
			}
		} else {
			auto it = pos[i - n];
			if (it != s.begin() && next(it) != s.end() && hit(*prev(it), *next(it))) {
				return true;
			}
			s.erase(it);
		}
	}
	return false;
}
