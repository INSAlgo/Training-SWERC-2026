#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n;
    string s;

    cin >> n >> s;

    int cur_white = 0;
    int max_white;

    for (int i = 0; i < n; ++i) {
        cur_white += int(s[i] == 'W');
    }
    max_white = cur_white;
    for (int i = 1; i < n; ++i) {
        cur_white -= int(s[i - 1] == 'W');
        cur_white += int(s[i + n - 1] == 'W');
        max_white = max(max_white, cur_white);
    }

    cout << max_white << endl;

    return 0;
}
