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
	vector<int> nodes;
	nodes.reserve(inputs.size() * 2);

	auto add_node = [&](int x) {
		if (adj.find(x) == adj.end()) {
			nodes.push_back(x);
		}
	};

	for (const string& edge : inputs) {
		auto dash = edge.find('-');
		if (dash == string::npos) continue;
		int u = stoll(edge.substr(0, dash));
		add_node(u);

		size_t pos = dash + 1;
		while (pos < edge.size()) {
			size_t comma = edge.find(',', pos);
			string tok = (comma == string::npos) ? edge.substr(pos) : edge.substr(pos, comma - pos);
			if (!tok.empty()) {
				int v = stoll(tok);
				add_node(v);
				adj[u].push_back(v);
				adj[v].push_back(u);
			}
			if (comma == string::npos) break;
			pos = comma + 1;
		}
	}

	for (auto& [u, nbrs] : adj) {
		sort(nbrs.begin(), nbrs.end());
		nbrs.erase(unique(nbrs.begin(), nbrs.end()), nbrs.end());
	}

	int best_node = -1;
	int best_ecc = LLONG_MAX;
	int best_sum = LLONG_MAX;

	for (int start : nodes) {
		unordered_map<int, int> dist;
		queue<int> q;
		dist[start] = 0;
		q.push(start);

		int ecc = 0;
		int total_dist = 0;

		while (!q.empty()) {
			int cur = q.front();
			q.pop();
			int d = dist[cur];
			ecc = max(ecc, d);
			total_dist += d;

			for (int nxt : adj[cur]) {
				if (dist.find(nxt) == dist.end()) {
					dist[nxt] = d + 1;
					q.push(nxt);
				}
			}
		}

		if (static_cast<int>(dist.size()) != static_cast<int>(nodes.size())) {
			continue;
		}

		if (tie(ecc, total_dist, start) < tie(best_ecc, best_sum, best_node)) {
			best_ecc = ecc;
			best_sum = total_dist;
			best_node = start;
		}
	}

	cout << best_node << '\n';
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
