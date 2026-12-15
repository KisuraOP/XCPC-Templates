/*
多边形（Polygon.cpp）
依赖 Point.cpp。

多边形用 vector<P> 表示，首尾不重复，方向不限。

area2(p) 有向面积的两倍
area(p) 非负面积
perim(p) 周长

T = double 时注意精度问题。
*/
T area2(vector<P> p) {
	T s = 0;
	int n = p.size();
	for (int i = 0; i < n; i++) {
		s += cross(p[i], p[(i + 1) % n]);
	}
	return s;
}

double area(vector<P> p) {
	return fabsl(area2(p)) / 2;
}

double perim(vector<P> p) {
	double s = 0;
	int n = p.size();
	for (int i = 0; i < n; i++) {
		s += dis(p[i], p[(i + 1) % n]);
	}
	return s;
}
