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

char get_idx(int idx, string seed) {
	int sl = seed.size();
	while (idx > sl) {
		int ind =  idx-sl;
		int n = (-1 + sqrt(1 + 8*(idx - sl)))/2;
		while ((n*(n+1))/2 < ind) {
			n++;
		}
		while ((n*(n-1))/2 >= ind) {
			n--;
		}
		int prev = sl + (n*(n-1))/2;
		int off = idx - prev;
		idx = 2*n - off;
	}
	return seed[idx-1];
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
	int idx = 100000000000000 + st;
	string ans="";
	for (int i=0;i<len;i++) {
		ans+=get_idx(idx+i, seed);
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
