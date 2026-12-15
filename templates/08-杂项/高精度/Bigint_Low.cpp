using i128 = __int128;

void trim(vector<int> &a) {
	while (a.size() > 1 && a.back() == 0) {
		a.pop_back();
	}
}

vector<int> add(vector<int> a, int b) {
	int i = 0;
	while (b) {
		if (i == a.size()) {
			a.push_back(0);
		}
		int t = a[i] + b % 10;
		a[i] = t % 10;
		b = b / 10 + t / 10;
		i++;
	}
	return a;
}

vector<int> sub(vector<int> a, int b) {
	int t = 0;
	for (int i = 0; b || t; i++) {
		a[i] -= t + b % 10;
		if (a[i] < 0) {
			a[i] += 10;
			t = 1;
		} else {
			t = 0;
		}
		b /= 10;
	}
	trim(a);
	return a;
}

vector<int> mul(vector<int> a, int b) {
	i128 t = 0;
	for (int i = 0; i < a.size(); i++) {
		t += (i128)a[i] * b;
		a[i] = t % 10;
		t /= 10;
	}
	while (t) {
		a.push_back(t % 10);
		t /= 10;
	}
	trim(a);
	return a;
}

vector<int> div(const vector<int> &a, int b) {
	i128 t = 0;
	vector<int> c;
	for (int i = a.size() - 1; i >= 0; i--) {
		t = t * 10 + a[i];
		c.push_back(t / b);
		t %= b;
	}
	reverse(c.begin(), c.end());
	trim(c);
	return c;
}

int rem(const vector<int> &a, int b) {
	i128 t = 0;
	for (int i = a.size() - 1; i >= 0; i--) {
		t = (t * 10 + a[i]) % b;
	}
	return t;
}
