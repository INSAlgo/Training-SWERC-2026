#include <iostream>
#include <cstdlib>
#include <vector>

using namespace std;

int main() {
  srand(424242);
  int n;
  cin >> n;
  int coords = 2 * n;
  while (coords--) {
    int ign;
    cin >> ign;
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
    int opt;
    do {
      opt = rand() % n;
    } while (not alive[opt]);
    cout << opt + 1 << endl;
    alive[opt] = false;

    int p;
    cin >> p;
    --p;
    alive[p] = false;
    cur -= 2;
  }
}
