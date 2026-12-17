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
	switch (btn.kind) {
		case Kind::Oct: {
			if (val == 0) return 0;
			string oct_str;
			int tmp = val;
			while (tmp > 0) {
				oct_str.push_back(char('0' + (tmp % 8)));
				tmp /= 8;
			}
			reverse(oct_str.begin(), oct_str.end());
			return stoll(oct_str);
		}
		case Kind::Bksp:
			return val / 10;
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
			return out.empty() ? 0 : stoll(out);
		}
		case Kind::Mul:
			return val * btn.num;
		case Kind::Div:
			return (btn.num == 0) ? 0 : (val / btn.num);
		case Kind::Append: {
			if (val == 0) return btn.num;
			return stoll(to_string(val) + btn.a);
		}
	}
	return val;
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

	const int MAX_PRESSES = 3;
	unordered_set<int> visited = {0};
	vector<int> frontier = {0};

	for (int step = 0; step < MAX_PRESSES; ++step) {
		vector<int> next_frontier;
		for (int cur : frontier) {
			for (const auto& btn : buttons) {
				int nxt = apply_button(cur, btn);
				if (visited.insert(nxt).second) {
					next_frontier.push_back(nxt);
				}
			}
		}
		frontier.swap(next_frontier);
	}

	int total_sum = 0;
	for (int v : visited) {
		total_sum += v;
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
