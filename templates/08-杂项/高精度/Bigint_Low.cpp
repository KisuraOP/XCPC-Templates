/*
Big 按十进制低位在前存储非负整数，零为 {0}，无多余前导零。b 为非负整数。

add(a, b)、add(a, -b) 分别求和、差，减法要求 a >= b。
mul(a, b)、div(a, b)、rem(a, b) 分别求积、商、余数，除法和取余要求 b > 0。
rem 返回 int，其余返回 Big。

n 为 a 的位数，时间复杂度 O(n)。
*/
using Big = vector<int>;
using i128 = __int128;

void fix(Big &a, i128 t = 0) {
	while (t) {
		a.push_back(t % 10);
		t /= 10;
	}
	while (a.size() > 1 && !a.back()) {
		a.pop_back();
	}
}

Big add(Big a, int b) {
	int t = 0;
	for (auto &x : a) {
		if (!b && !t) {
			break;
		}
		x += t + b % 10;
		t = x < 0 ? -1 : x / 10;
		x -= t * 10;
		b /= 10;
	}
	fix(a, b + t);
	return a;
}

Big mul(Big a, int b) {
	i128 t = 0;
	for (auto &x : a) {
		t += (i128)x * b;
		x = t % 10;
		t /= 10;
	}
	fix(a, t);
	return a;
}

Big div(Big a, int b) {
	i128 t = 0;
	for (int i = a.size() - 1; i >= 0; i--) {
		t = t * 10 + a[i];
		a[i] = t / b;
		t %= b;
	}
	fix(a);
	return a;
}

int rem(const Big &a, int b) {
	i128 t = 0;
	for (int i = a.size() - 1; i >= 0; i--) {
		t = (t * 10 + a[i]) % b;
	}
	return t;
}
