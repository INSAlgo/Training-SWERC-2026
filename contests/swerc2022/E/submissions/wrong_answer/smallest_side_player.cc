#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

using ll = long long;

ll mod2(ll x, ll y) {
  return x * x + y * y;
}

int find_position(int n, const vector<ll>& xx, const vector<ll>& yy,
    const vector<bool>& alive) {
  pair<ll, ll> mn = {1e18, 1e18};
  int opt = -1;
  int prev1 = n - 1;
  while (not alive[prev1]) --prev1;
  int prev2 = prev1 - 1;
  while (not alive[prev2]) --prev2;

  for (int i = 0; i < n; ++i) {
    if (not alive[i]) continue;
    pair<ll, ll> cand = {mod2(xx[prev1] - xx[prev2], yy[prev1] - yy[prev2]),
      mod2(xx[i] - xx[prev1], yy[i] - yy[prev1])};
    if (cand.first > cand.second) swap(cand.first, cand.second);
    if (cand < mn) {
      mn = cand;
      opt = prev1;
    }
    prev2 = prev1;
    prev1 = i;
  }
  return opt;
}

int main() {
  int n;
  cin >> n;
  vector<ll> xx(n), yy(n);
  for (int i = 0; i < n; ++i) {
    cin >> xx[i] >> yy[i];
  }
  vector<bool> alive(n, true);
  int cur = n;
  if (n % 2 == 0) {
    cout << "Alberto" << endl;
  } else {
    cout << "Beatrice" << endl;
    int p;
    cin >> p;
    --p;
    alive[p] = false;
    --cur;
  }
  while (cur > 2) {
    int opt = find_position(n, xx, yy, alive);
    cout << opt + 1 << endl;
    alive[opt] = false;

    int p;
    cin >> p;
    --p;
    alive[p] = false;
    cur -= 2;
  }
}
