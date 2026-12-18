/*
CRT t;

t.add(a, m);
加入同余条件 x \equiv a \pmod{m}。

int ans = t.calc();
返回答案。
*/
int exgcd(int a, int b, int &x, int &y) {
	if (!b) {
		x = 1;
		y = 0;
		return 0;
	}
	exgcd(b, a % b, y, x);
	y -= x * (a / b);
	return (x % b + b) % b;
}
int inv(int x, int m) {
	int t1, t2;
	return exgcd(x, m, t1, t2);
}

struct CRT {
	int A = 0, M = 1;
	void add(int a, int m) {
		if (A == inf) {
			return;
		}
		int d = __gcd(M, m);
		if ((a - A) % d) {
			A = inf;
			return;
		}
		m /= d;
		int t = (a - A) / d % m * inv(M / d, m) % m;
		A += (t + m) % m * M;
		M *= m;
	}
	int calc() {
		return A;
	}
};