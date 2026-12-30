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

struct Frac {
	__int128 num = 0;
	__int128 den = 1;

	static __int128 igcd(__int128 a, __int128 b) {
		if (a < 0) a = -a;
		if (b < 0) b = -b;
		while (b != 0) {
			__int128 t = a % b;
			a = b;
			b = t;
		}
		return a == 0 ? 1 : a;
	}

	void norm() {
		if (num == 0) {
			den = 1;
			return;
		}
		if (den < 0) {
			num = -num;
			den = -den;
		}
		__int128 g = igcd(num, den);
		num /= g;
		den /= g;
	}

	Frac(long long n = 0, long long d = 1) : num(n), den(d) { norm(); }
	Frac(__int128 n, __int128 d) : num(n), den(d) { norm(); }

	Frac operator+(const Frac& o) const { return Frac(num * o.den + o.num * den, den * o.den); }
	Frac operator-(const Frac& o) const { return Frac(num * o.den - o.num * den, den * o.den); }
	Frac operator*(const Frac& o) const { return Frac(num * o.num, den * o.den); }
	Frac operator/(const Frac& o) const { return Frac(num * o.den, den * o.num); }
	Frac& operator+=(const Frac& o) { *this = *this + o; return *this; }
	Frac& operator-=(const Frac& o) { *this = *this - o; return *this; }
	Frac& operator*=(const Frac& o) { *this = *this * o; return *this; }
	bool is_zero() const { return num == 0; }
};

pair<bool, Frac> get_var(vector<vector<Frac>> &aug, int col, int nvar) {
	int n_row = aug.size();
	int cur_r = 0;
	for (int c = 0; c < nvar && cur_r < n_row; c++) {
		int pivot = -1;
		for (int r = cur_r; r < n_row; r++) {
			if (!aug[r][c].is_zero()) {
				pivot = r;
				break;
			}
		}
		if (pivot == -1)continue;
		swap(aug[pivot], aug[cur_r]);

		Frac inv = Frac(1) / aug[cur_r][c];
		for (int i = c; i <= nvar; i++) {
			aug[cur_r][i] *= inv;
		}

		for (int i = 0; i < n_row; i++) {
			if (i == cur_r || aug[i][c].is_zero()) continue;
			Frac fac = aug[i][c];
			for (int j = c;j <= nvar; j++) {
				aug[i][j] -= fac*aug[cur_r][j];
			}
		}
		cur_r++;
	}

	for (int i = cur_r; i < n_row; i++) {
		if (!aug[i][nvar].is_zero()) {
			cout<<"Inconsistent system of equations\n";
			break;
		}
	}

	for (int i=0;i<n_row;i++) {
		if (aug[i][col].is_zero()) continue;
		bool only_var = true;
		for (int j=0;j<nvar;j++) {
			if (j!=col && !aug[i][j].is_zero()) {
				only_var = false;
				break;
			}
		}
		if (only_var) {
			return {true, aug[i][nvar]};
		}
	}
	return {false, Frac(0)};
}

