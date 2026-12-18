// 依赖 SAM.cpp。
int getLCS(string s, string t) {
	SAM G;
	for (int i = 0, p = 1; i < s.size(); i++) {
		p = G.extend(p, s[i] - 'a');
	}
	int len = 0, res = 0;
	for (int i = 0, p = 1; i < t.size(); i++) {
		int c = t[i] - 'a';
		while (p && !G.next(p, c)) {
			p = G.link(p);
			len = G.len(p);
		}
		p = G.next(p, c);
		len++;
		res = max(res, len);
	}
	return res;
}

