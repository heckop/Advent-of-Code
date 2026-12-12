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

inline void solve(){
	vector mp(inputs.size(), vector<char>(inputs[0].size()));
	for (int i=0;i<inputs.size();i++) {
		for (int j=0;j<inputs[i].size();j++) {
			mp[i][j] = inputs[i][j];
		}
	}
	int ans = 0;
	for (int i=0;i<mp.size();i++) {
		for (int j=i+1;j<mp.size();j++) {
			for (int k=0;k<mp[0].size();k++) {
				for (int l=k+1;l<mp[0].size();l++) {
					if (mp[i][k] == '#' && mp[i][l] == '#' && mp[j][k] == '#' && mp[j][l] == '#') {
						if (j-i == l-k) {
							ans++;
						}
					}
				}
			}
		}
	}
	cout<<ans;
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