// 区域点权加，区域点权和
struct Tag {
	int add;
	void apply(Tag t) {
		add += t.add;
	}
};
struct Info {
	int sum = 0;
	Info operator+(Info b) {
		return {sum + b.sum};
	}
	void apply(Tag t, int sz) {
		sum += t.add * sz;
	}
};

// 区域点权加，区域求最大最小值
struct Info {
	int mx = LLONG_MIN, mn = LLONG_MAX;
	Info operator+(Info b) {
		return {max(mx, b.mx), min(mn, b.mn)};
	}
	void apply(Tag t, int) {
		mx += t.add;
		mn += t.add;
	}
};

// 区域点权赋值，区域求和
struct Tag {
	int v;
	void apply(Tag t) {
		v = t.v;
	}
};
struct Info {
	int sum = 0;
	Info operator+(Info b) {
		return {sum + b.sum};
	}
	void apply(Tag t, int sz) {
		sum = t.v * sz;
	}
};

// 区域点权赋值，区域求最大值
struct Info {
	int mx = LLONG_MIN;
	Info operator+(Info b) {
		return {max(mx, b.mx)};
	}
	void apply(Tag t, int) {
		mx = t.v;
	}
};

// 区域点权乘法 + 加法，区域求和
struct Tag {
	int mul, add;
	void apply(Tag t) {
		mul = mul * t.mul % mod;
		add = (add * t.mul + t.add) % mod;
	}
};
struct Info {
	int sum;
	Info(int x = 0) : sum(x % mod) {}
	Info operator+(Info b) {
		return {sum + b.sum};
	}
	void apply(Tag t, int sz) {
		sum = (sum * t.mul % mod + t.add * sz % mod) % mod;
	}
};

// 区域按位异或，区域求和
struct Tag {
	int v;
	void apply(Tag t) {
		v ^= t.v;
	}
};
struct Info {
	int cnt[64] = {};
	Info(int x = 0) {
		for (int i = 0; i < 64; i++) {
			cnt[i] = x >> i & 1;
		}
	}
	Info operator+(Info &b) {
		Info res;
		for (int i = 0; i < 64; i++) {
			res.cnt[i] = cnt[i] + b.cnt[i];
		}
		return res;
	}
	void apply(Tag t, int sz) {
		for (int i = 0; i < 64; i++) {
			if (t.v >> i & 1) {
				cnt[i] = sz - cnt[i];
			}
		}
	}
	int get_sum() {
		int sum = -cnt[63];
		for (int i = 62; i >= 0; i--) {
			sum = (sum + cnt[i] / 2) * 2 + cnt[i] % 2;
		}
		return sum;
	}
};