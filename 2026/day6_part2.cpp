#include <bits/stdc++.h>
using namespace std;

#define int long long

vector<string> inputs;

void read() {
	string line;
	while (cin >> line) {
		inputs.push_back(line);
	}
}

inline void solve() {
	unordered_map<int, vector<int>> adj;
	adj.reserve(inputs.size() * 2);

	for (const string& edge : inputs) {
		auto dash = edge.find('-');
		if (dash == string::npos) continue;
		int u = stoll(edge.substr(0, dash));

		size_t pos = dash + 1;
		while (pos < edge.size()) {
			size_t comma = edge.find(',', pos);
			string tok = (comma == string::npos) ? edge.substr(pos) : edge.substr(pos, comma - pos);
			if (!tok.empty()) {
				int v = stoll(tok);
				adj[u].push_back(v);
				adj[v].push_back(u);
			}
			if (comma == string::npos) break;
			pos = comma + 1;
		}
	}

	if (adj.empty()) return;

	// Pick a corner (degree 2) if available as initial anchor
	int root = adj.begin()->first;
	for (const auto& [u, nbrs] : adj) {
		if (nbrs.size() == 2) {
			root = u;
			break;
		}
	}

	struct PairHash {
		size_t operator()(const pair<int, int>& p) const noexcept {
			return (static_cast<size_t>(p.first) * 1315423911ULL) ^ static_cast<size_t>(p.second);
		}
	};

	unordered_map<int, pair<int, int>> coord;
	unordered_set<pair<int, int>, PairHash> used;
	queue<int> q;

	coord[root] = {0, 0};
	used.insert({0, 0});
	q.push(root);

	const int dx[4] = {1, 0, -1, 0};
	const int dy[4] = {0, 1, 0, -1};

	int seed_idx = 0;
	for (int v : adj[root]) {
		if (coord.count(v)) continue;
		while (seed_idx < 4) {
			pair<int, int> cand = {dx[seed_idx], dy[seed_idx]};
			++seed_idx;
			if (!used.count(cand)) {
				coord[v] = cand;
				used.insert(cand);
				q.push(v);
				break;
			}
		}
	}

	while (!q.empty()) {
		int u = q.front();
		q.pop();
		auto [x, y] = coord[u];

		for (int v : adj[u]) {
			if (coord.count(v)) continue;

			int best_dir = -1;
			int best_shared = -1;

			for (int d = 0; d < 4; ++d) {
				pair<int, int> cand = {x + dx[d], y + dy[d]};
				if (used.count(cand)) continue;

				int shared = 0;
				for (int w : adj[v]) {
					auto it = coord.find(w);
					if (it == coord.end()) continue;
					int manhattan = llabs(it->second.first - cand.first) + llabs(it->second.second - cand.second);
					if (manhattan == 1) ++shared;
				}
				if (shared > best_shared) {
					best_shared = shared;
					best_dir = d;
				}
			}

			if (best_dir != -1) {
				pair<int, int> cand = {x + dx[best_dir], y + dy[best_dir]};
				coord[v] = cand;
				used.insert(cand);
				q.push(v);
			}
		}
	}

	int min_x = LLONG_MAX, max_x = LLONG_MIN;
	int min_y = LLONG_MAX, max_y = LLONG_MIN;
	for (const auto& [id, p] : coord) {
		min_x = min(min_x, p.first);
		max_x = max(max_x, p.first);
		min_y = min(min_y, p.second);
		max_y = max(max_y, p.second);
	}

	auto rotate_pt = [&](pair<int, int> p, int rot) -> pair<int, int> {
		int x = p.first, y = p.second;
		switch (rot % 4) {
			case 0: return {x - min_x, y - min_y};
			case 1: return {max_y - y, x - min_x};
			case 2: return {max_x - x, max_y - y};
			case 3: return {y - min_y, max_x - x};
		}
		return {x, y};
	};

	const vector<int> targets = {1LL, 2LL, 3LL, 2026LL};
	for (int rot = 0; rot < 4; ++rot) {
		cout << "Orientation " << rot * 90 << " deg:\n";
		for (int id : targets) {
			auto it = coord.find(id);
			if (it != coord.end()) {
				auto [rx, ry] = rotate_pt(it->second, rot);
				cout << "  " << id << ": (" << rx << ", " << ry << ")\n";
			}
		}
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
