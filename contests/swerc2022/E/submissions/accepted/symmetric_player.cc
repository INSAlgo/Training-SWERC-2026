#include <iostream>
#include <vector>

using namespace std;

using ll = long long;
ll inf = 1e18;

ll area(ll x1, ll x2, ll x3, ll y1, ll y2, ll y3) {
  return (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1);
}

int find_position(int n, const vector<ll>& xx, const vector<ll>& yy,
    const vector<bool>& alive) {
  ll mn = inf;
  int opt = -1;
  int prev1 = n - 1;
  while (not alive[prev1]) --prev1;
  int prev2 = prev1 - 1;
  while (not alive[prev2]) --prev2;
  for (int i = 0; i < n; ++i) {
    if (not alive[i]) continue;
    ll a = area(xx[prev2], xx[prev1], xx[i], yy[prev2], yy[prev1], yy[i]);
    if (a < mn) {
      mn = a;
      opt = prev1;
    }
    prev2 = prev1;
    prev1 = i;
  }
  return opt;
}

bool is_symmetric(int n, const vector<ll>& xx, const vector<ll>& yy) {
  ll sx = xx[0] + xx[n / 2];
  ll sy = yy[0] + yy[n / 2];
  for (int i = 0; i < n / 2; ++i) {
    if (xx[i] + xx[i + n / 2] != sx) return false;
    if (yy[i] + yy[i + n / 2] != sy) return false;
  }
  return true;
}

void play_symmetric(int n, const vector<ll>& xx, const vector<ll>& yy) {
  cout << "Beatrice" << endl;
  int turns = (n - 2) / 2;
  for (int i = 0; i < turns; ++i) {
    int p;
    cin >> p;
    if (p > n / 2) cout << p - n / 2 << endl;
    else cout << p + n / 2 << endl;
  }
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
    if (is_symmetric(n, xx, yy)) {
      play_symmetric(n, xx, yy);
      return 0;
    }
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
