/*
旋转卡壳（Rotating_Calipers.cpp）
Rotating_Calipers.cpp
└─ Point.cpp：P（-、<、==）、T、dis2、len

p 为逆时针凸多边形，T = double 时注意精度问题。
diameter(p) 返回直径平方，width(p) 返回最小宽度。
calipers(p) 同时返回 {直径平方, 最小宽度}。
时间复杂度 O(n)。
*/
pair<T, double> calipers(vector<P> &p) {
	int n = p.size();
	if (n < 2) {
		return {0, 0};
	}
	auto [lo, hi] = minmax_element(p.begin(), p.end());
	T d = dis2(*lo, *hi);
	double w = numeric_limits<double>::max();
	int j = 1;
	for (int i = 0; i < n; i++) {
		P a = p[i], b = p[(i + 1) % n];
		if (a == b) {
			continue;
		}
		P e = b - a;
		auto det = [&](P u, P v) -> T {
			using R = __float128;
			return (R(b.x) - a.x) * (R(v.y) - u.y) - (R(b.y) - a.y) * (R(v.x) - u.x);
		};
		while (true) {
			P x = p[j % n];
			d = max({d, dis2(a, x), dis2(b, x)});
			if (j + 1 >= i + n || det(x, p[(j + 1) % n]) < 0) {
				w = min(w, det(a, x) / len(e));
				break;
			}
			j++;
		}
	}
	return {d, *lo == *hi ? 0 : w};
}

T diameter(vector<P> &p) {
	return calipers(p).first;
}

double width(vector<P> &p) {
	return calipers(p).second;
}
