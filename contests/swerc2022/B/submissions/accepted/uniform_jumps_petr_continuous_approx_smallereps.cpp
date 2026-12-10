#include <bits/stdc++.h>

using namespace std;

using int64 = int64_t;
using val = long double;

constexpr int BUBEN = (int) 1e6;
constexpr val EPS = 1e-25;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(0);
  cout.precision(20);
  int64 n;
  int m;
  cin >> n >> m;
  vector<int64> s(m);
  for (auto& x : s) {
    cin >> x;
    x = n - x;
  }
  vector<vector<val>> q(m);
  map<int64, vector<int>> small_to_where;
  for (int i = 0; i < m; ++i) if (s[i] <= BUBEN) small_to_where[s[i]].push_back(i);
  vector<val> p;
  vector<val> sums = {1.0};
  for (int j : small_to_where[0]) q[j] = sums;
  for (int i = 1; i <= BUBEN; ++i) {
    vector<val> cur(sums.size() + 1);
    val koef = val(1) / i;
    for (int j = 0; j < sums.size(); ++j) {
      cur[j + 1] = sums[j] * koef;
    }
    if (cur.back() * n < EPS) {
      cur.pop_back();
    } else {
      sums.push_back(0);
    }
    if (small_to_where.count(i)) {
      for (int j : small_to_where[i]) q[j] = cur;
    }
    if (i == BUBEN) p = cur;
    for (int j = 0; j < sums.size(); ++j) sums[j] += cur[j];
  }
  for (int qi = 0; qi < m; ++qi) {
    auto x = s[qi];
    if (x <= BUBEN) {
      assert(!q[qi].empty());
      continue;
    }
    val a = val(x) / BUBEN;
    val loga = logl(a);
    val prod = 1;
    val inva = 1 / a;
    vector<val> cur;
    for (int i = 1;; ++i) {
      val big = inva;
      if (i > 1) {
        prod *= loga;
        prod /= (i - 1);
        big *= prod;
        if (loga < i && big < EPS) break;
      }
      for (int j = 0; j < p.size(); ++j) {
        int k = i + j - 1;
        while (k >= cur.size()) cur.push_back(0);
        cur[k] += big * p[j];
      }
    }
    q[qi] = cur;
  }
  vector<val> sofar(m, 1.0);
  vector<val> res(m);
  for (int i = 0;; ++i) {
    bool any = false;
    for (int j = 0; j < m; ++j) {
      if (i >= q[j].size()) continue;
      any = true;
      val cur = q[j][i];
      for (int k = 0; k < m; ++k) if (k != j) cur *= sofar[k];
      res[j] += cur;
    }
    if (!any) break;
    for (int j = 0; j < m; ++j) {
      if (i >= q[j].size()) continue;
      sofar[j] -= q[j][i];
    }
  }
  for (auto x : res) cout << x << " ";
  cout << endl;
}
