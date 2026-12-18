/*
Node t;

t.insert(x);
插入数 x。

t.erase(x);
删除数 x。

int res = t.get();
返回排序后第 (n + 1) / 2 个数，除法向下取整。
*/

struct Node {
	multiset<int> a, b;
	void update() {
		if (a.size() > b.size() + 1) {
			b.insert(a.extract(prev(a.end())));
		}
		if (b.size() > a.size()) {
			a.insert(b.extract(b.begin()));
		}
	}
	void insert(int x) {
		if (b.empty() || x <= *b.begin()) {
			a.insert(x);
		} else {
			b.insert(x);
		}
		update();
	}
	void erase(int x) {
		if (a.extract(x).empty()) {
			b.extract(x);
		}
		update();
	}
	int get() {
		return *a.rbegin();
	}
};
