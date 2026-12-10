#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

using ll = long long;
using ld = long double;

ld inf = 1e18;

ld mod(ld x, ld y) {
  return sqrt(x * x + y * y);
}

ld area(ld x1, ld x2, ld x3, ld y1, ld y2, ld y3) {
  ld len1 = mod(x1 - x2, y1 - y2);
  ld len2 = mod(x3 - x2, y3 - y2);
  if (len1 < 0.5 or len2 < 0.5) return 0;  // at least 1 if nonzero
  ld scal = (x1 - x2) * (x3 - x2) + (y1 - y2) * (y3 - y2);
  ld angle = acos(scal / (len1 * len2));
  return len1 * len2 * sin(angle) / 2;
}

int find_position(int n, const vector<ll>& xx, const vector<ll>& yy,
    const vector<bool>& alive) {
  ld mn = inf;
  int opt = -1;
  int prev1 = n - 1;
  while (not alive[prev1]) --prev1;
  int prev2 = prev1 - 1;
  while (not alive[prev2]) --prev2;
  for (int i = 0; i < n; ++i) {
    if (not alive[i]) continue;
    ld a = area(xx[prev2], xx[prev1], xx[i], yy[prev2], yy[prev1], yy[i]);
    if (a < mn) {
      mn = a;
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
