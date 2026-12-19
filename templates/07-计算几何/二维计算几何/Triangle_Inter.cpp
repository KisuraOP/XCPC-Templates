/*
三角形严格相交（Triangle_Inter.cpp）
Triangle_Inter.cpp
└─ Point.cpp：P（-）、cross、sgn

tri_cross(a, b) 返回两三角形是否严格相交。

T = double 时注意精度问题。
*/
bool tri_cross(array<P, 3> a, array<P, 3> b) {
	for (int k = 0; k < 2; k++) {
		int s = sgn(cross(a[1] - a[0], a[2] - a[0]));
		if (!s) {
			return false;
		}
		if (s < 0) {
			swap(a[1], a[2]);
		}
		for (int i = 0; i < 3; i++) {
			bool ok = false;
			for (auto x : b) {
				ok |= sgn(cross(a[(i + 1) % 3] - a[i], x - a[i])) > 0;
			}
			if (!ok) {
				return false;
			}
		}
		swap(a, b);
	}
	return true;
}