inline void solve() {
	map<string, pair<int,int>> coord;
	vector<tuple<string, string, string>> bets;
	map<string, vector<pair<string, pair<int,int>>>> difmap;
	vector<map<string,int>> v(inputs.size());
	vector<vector<string>> cont(inputs.size());
	unordered_map<string, int> var_num;
	int cur_num = 0;
	for (int i=0;i<inputs.size();i++) {
		string str = "";
		int j=0;
		string cur = inputs[i];
		while (j<cur.size()) {
			while (j<cur.size() && cur[j]!=' ') {
				str+=cur[j];
				j++;
			}
			j++;
			v[i][str] = 1;
			cont[i].emplace_back(str);
			str = "";
		}

		if (v[i].contains("at")) {
			string node = cont[i][0];
			string num = cont[i][3];
			string num1 = "", num2 = "";
			int j=0;
			while (j<num.size() && num[j]!=',') {
				num1+=num[j];
				j++;
			}
			j++;
			while (j<num.size()) {
				num2+=num[j];
				j++;
			}
			coord[node] = make_pair(stoll(num1), stoll(num2));
			if (var_num.find(node) == var_num.end()) {
				var_num[node] = cur_num++;
			}
		}
		if (v[i].contains("from")) {
			string node = cont[i][0];
			string fromnode = cont[i][4];
			string num = cont[i][2];
			string num1 = "", num2 = "";
			int j=0;
			while (j<num.size() && num[j]!=',') {
				num1+=num[j];
				j++;
			}
			j++;
			while (j<num.size()) {
				num2+=num[j];
				j++;
			}
			difmap[fromnode].emplace_back(make_pair(node, make_pair(stoll(num1), stoll(num2))));
			if (var_num.find(node) == var_num.end()) {
				var_num[node] = cur_num++;
			}
			if (var_num.find(fromnode) == var_num.end()) {
				var_num[fromnode] = cur_num++;
			}
		}
		if (v[i].contains("between")) {
			bets.emplace_back(cont[i][0], cont[i][3], cont[i][5]);
			if (var_num.find(cont[i][0]) == var_num.end()) {
				var_num[cont[i][0]] = cur_num++;
			}
			if (var_num.find(cont[i][3]) == var_num.end()) {
				var_num[cont[i][3]] = cur_num++;
			}
			if (var_num.find(cont[i][5]) == var_num.end()) {
				var_num[cont[i][5]] = cur_num++;
			}
		}
	}
	int cur_row = 0;
	vector augx(inputs.size(), vector<Frac>(cur_num+1, Frac(0)));
	vector augy(inputs.size(), vector<Frac>(cur_num+1, Frac(0)));
	for (auto [node, cd] : coord) {
		auto [x, y] = cd;
		int targ_col = var_num[node];
		for (int i=0;i<cur_num;i++) {
			if (i == targ_col) {
				augx[cur_row][targ_col] = Frac(1LL,1LL);
				augy[cur_row][targ_col] = Frac(1LL, 1LL);
			}
		}
		augx[cur_row][cur_num] = Frac(x*1LL,1LL);
		augy[cur_row][cur_num] = Frac(y*1LL, 1LL);
		cur_row++;
	}

	for (const auto& [node, n1, n2] : bets) {
		int c1 = var_num[node];
		int c2 = var_num[n1];
		int c3 = var_num[n2];
		augx[cur_row][c1] += Frac(2*1LL, 1LL);
		augx[cur_row][c2] -= Frac(1LL, 1LL);
		augx[cur_row][c3] -= Frac(1LL, 1LL);
		augy[cur_row][c1] += Frac(2*1LL, 1LL);
		augy[cur_row][c2] -= Frac(1LL, 1LL);
		augy[cur_row][c3] -= Frac(1LL, 1LL);
		cur_row++;
	}

	for (auto [fromnode, it] : difmap) {
		for (auto [node, cd] : it) {
			auto [x,y] = cd;
			int c1 = var_num[node];
			int c2 = var_num[fromnode];
			for (int i=0;i<cur_num;i++) {
				if (i == c1) {
					augx[cur_row][i] = Frac(1LL,1LL);
					augy[cur_row][i] = Frac(1LL, 1LL);
				}
				if (i == c2) {
					augx[cur_row][i] = Frac(-1*1LL,1LL);
					augy[cur_row][i] = Frac(-1*1LL, 1LL);
				}
			}
			augx[cur_row][cur_num] = Frac(x*1LL,1LL);
			augy[cur_row][cur_num] = Frac(y*1LL, 1LL);
			cur_row++;
		}
	}
	int target_col = var_num["X"];
	int nvar = var_num.size();
	auto ansx = get_var(augx, target_col, nvar);
	auto ansy = get_var(augy, target_col, nvar);
	if (ansx.first && ansy.first) {
		cout<<static_cast<long long>(ansx.second.num)<<','<<static_cast<long long>(ansy.second.num);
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
