#include <bits/stdc++.h>
using namespace std;

#define int long long

struct Room {
	char name;
	vector<string> rec;
	vector<string> mundane;
};

struct Edge {
	int to;
	int w;
};

vector<Room> inputs;

void read() {
	vector<string> lines;
	string line;
	while (getline(cin, line)) {
		if (!line.empty() && line.back() == '\r') line.pop_back();
		if (!line.empty()) lines.push_back(line);
	}

	size_t i = 0;
	while (i < lines.size()) {
		if (lines[i].rfind("Room \"", 0) == 0) {
			char name = lines[i][6];
			i++;

			int n = 0;
			vector<string> rec;
			while (i < lines.size() && lines[i].rfind("Room \"", 0) != 0 &&
			       (n == 0 || static_cast<int>(rec.size()) < n)) {
				rec.push_back(lines[i]);
				if (n == 0) n = static_cast<int>(lines[i].size());
				i++;
			}

			vector<string> mundane;
			while (i < lines.size() && lines[i].rfind("Room \"", 0) != 0 &&
			       static_cast<int>(mundane.size()) < n) {
				mundane.push_back(lines[i]);
				i++;
			}

			inputs.push_back({name, move(rec), move(mundane)});
		} else {
			i++;
		}
	}
}

int side_of_cell(int r, int c, int n) {
	if (r == 0) return 0;         // Top
	if (r == n - 1) return 1;     // Bottom
	if (c == 0) return 2;         // Left
	if (c == n - 1) return 3;     // Right
	return -1;
}

array<array<int, 4>, 4> mundane(vector<string> &g) {
	const int INF = (1LL << 60);
	int n = g.size();
	vector<pair<int,int>> entry(4);
	for (int i=0;i<g.size();i++) {
		for (int j=0;j<g[i].size();j++) {
			if (g[i][j] == '.') {
				int s = side_of_cell(i,j,g.size());
				if (s!=-1) {
					entry[s] = {i,j};
				}
			}
		}
	}

	array<array<int, 4>, 4> cost{};
	for (int i=0;i<4;i++) {
		for (int j=0;j<4;j++) {
			cost[i][j] = (i == j) ? 0 : INF;
		}
	}

	const int dx[4] = {-1, 1, 0, 0};
	const int dy[4] = {0, 0, -1, 1};

	for (int i=0;i<4;i++) {
		auto [r,c] = entry[i];
		queue<pair<int,int>> q;
		q.push({r,c});
		vector<vector<int>> dist(n, vector<int>(n, INF));
		dist[r][c] = 0;
		while (!q.empty()) {
			auto [x,y] = q.front();
			q.pop();
			for (int j=0;j<4;j++) {
				int nx = x+dx[j];
				int ny = y+dy[j];
				if (nx < n && nx >= 0 && ny < n && ny >=0 && g[nx][ny] != '#' && dist[nx][ny] == INF) {
					q.push({nx, ny});
					dist[nx][ny] = 1 + dist[x][y];
				}
			}
		}
		for (int j=0;j<4;j++) {
			auto [r,c] = entry[j];
			cost[i][j] = dist[r][c];
		}
	}
	return cost;
}

array<array<int, 4>, 4> recurse(const Room& room, const unordered_map<char, array<array<int, 4>, 4>> &prev_cost) {
	const int INF = (1LL << 60);
	int n = room.rec.size();
	int tot = n*n*4;
	vector<vector<Edge>> adj(tot);

	auto pid = [&](int r, int c, int port) {
		return (r*n+c)*4+port;
	};

	for (int i=0;i<n;i++) {
		for (int j=0;j<n;j++) {
			char sub_room = room.rec[i][j];
			auto it = prev_cost.find(sub_room);
			const auto subroom_cost = it->second;
			for (int s=0;s<4;s++) {
				for (int t=0;t<4;t++) {
					if (subroom_cost[s][t] < INF) {
						adj[pid(i,j,s)].push_back({pid(i,j,t), subroom_cost[s][t]});
					}
				}
			}
			if (i+1<n) {
				adj[pid(i, j, 1)].push_back({pid(i+1, j, 0), 1});
				adj[pid(i+1, j, 0)].push_back({pid(i, j, 1), 1});
			}
			if (j+1<n) {
				adj[pid(i, j, 3)].push_back({pid(i, j+1, 2), 1});
				adj[pid(i, j+1, 2)].push_back({pid(i, j, 3), 1});
			}
		}
	}

	vector<vector<int>> sides(4);
	for (int i=0;i<n;i++) {
		sides[0].push_back(pid(0, i, 0));
		sides[1].push_back(pid(n-1, i, 1));
		sides[2].push_back(pid(i, 0, 2));
		sides[3].push_back(pid(i, n-1, 3));
	}

	auto multi_source_dijkstra = [&](vector<int> src) {
		vector<int> dist(tot, INF);
		priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
		for (int i=0;i<src.size();i++) {
			pq.push({0, src[i]});
			dist[src[i]] = 0;
		}
		while (!pq.empty()) {
			auto [d, s] = pq.top();
			pq.pop();
			for (auto [ed, w] : adj[s]) {
				if (dist[ed] > dist[s] + w) {
					dist[ed] = dist[s] + w;
					pq.push({dist[ed], ed});
				}
			}
		}
		return dist;
	};

	array<array<int,4>, 4> output_cost{};
	for (int i=0;i<4;i++) {
		auto dist = multi_source_dijkstra(sides[i]);
		for (int j=0;j<4;j++) {
			int min_dist = INF;
			for (auto c : sides[j]) {
				min_dist = min(min_dist, dist[c]);
			}
			output_cost[i][j] = min_dist;
		}
	}
	return output_cost;
}

inline void solve() {
	if (inputs.empty()) return;

	const int INF = (1LL << 60);
	const int recursions = 9;
	const char root = 'T';

	unordered_map<char, Room> room;
	unordered_map<char, array<array<int,4>, 4>> current_cost;
	for (int i=0;i<inputs.size();i++) {
		room[inputs[i].name] = inputs[i];
		current_cost[inputs[i].name] = mundane(inputs[i].mundane);
	}

	auto d0 = recurse(room[root], current_cost);

	for (int d=1;d<=recursions;d++) {
		unordered_map<char, array<array<int,4>, 4>> next_cost;
		for (auto [room_char, rm] : room) {
			next_cost[room_char] = recurse(rm, current_cost);
		}
		current_cost = move(next_cost);
		int ans = current_cost[root][2][3];
		cout<<"depth = "<<d<<" has the cost: "<<ans<<'\n';
	}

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
