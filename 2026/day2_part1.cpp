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
	string pat = inputs[0];
	// cout<<pat;
	map<char, int> mp;
	mp['r'] = 1;
	mp['o'] = 2;
	mp['y'] = 3;
	mp['g'] = 4;
	mp['b'] = 5;
	mp['v'] = 6;
	int ans = 0;
	int prev = 1;
	for (char cur : pat) {
		int ind = mp[cur];
		if (ind > prev) {
			ans+=ind-prev;
		}
		else {
			ans+=(6-prev+ind);
		}
		prev = ind;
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