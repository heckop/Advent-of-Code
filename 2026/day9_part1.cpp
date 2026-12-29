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

inline void solve() {
	int H = static_cast<int>(inputs.size());
	if (H == 0) return;
	int W = static_cast<int>(inputs[0].size());

	vector<string> g = inputs;

	bool changed = true;
	while (changed) {
		changed = false;
		for (int r = 0; r < H; r++) {
			for (int c = 0; c < W; c++) {
				if (g[r][c] != '.') continue;

				int must = 0;
				int ban = 0;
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

				char match = '.';
				int count = 0;
				for (const auto& s : SHAPES) {
					if ((s.mask & must) == must && (s.mask & ban) == 0) {
						match = s.ch;
						count++;
					}
				}

				if (count == 1) {
					g[r][c] = match;
					changed = true;
				}
			}
		}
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
