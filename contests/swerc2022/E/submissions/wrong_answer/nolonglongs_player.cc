#include <iostream>
#include <vector>
 
using namespace std;
 
int inf = 2e9;
 
int area(int x1, int x2, int x3, int y1, int y2, int y3) {
  return (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1);
}
 
int find_position(int n, const vector<int>& xx, const vector<int>& yy,
    const vector<bool>& alive) {
  int mn = inf;
  int opt = -1;
  int prev1 = n - 1;
  while (not alive[prev1]) --prev1;
  int prev2 = prev1 - 1;
  while (not alive[prev2]) --prev2;
  
  for (int i = 0; i < n; ++i) {
    if (not alive[i]) continue;
    int a = area(xx[prev2], xx[prev1], xx[i], yy[prev2], yy[prev1], yy[i]);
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
  vector<int> xx(n), yy(n);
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
