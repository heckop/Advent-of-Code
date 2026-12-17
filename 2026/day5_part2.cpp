#include <bits/stdc++.h>
using namespace std;

#define int long long

enum class Kind { Append, Mul, Div, Replace, Oct, Bksp };

struct Button {
	Kind kind;
	string a;
	string b;
	int num = 0;
};

vector<string> raw_tokens;

void read() {
	string tok;
	while (cin >> tok) {
		raw_tokens.push_back(tok);
	}
}

Button parse_button(const string& raw) {
	string s = raw;
	if (s.size() >= 2 && s.front() == '[' && s.back() == ']') {
		s = s.substr(1, s.size() - 2);
	}

	if (s == "oct") return {Kind::Oct, "", "", 0};
	if (s == "bksp") return {Kind::Bksp, "", "", 0};

	auto arrow = s.find("->");
	if (arrow != string::npos) {
		return {Kind::Replace, s.substr(0, arrow), s.substr(arrow + 2), 0};
	}

	if (!s.empty() && s[0] == '*') {
		return {Kind::Mul, "", "", stoll(s.substr(1))};
	}
	if (!s.empty() && s[0] == '/') {
		return {Kind::Div, "", "", stoll(s.substr(1))};
	}

	return {Kind::Append, s, "", stoll(s)};
}

int apply_button(int val, const Button& btn) {
	int nxt = val;
	switch (btn.kind) {
		case Kind::Oct: {
			if (val == 0) {
				nxt = 0;
			} else {
				string oct_str;
				int tmp = val;
				while (tmp > 0) {
					oct_str.push_back(char('0' + (tmp % 8)));
					tmp /= 8;
				}
				reverse(oct_str.begin(), oct_str.end());
				nxt = stoll(oct_str);
			}
			break;
		}
		case Kind::Bksp:
			nxt = val / 10;
			break;
		case Kind::Replace: {
			string str = to_string(val);
			string out;
			out.reserve(str.size());
			size_t pos = 0;
			while (pos < str.size()) {
				size_t found = str.find(btn.a, pos);
				if (found == string::npos) {
					out.append(str, pos, string::npos);
					break;
				}
				out.append(str, pos, found - pos);
				out.append(btn.b);
				pos = found + btn.a.size();
			}
			nxt = out.empty() ? 0 : stoll(out);
			break;
		}
		case Kind::Mul:
			nxt = val * btn.num;
			break;
		case Kind::Div:
			nxt = (btn.num == 0) ? 0 : (val / btn.num);
			break;
		case Kind::Append: {
			if (val == 0) nxt = btn.num;
			else nxt = stoll(to_string(val) + btn.a);
			break;
		}
	}

	// Screen safety limit: at most 4 digits (0..9999); otherwise no effect
	if (nxt > 9999) return val;
	return nxt;
}

inline void solve() {
	vector<Button> buttons;
	for (const string& tok : raw_tokens) {
		size_t i = 0;
		while (i < tok.size()) {
			if (tok[i] == '[') {
				size_t end = tok.find(']', i);
				if (end != string::npos) {
					buttons.push_back(parse_button(tok.substr(i, end - i + 1)));
					i = end + 1;
					continue;
				}
			}
			buttons.push_back(parse_button(tok.substr(i)));
			break;
		}
	}

	vector<uint8_t> visited(10000, 0);
	queue<int> q;

	visited[0] = 1;
	q.push(0);

	while (!q.empty()) {
		int cur = q.front();
		q.pop();

		for (const auto& btn : buttons) {
			int nxt = apply_button(cur, btn);
			if (nxt >= 0 && nxt <= 9999 && !visited[nxt]) {
				visited[nxt] = 1;
				q.push(nxt);
			}
		}
	}

	int total_sum = 0;
	for (int v = 0; v <= 9999; ++v) {
		if (visited[v]) total_sum += v;
	}

	cout << total_sum << '\n';
}

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
#ifndef ONLINE_JUDGE
	freopen("input.txt", "r", stdin);
#endif
	read();
	int _ = 1;
	while (_--) {
		solve();
	}
	return 0;
}
