/*
三角形严格相交（Triangle_Inter.cpp）
依赖 Point.cpp、Line.cpp。

tri_cross(a, b) 返回两三角形是否严格相交。

T = double 时注意精度问题。
*/
bool tri_cross(array<P, 3> a, array<P, 3> b) {
	int sa = sgn(cross(a[1] - a[0], a[2] - a[0]));
	int sb = sgn(cross(b[1] - b[0], b[2] - b[0]));
	if (sa == 0 || sb == 0) {
		return false;
	}
	if (sa < 0) {
		swap(a[1], a[2]);
	}
	if (sb < 0) {
		swap(b[1], b[2]);
	}
	for (int k = 0; k < 2; k++) {
		for (int i = 0; i < 3; i++) {
			bool ok = false;
			for (int j = 0; j < 3; j++) {
				ok |= sgn(cross(a[(i + 1) % 3] - a[i], b[j] - a[i])) > 0;
			}
			if (!ok) {
				return false;
			}
		}
		swap(a, b);
	}
	return true;
}
