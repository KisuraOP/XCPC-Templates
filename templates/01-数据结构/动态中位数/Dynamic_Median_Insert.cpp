/*
Node t;

t.insert(x);
插入数 x。

int res = t.get();
返回排序后第 (n + 1) / 2 个数，除法向下取整。
*/

struct Node {
	priority_queue<int> a;
	priority_queue<int, vector<int>, greater<int>> b;
	void insert(int x) {
		a.push(x);
		b.push(a.top());
		a.pop();
		if (a.size() < b.size()) {
			a.push(b.top());
			b.pop();
		}
	}
	int get() {
		return a.top();
	}
};
