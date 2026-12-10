#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

using ll = long long;
using ld = long double;

ld mod(ld x, ld y) {
  return sqrt(x * x + y * y);
}

ld angle(ld x1, ld y1, ld x2, ld y2) {
  return acos((x1 * y1 + x2 * y2) / (mod(x1, y1) * mod(x2, y2)));
}

int find_position(int n, const vector<ll>& xx, const vector<ll>& yy,
    const vector<bool>& alive) {
  ld mx = 0;
  int opt = -1;
  int prev1 = n - 1;
  while (not alive[prev1]) --prev1;
  int prev2 = prev1 - 1;
  while (not alive[prev2]) --prev2;

  cerr << "search for angle" << endl;

  for (int i = 0; i < n; ++i) {
    if (not alive[i]) continue;
    ld a = angle(xx[prev2] - xx[prev1], yy[prev2] - yy[prev1],
        xx[i] - xx[prev1], yy[i] - yy[prev1]);
    cerr << "angle " << a << endl;
    if (a > mx) {
      mx = a;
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
