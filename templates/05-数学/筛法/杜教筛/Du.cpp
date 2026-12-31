/*
Du t{s, G, H};
s 为 f 的前缀和，s[0] = 0。
G(x)、H(x) 分别返回辅助函数 g 和 f*g 的前缀和，要求 g(1) = 1。

t.sum(n);
返回 f 在 [1, n] 的和。
*/
constexpr int mod = 998244353;
template<class G, class H>
struct Du {
	vector<int> s;
	G g;
	H h;
	unordered_map<int, int> mp{};
	int b = s.size() - 1;

	int sum(int n) {
		if (n <= b) {
			return s[n];
		}
		if (auto it = mp.find(n); it != mp.end()) {
			return it->second;
		}
		int ans = h(n) % mod;
		for (int l = 2, r; l <= n; l = r + 1) {
			int x = n / l;
			r = n / x;
			ans = (ans - (g(r) - g(l - 1)) % mod * sum(x)) % mod;
		}
		return mp[n] = (ans + mod) % mod;
	}
};
