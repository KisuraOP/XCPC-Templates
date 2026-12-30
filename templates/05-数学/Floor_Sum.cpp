/*
n >= 0，m > 0，a, b 可为负。
时间复杂度 O(log m)。
*/
using i128 = __int128;
int floor_sum(int n, int m, int a, int b) {
	i128 ans = 0;
	while (n) {
		i128 u = a / m - (a % m < 0), v = b / m - (b % m < 0);
		ans += u * n * (n - 1) / 2 + v * n;
		a -= u * m;
		b -= v * m;
		i128 t = (i128)a * n + b;
		n = t / m;
		b = t % m;
		swap(m, a);
	}
	return ans;
}