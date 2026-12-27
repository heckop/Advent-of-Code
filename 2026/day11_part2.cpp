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
			acc -= num;
		}
		else {
			acc = num - acc;
		}
	}
	if (num1 == "acc") {
		int num = stoll(num2);
		if (sign == "+") {
			acc -= num;
		}
		else {
			acc += num;
		}
	}
	return acc;
}

void merge_set(set<pair<int,int>> &s) {
	set<pair<int,int>> ns;
	int lb = LLONG_MIN, rb = LLONG_MIN;
	for (auto it : s) {
		auto [l, r] = it;
		if (lb == LLONG_MIN) {
			lb = l;
		}
		if (rb == LLONG_MIN) {
			rb = r;
		}
		if (rb + 1 >= l) {
			rb = max(rb, r);
		}
		else {
			ns.insert({lb, rb});
			lb = l;
			rb = r;
		}
	}
	ns.insert({lb, rb});
	s = move(ns);
}

pair<bool, pair<int,int>> intersect(int l, int r, int num, string sign) {
	if (sign == ">")  l = max(l, num + 1);
	if (sign == ">=") l = max(l, num);
	if (sign == "<")  r = min(r, num - 1);
	if (sign == "<=") r = min(r, num);
	if (l <= r) return {true, {l, r}};
	return {false, {0, 0}};
}



inline void solve() {
	set<pair<int,int>> s;
	s.insert({2026, 2026});
	reverse(inputs.begin(), inputs.end());
	for (int i=0;i<inputs.size();i++) {
		auto tokens = split(inputs[i], " ");
		set<pair<int,int>> ns;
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
			for (auto it: s) {
				if (sign == ">") {
					auto [l, r] = it;
					int nl = normal_sum(l, num1, num2, add);
					int nr = normal_sum(r, num1, num2, add);
					if (nl > nr) swap(nl, nr);
					auto res = intersect(nl, nr, num, sign);
					if (res.first) {
						auto [new_l, new_r] = res.second;
						ns.insert({new_l, new_r});
					}
					res = intersect(l, r, num, "<=");
					if (res.first) {
						auto [new_l, new_r] = res.second;
						ns.insert({new_l, new_r});
					}
				}
				else {
					auto [l, r] = it;
					int nl = normal_sum(l, num1, num2, add);
					int nr = normal_sum(r, num1, num2, add);
					if (nl > nr) swap(nl, nr);
					auto res = intersect(nl, nr, num, sign);
					if (res.first) {
						auto [new_l, new_r] = res.second;
						ns.insert({new_l, new_r});
					}
					res = intersect(l, r, num, ">=");
					if (res.first) {
						auto [new_l, new_r] = res.second;
						ns.insert({new_l, new_r});
					}
				}
			}
		}
		else {
			string num1 = tokens[2];
			string num2 = tokens[4];
			string add = tokens[3];
			for (auto it : s) {
				auto [l, r] = it;
				int nl = normal_sum(l, num1, num2, add);
				int nr = normal_sum(r, num1, num2, add);
				if (nl > nr) swap(nl, nr);
				ns.insert({nl, nr});
			}
		}
		merge_set(ns);
		s=ns;
	}
	int ans=0;
	for (auto it:s) {
		auto [l,r] = it;
		ans+=(r-l+1);
	}
	cout<<ans;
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