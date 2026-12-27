#include <bits/stdc++.h>
using namespace std;

#define int long long

vector<string> inputs;

void read() {
	string line;
	while (getline(cin, line)) {
		if (!line.empty()) inputs.push_back(line);
	}
}

std::vector<std::string> split(std::string_view str, std::string_view delimiter) {
	std::vector<std::string> tokens;
	size_t start = 0;
	size_t end = 0;

	while ((end = str.find(delimiter, start)) != std::string_view::npos) {
		tokens.emplace_back(str.substr(start, end - start));
		start = end + delimiter.length();
	}
	tokens.emplace_back(str.substr(start));
	return tokens;
}

int normal_sum(int acc, string num1, string num2, string sign) {
	if (num2 == "acc") {
		int num = stoll(num1);
		if (sign == "+") {
			acc += num;
		}
		else {
			acc = num - acc;
		}
	}
	if (num1 == "acc") {
		int num = stoll(num2);
		if (sign == "+") {
			acc += num;
		}
		else {
			acc -= num;
		}
	}
	return acc;
}

inline void solve() {
	int acc = 2026;
	for (int i=0;i<inputs.size();i++) {
		auto tokens = split(inputs[i], " ");
		map<string, int> mp;
		for (auto tok: tokens) {
			mp[tok] = 1;
		}
		if (mp.contains("if")) {
			string sign = tokens[7];
			int num = stoll(tokens[8]);
			string num1 = tokens[2];
			string num2 = tokens[4];
			string add = tokens[3];
			if (sign == ">") {
				if (acc > num) {
					acc = normal_sum(acc, num1, num2, add);
				}
			}
			else {
				if (acc < num) {
					acc = normal_sum(acc, num1, num2, add);
				}
			}
		}
		else {
			string num1 = tokens[2];
			string num2 = tokens[4];
			string add = tokens[3];
			acc = normal_sum(acc, num1, num2, add);
		}
	}
	cout<<acc;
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