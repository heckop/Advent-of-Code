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
	string seed="";
	int st=0,len;
	for (int i=0;i<inputs.size();i++) {
		int j=0;
		while (inputs[i][j]!=':') {
			j++;
		}
		j+=2;
		string cur="";
		while (j<inputs[i].size()) {
			cur+=inputs[i][j];
			j++;
		}
		if (seed == "") {
			seed = cur;
		}
		else {
			if (st==0) {
				st = stoll(cur);
			}
			else len = stoll(cur);
		}
	}
	int cur_len=seed.size();
	string cur = seed;
	int i = 1;
	while (cur_len<st+len) {
		string temp = cur.substr(i-1, i);
		reverse(temp.begin(), temp.end());
		i++;
		cur+=temp;
		cur_len = cur.size();
	}
	cout<<cur.substr(st-1, len);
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
