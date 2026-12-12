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
	int n = inputs.size();
	int m = inputs[0].size();
	vector<pair<int,int>> nodes;
	for (int i=0;i<n;i++) {
		for (int j=0;j<m;j++) {
			if (inputs[i][j] == '#')
			nodes.emplace_back(i,j);
		}
	}
	auto is_bound = [&](int r, int c) -> bool {
		return r>=0 && r<n && c>=0 && c<m && inputs[r][c] == '#';
	};
	int ans=0;
	for (int i=0;i<nodes.size();i++) {
		auto [r1,c1] = nodes[i];
		for (int j=i+1;j<nodes.size();j++) {
			auto [r2,c2] = nodes[j];
			int dx = c2-c1;
			int dy = r2-r1;
			int px = -dx;
			int py = dy;
			int r3 = r2+px, c3 = c2+py;
			int r4 = r1+px, c4 = c1+py;
			if (is_bound(r3,c3) && is_bound(r4,c4)) {
				pair<int,int> p1 = {r1, c1};
				pair<int,int> p2 = {r2,c2};
				pair<int,int> p3 = {r3, c3};
				pair<int,int> p4 = {r4,c4};
				if ( p1 == min({p1,p2,p3,p4})) {
					ans++;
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
