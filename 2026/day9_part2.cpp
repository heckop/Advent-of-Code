#include <bits/stdc++.h>
using namespace std;

#define int long long

vector<string> inputs;

void read() {
	string line;
	while (getline(cin, line)) {
		if (!line.empty() && line.back() == '\r') line.pop_back();
		if (!line.empty()) inputs.push_back(line);
	}
}

constexpr int dr[4] = {-1, 1, 0, 0};
constexpr int dc[4] = {0, 0, -1, 1};
constexpr int opp[4] = {1, 0, 3, 2};

struct Shape {
	char ch;
	int mask;
	int base_time;
};

const array<Shape, 6> SHAPES = {{
	{'|', (1 << 0) | (1 << 1), 2},
	{'-', (1 << 2) | (1 << 3), 3},
	{'F', (1 << 1) | (1 << 3), 5},
	{'7', (1 << 1) | (1 << 2), 7},
	{'L', (1 << 0) | (1 << 3), 11},
	{'J', (1 << 0) | (1 << 2), 13},
}};

int shape_mask(char ch) {
	for (const auto& s : SHAPES) {
		if (s.ch == ch) return s.mask;
	}
	return 0;
}

int shape_time(char ch) {
	for (const auto& s : SHAPES) {
		if (s.ch == ch) return s.base_time;
	}
	return 0;
}

bool is_trace(char ch) {
	return ch != '#' && ch != '.';
}

int H, W, total_traces;

int cid(int r, int c) {
	return r * W + c;
}

int get_candidates(const vector<string>& g, int r, int c) {
	int must = 0, ban = 0;
	for (int d = 0; d < 4; d++) {
		int nr = r + dr[d];
		int nc = c + dc[d];
		if (nr < 0 || nr >= H || nc < 0 || nc >= W || g[nr][nc] == '#') {
			ban |= (1 << d);
		} else if (is_trace(g[nr][nc])) {
			int nm = shape_mask(g[nr][nc]);
			if (nm & (1 << opp[d])) {
				must |= (1 << d);
			} else {
				ban |= (1 << d);
			}
		}
	}
	int valid = 0;
	for (int i = 0; i < 6; i++) {
		if ((SHAPES[i].mask & must) == must && (SHAPES[i].mask & ban) == 0) {
			valid |= (1 << i);
		}
	}
	return valid;
}

bool propagate(vector<string>& g, vector<pair<int, int>>& trail) {
	bool changed = true;
	while (changed) {
		changed = false;
		for (int r = 0; r < H; r++) {
			for (int c = 0; c < W; c++) {
				if (g[r][c] != '.') continue;
				int cand = get_candidates(g, r, c);
				if (cand == 0) return false;
				if (__builtin_popcountll(cand) == 1) {
					int idx = __builtin_ctzll(cand);
					g[r][c] = SHAPES[idx].ch;
					trail.push_back({r, c});
					changed = true;
				}
			}
		}
	}
	return true;
}

bool has_premature_loop(const vector<string>& g) {
	int N = H * W;
	vector<int> vis(N, 0);
	int placed = 0;
	for (int r = 0; r < H; r++) {
		for (int c = 0; c < W; c++) {
			if (is_trace(g[r][c])) placed++;
		}
	}

	for (int r = 0; r < H; r++) {
		for (int c = 0; c < W; c++) {
			if (!is_trace(g[r][c]) || vis[cid(r, c)]) continue;

			vector<pair<int, int>> st = {{r, c}};
			vis[cid(r, c)] = 1;
			int comp_size = 0;
			bool all_deg2 = true;

			while (!st.empty()) {
				auto [cr, cc] = st.back();
				st.pop_back();
				comp_size++;
				int m = shape_mask(g[cr][cc]);
				for (int d = 0; d < 4; d++) {
					if (!(m & (1 << d))) continue;
					int nr = cr + dr[d], nc = cc + dc[d];
					if (nr < 0 || nr >= H || nc < 0 || nc >= W || !is_trace(g[nr][nc])) {
						all_deg2 = false;
						continue;
					}
					if (!vis[cid(nr, nc)]) {
						vis[cid(nr, nc)] = 1;
						st.push_back({nr, nc});
					}
				}
			}

			if (all_deg2 && comp_size < total_traces) {
				return true;
			}
		}
	}
	return false;
}

bool backtrack(vector<string>& g) {
	vector<pair<int, int>> trail;
	if (!propagate(g, trail) || has_premature_loop(g)) {
		for (auto [r, c] : trail) g[r][c] = '.';
		return false;
	}

	int br = -1, bc = -1, best_cnt = 7, best_cand = 0;
	for (int r = 0; r < H; r++) {
		for (int c = 0; c < W; c++) {
			if (g[r][c] != '.') continue;
			int cand = get_candidates(g, r, c);
			int cnt = __builtin_popcountll(cand);
			if (cnt == 0) {
				for (auto [tr, tc] : trail) g[tr][tc] = '.';
				return false;
			}
			if (cnt < best_cnt) {
				best_cnt = cnt;
				best_cand = cand;
				br = r;
				bc = c;
			}
		}
	}

	if (br == -1) return true;

	for (int i = 0; i < 6; i++) {
		if (!(best_cand & (1 << i))) continue;
		g[br][bc] = SHAPES[i].ch;
		if (backtrack(g)) return true;
		g[br][bc] = '.';
	}

	for (auto [r, c] : trail) g[r][c] = '.';
	return false;
}

inline void solve() {
	H = static_cast<int>(inputs.size());
	if (H == 0) return;
	W = static_cast<int>(inputs[0].size());

	total_traces = 0;
	for (int r = 0; r < H; r++) {
		for (int c = 0; c < W; c++) {
			if (inputs[r][c] != '#') total_traces++;
		}
	}

	vector<string> g = inputs;
	if (!backtrack(g)) {
		cout << "No solution found\n";
		return;
	}

	int total = 0;
	for (int r = 0; r < H; r++) {
		for (int c = 0; c < W; c++) {
			if (is_trace(g[r][c])) {
				int factor = 1 + r + 1000 * c;
				total += shape_time(g[r][c]) * factor;
			}
		}
	}

	cout << total << '\n';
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
