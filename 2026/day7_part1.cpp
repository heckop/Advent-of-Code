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

inline void solve() {
	map<string, pair<int,int>> coord;
	map<string, pair<string, string>> betmap;
	map<string, vector<pair<string, pair<int,int>>>> difmap;
	vector<map<string,int>> v(inputs.size());
	vector<vector<string>> cont(inputs.size());
	set<string> s;
	for (int i=0;i<inputs.size();i++) {
		string str = "";
		int j=0;
		string cur = inputs[i];
		while (j<cur.size()) {
			while (j<cur.size() && cur[j]!=' ') {
				str+=cur[j];
				j++;
			}
			j++;
			v[i][str] = 1;
			cont[i].emplace_back(str);
			str = "";
		}
		if (v[i].contains("at")) {
			string node = cont[i][0];
			s.insert(node);
			string num = cont[i][3];
			string num1 = "", num2 = "";
			int j=0;
			while (j<num.size() && num[j]!=',') {
				num1+=num[j];
				j++;
			}
			j++;
			while (j<num.size()) {
				num2+=num[j];
				j++;
			}
			coord[node] = make_pair(stoll(num1), stoll(num2));
		}
		if (v[i].contains("from")) {
			string node = cont[i][0];
			string fromnode = cont[i][4];
			string num = cont[i][2];
			string num1 = "", num2 = "";
			int j=0;
			while (j<num.size() && num[j]!=',') {
				num1+=num[j];
				j++;
			}
			j++;
			while (j<num.size()) {
				num2+=num[j];
				j++;
			}
			difmap[fromnode].emplace_back(make_pair(node, make_pair(stoll(num1), stoll(num2))));
		}
		if (v[i].contains("between")) {
			betmap[cont[i][0]] = {cont[i][3], cont[i][5]};
		}
	}
	bool cut = false, changed = true;
	while (changed && !cut) {
		changed = false;
		for (auto it: s) {
			for (auto node: difmap[it]) {
				if (!s.contains(node.first)) {
					coord[node.first] = make_pair(coord[it].first + node.second.first, coord[it].second + node.second.second);
					s.insert(node.first);
					changed = true;
				}
			}
		}
		for (auto [key, val]: betmap) {
			if (!s.contains(key) && s.contains(val.first) && s.contains(val.second)) {
				coord[key] = make_pair((coord[val.first].first + coord[val.second].first)/2, (coord[val.first].second + coord[val.second].second)/2);
				s.insert(key);
				changed = true;
				if (key == "SHOVEL") {
					cout<<coord[key].first<<','<<coord[key].second;
					cut=true;
					break;
				}
			}
		}
	}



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
