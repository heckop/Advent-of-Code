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
    vector<int> ids(inputs.size());
    for(int i=0;i<ids.size();i++){
        ids[i] = stoll(inputs[i]);
    }
    map<int,int> mp;
    for (long long id : ids) {
        mp[id]++;
    }

    vector<pair<int, int>> freq;
    for (auto [key, fr] : mp) {
        freq.emplace_back(fr, key);
    }

    sort(freq.begin(),freq.end());
    int ans = 1;
    int n = freq.size();
    ans*=freq[n-1].second;
    ans*=freq[n-2].second;
    ans*=freq[n-3].second;
    cout<<ans;
}

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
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