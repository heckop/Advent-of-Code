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
	map<int,int> pos;
	for (char c: pat) {
		pos[c]++;
	}
	int ans = 0;
	int prev = 0;
	ans+=pos['r']*6;
	if (pos['v'] > 0) {
		ans+=5;
		ans+=(pos['v']-1)*6;
	}
	else prev++;
	if (pos['b'] > 0) {
		ans+=5-prev;//roygbv
		ans+=(pos['b']-1)*6;
		prev=0;
	}
	else prev++;
	if (pos['g'] > 0) {
		ans+=5-prev;
		ans+=(pos['g']-1)*6;
		prev=0;
	}
	else prev++;
	if (pos['y'] > 0) {
		ans+=5-prev;
		ans+=(pos['y']-1)*6;
		prev=0;
	}
	else prev++;
	if (pos['o'] > 0) {
		ans+=5-prev;
		ans+=(pos['o']-1)*6;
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