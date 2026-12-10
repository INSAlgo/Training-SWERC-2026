#include <iostream>
#include <vector>
#include <array>
#include <queue>

using namespace std;

constexpr int INF = 1000000;

int main() {
    int n, m, k;
    cin >> n >> m >> k;

    vector<int> c(n + 1);
    for (int i = 1; i <= n; ++i) cin >> c[i];

    vector<array<vector<pair<int, bool>>, 2>> adj_lists(n + 1);
    for (int j = 1; j <= m; ++j) {
        int u, v;
        cin >> u >> v;
        adj_lists[u][0].push_back({v, c[u] != c[v]});
        adj_lists[u][1].push_back({v, c[u] == c[v]});
        adj_lists[v][0].push_back({u, c[u] != c[v]});
        adj_lists[v][1].push_back({u, c[u] == c[v]});
    }

    auto bfs = [&](int r) {
        vector<vector<int>> distances(n + 1, vector<int>(2, INF));
        queue<pair<int, bool>> bfs_queue;
        distances[r][0] = 0;
        bfs_queue.push({r, false});

        while (!bfs_queue.empty()) {
            auto [v, p] = bfs_queue.front();
            bfs_queue.pop();
            for (auto [u, q] : adj_lists[v][p]) {
                if (distances[u][q] == INF) {
                    distances[u][q] = 1 + distances[v][p];
                    bfs_queue.push({u, q});
                }
            }
        }

        return distances;
    };

    int diameter = 0;
    for (int r = 1; r <= n; ++r) {
        auto distances = bfs(r);
        for (int v = 1; v <= n; ++v) {
            for (int d = 0; d <= k; ++d) {
                diameter = max(diameter, min(distances[v][0] + d, distances[v][1] + k - d));
            }
        }
    }

    cout << diameter << endl;
}
