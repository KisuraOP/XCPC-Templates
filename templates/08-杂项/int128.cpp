istream &operator>>(istream &is, __int128 &n) {
	string s;
	is >> s;
	n = 0;
	for (int i = s[0] == '-'; i < s.size(); i++) {
		n = n * 10 - (s[i] - '0');
	}
	if (s[0] != '-') {
		n = -n;
	}
	return is;
}
ostream &operator<<(ostream &os, __int128 n) {
	if (n < 0) {
		os << '-';
	} else {
		n = -n;
	}
	string s;
	do {
		s += char('0' - n % 10);
		n /= 10;
	} while (n);
	reverse(s.begin(), s.end());
	return os << s;
}
