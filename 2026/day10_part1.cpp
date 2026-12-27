#include <bits/stdc++.h>
using namespace std;

#define int long long

vector<vector<string>> inputs;

vector<int> dx = {1, -1, 0, 0};
vector<int> dy = {0, 0, 1, -1};

void read() {
	string line;
	vector<string> temp;
	while (getline(cin, line)) {
		if (!line.empty()) temp.push_back(line);
		else {
			inputs.push_back(temp);
			temp.clear();
		}
	}
	inputs.push_back(temp);
}

inline int solve(vector<string> inp) {
	vector<vector<char>> v(inp.size());
	vector<pair<int,int>> st;
	for (int i=0;i<inp.size();i++) {
		for (int j=0;j<inp[i].size();j++) {
			if (inp[i][j] == '@') {
				st.emplace_back(i, j);
			}
			v[i].push_back(inp[i][j]);
		}
	}
	int n = inp.size();
	int m = inp[0].size();
	int ans = 0;
	for (int i=0;i<st.size();i++) {
		queue<tuple<int, int, int>> q;
		vector vis(n, vector<int>(m, 0));
		q.push({st[i].first, st[i].second, 0});
		while (!q.empty()) {
			auto [x, y, step]  = q.front();
			if (v[x][y] == 'S') {
				ans += step;
				break;
			}
			q.pop();
			for (int j = 0; j<4; j++) {
				int nx = x+dx[j];
				int ny = y+dy[j];
				if (nx >= 0 && nx < n && ny >= 0 && ny < m && !vis[nx][ny] && v[nx][ny] != '#') {
					vis[nx][ny] = 1;
					q.push({nx, ny, step+1});
				}
			}
		}
	}
	return ans;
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
		int ans = 1;
		for (int i=0;i<inputs.size();i++) {
			ans *= solve(inputs[i]);
		}
		cout<<ans;
	}
	return 0;
}
