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
		if (!line.empty() && line.back() == '\r') line.pop_back();
		if (!line.empty()) temp.push_back(line);
		else if (!temp.empty()) {
			inputs.push_back(temp);
			temp.clear();
		}
	}
	if (!temp.empty()) inputs.push_back(temp);
}

struct StateHash {
	size_t operator()(const vector<pair<int, int>>& pos) const noexcept {
		uint64_t h = 0x9e3779b97f4a7c15ULL;
		for (const auto& [r, c] : pos) {
			uint64_t x = (static_cast<uint64_t>(r) << 32) ^ static_cast<uint64_t>(c);
			x ^= x >> 30;
			x *= 0xbf58476d1ce4e5b9ULL;
			x ^= x >> 27;
			x *= 0x94d049bb133111ebULL;
			x ^= x >> 31;
			h ^= x + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
		}
		return static_cast<size_t>(h);
	}
};

inline int solve(vector<string> inp) {
	int n = inp.size();
	int m = inp[0].size();
	const int INF = LLONG_MAX;
	vector<pair<int,int>> st;
	queue<pair<int,int>> bq;
	vector dist(n, vector<int>(m, INF));
	for (int i=0;i<inp.size();i++) {
		for (int j=0;j<inp[i].size();j++) {
			if (inp[i][j] == '@') {
				st.emplace_back(i, j);
			}
			if (inp[i][j] == 'S') {
				dist[i][j] = 0;
				bq.emplace(i,j);
			}
		}
	}
	int k = st.size();
	while (!bq.empty()) {
		auto [x,y] = bq.front();
		bq.pop();
		for (int i=0;i<4;i++) {
			int nx = x+dx[i];
			int ny = y+dy[i];
			if (nx < n && nx >= 0 && ny < m && ny >= 0 && inp[nx][ny] != '#') {
				if (dist[nx][ny] > 1 + dist[x][y]) {
					dist[nx][ny] = 1 + dist[x][y];
					bq.emplace(nx, ny);
				}
			}
		}
	}
	auto heuristic = [&](vector<pair<int,int>> &pos) -> int {
		int h = 0;
		for (int i=0;i<k;i++) {
			auto [x,y] = pos[i];
			if (dist[x][y] == INF) return INF;
			h = max(h, dist[x][y]);
		}
		return h;
	};

	auto is_end = [&](vector<pair<int,int>> &pos) -> bool {
		bool ok = true;
		for (int i=0;i<k;i++) {
			auto [x,y] = pos[i];
			if (inp[x][y] != 'S') {
				ok = false;
				break;
			}
		}
		return ok;
	};
	using a_star_state = tuple<int, int, vector<pair<int,int>>>;
	priority_queue<a_star_state, vector<a_star_state>, greater<>> pq;
	unordered_map<vector<pair<int,int>>, int, StateHash> best_gval;
	best_gval.reserve(1<<16);
	int h = heuristic(st);
	pq.emplace(h, 0, st);
	best_gval[st] = 0;
	while (!pq.empty()) {
		auto [f, g, pos] = pq.top();
		pq.pop();
		if (is_end(pos)) return g;
		auto it = best_gval.find(pos);
		if (it == best_gval.end() || g > it->second) continue;
		for (int i=0;i<4;i++) {
			vector<pair<int, int>> npos = pos;
			for (int j=0;j<k;j++) {
				auto [x,y] = pos[j];
				int nx = x+dx[i];
				int ny = y+dy[i];
				if (nx < n && nx >= 0 && ny < m && ny >= 0 && inp[nx][ny] != '#') {
					npos[j] = {nx, ny};
				}
			}
			int ng = g+1;
			auto it = best_gval.find(npos);
			if (it == best_gval.end() || it->second > ng) {
				best_gval[npos] = ng;
				int nh = heuristic(npos);
				if (nh < INF) {
					pq.emplace(ng+nh, ng, npos);
				}
			}
		}
	}
	return 0;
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
		for (int i = 0; i < inputs.size(); i++) {
			ans *= solve(inputs[i]);
		}
		cout << ans << '\n';
	}
	return 0;
}
