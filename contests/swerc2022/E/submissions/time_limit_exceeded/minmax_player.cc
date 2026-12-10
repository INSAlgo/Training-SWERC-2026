#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

using ll = long long;
ll infty = 1e18;

ll area(ll x1, ll x2, ll x3, ll y1, ll y2, ll y3) {
  return (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1);
}

ll area_around(int p, int n, const vector<ll>& xx, const vector<ll>& yy,
    vector<bool> alive) {
  int nxt = (p + 1) % n;
  while (not alive[nxt]) nxt = (nxt + 1) % n;
  int prv = (p + n - 1) % n;
  while (not alive[prv]) prv = (prv + n - 1) % n;
  return area(xx[prv], xx[p], xx[nxt], yy[prv], yy[p], yy[nxt]);
}

pair<ll, int> minmax(int n, int q, const vector<ll>& xx, const vector<ll>& yy,
    vector<bool>& alive, ll a) {
  if (q == 2) {
    assert(a == 0);
    return {0, -1};
  }
  ll mn = infty;
  int opt = -1;
  for (int i = 0; i < n; ++i) {
    if (not alive[i]) continue;
    ll ear = area_around(i, n, xx, yy, alive);
    alive[i] = false;

    ll cand = ear + a - minmax(n, q - 1, xx, yy, alive, a - ear).first;
    if (mn > cand) {
      mn = cand;
      opt = i;
    }

    alive[i] = true;
  }
  return {mn, opt};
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

  ll a = 0;
  for (int i = 2; i < n; ++i) {
    a += area(xx[0], xx[i - 1], xx[i], yy[0], yy[i - 1], yy[i]);
  }

  if (n % 2 == 0) {
    cout << "Alberto" << endl;
  } else {
    cout << "Beatrice" << endl;
    int p;
    cin >> p;
    --p;

    a -= area_around(p, n, xx, yy, alive);
    alive[p] = false;
    --cur;
  }
  while (cur > 2) {
    int opt = minmax(n, cur, xx, yy, alive, a).second;
    a -= area_around(opt, n, xx, yy, alive);

    cout << opt + 1 << endl;
    alive[opt] = false;

    int p;
    cin >> p;
    --p;

    a -= area_around(p, n, xx, yy, alive);
    alive[p] = false;
    cur -= 2;
  }
}
