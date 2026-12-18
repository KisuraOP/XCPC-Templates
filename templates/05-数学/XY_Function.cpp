/*
bool ok = func(a, b, c);
ok 判断方程 ax + by = c 有无整数解。
若有解，num_x 为正整数解的数量。
min_x、max_x 为 x 的最小、最大正整数解；min_y、max_y 对应 y。
*/
int max_x, max_y, min_x, min_y, num_x;
bool func(int a, int b, int c) {
	auto exgcd = [&](auto self, int a, int b, int &d, int &x, int &y) -> void {
		if (!b) {
			d = a;
			x = 1;
			y = 0;
		} else {
			self(self, b, a % b, d, y, x);
			y -= x * (a / b);
		}
	};
	int d, x, y;
	exgcd(exgcd, a, b, d, x, y);
	if (c % d) {
		return false;
	}
	int tx = b / d, ty = a / d;
	x = (x * (c / d) % tx + tx) % tx;
	min_x = x ? x : tx;
	y = (c - a * min_x) / b;
	min_y = (y % ty + ty) % ty;
	if (!min_y) {
		min_y = ty;
	}
	num_x = y > 0 ? (y - 1) / ty + 1 : 0;
	max_x = num_x ? min_x + (num_x - 1) * tx : -1;
	max_y = num_x ? y : -1;
	return true;
}