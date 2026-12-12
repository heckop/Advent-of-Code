#include<bits/stdc++.h>
using namespace std;

#define int long long
vector<string> inputs;

void read(){
	string line;
	while(cin>>line){
		inputs.push_back(line);
		// cout<<line;
	}
}

int instruc(string& s) {
	int n = s.size();
	for (int i=1; i<=n;i++) {
		bool ok = true;
		for (int off = 0; off<i;off++) {
			char cur = '0';
			for (int j=off; j<n;j+=i) {
				if (s[j] != '?') {
					if (cur == '0') {
						cur = s[j];
					}
					else if (cur != s[j]) {
						ok = false;
						break;
					}
				}
			}
		}
		if (ok) {
			return i;
		}
	}
	return n;
}

inline void solve(){
	string barcode = "";
	int sum = 0;
	for (int i=0;i<inputs.size();i++) {
		barcode+=inputs[i];
	}
	cout<<instruc(barcode);
}

signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
#ifndef ONLINE_JUDGE
	freopen("input.txt", "r" , stdin);
	// freopen("out.txt", "w", stdout);
#endif
	read();
	int _=1;
	// cin>>_;
	while(_--){
		solve();
		//cout<<'\n';
	}
}