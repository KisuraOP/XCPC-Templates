/*
从 s 出发的单源最短路，允许负权边：

	spfa(s);
	dis[x] == inf 表示 x 不可达；
	dis[x] == -inf 表示最短路为负无穷；
	其余表示 s -> x 的最短路。

时间复杂度最坏 O(nm)。
*/
vector<int> dis(n + 2), num(n + 2);
vector<bool> vis(n + 2);
auto spfa = [&] (int s) {
	dis.assign(n + 2, inf);
	num.assign(n + 2, 0);
	vis.assign(n + 2, 0);
	dis[s] = 0;
	vis[s] = true;
	queue<int> q;
	q.push(s);
	num[s]++;
	while (!q.empty()) {
		int x = q.front();
		q.pop();
		vis[x] = false;
		for (auto [y, z] : adj[x]) {
			if (dis[y] <= dis[x] + z) {
				continue;
			}
			dis[y] = dis[x] + z;
			if (vis[y]) {
				continue;
			}
			if (++num[y] > n) {
				dis[y] = -inf;
			} else {
				vis[y] = true;
				q.push(y);
			}
		}
	}
	for (int i = 1; i <= n; i++) {
		if (dis[i] == -inf) {
			q.push(i);
		}
	}
	while (!q.empty()) {
		int x = q.front();
		q.pop();
		for (auto [y, z] : adj[x]) {
			if (dis[y] != -inf) {
				dis[y] = -inf;
				q.push(y);
			}
		}
	}
};
