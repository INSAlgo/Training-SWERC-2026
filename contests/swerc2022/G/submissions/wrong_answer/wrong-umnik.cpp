#include <bits/stdc++.h>
using namespace std;
 
const int N = 100100;
int n;
vector<int> g[N];
int h[N];
int b[N][2];
 
void dfs(int v, int p) {
    for (int u : g[v]) if (u != p) {
        h[u] = h[v] ^ 1;
        dfs(u, v);
        int x = max(u, b[u][0]);
        for (int i = 0; i < 2; i++)
            if (x > b[v][i])
                swap(x, b[v][i]);
    }
}
 
int main()
{
    scanf("%d", &n);
    if (n % 2 == 0) {
        printf("%d\n", n);
        return 0;
    }
    for (int i = 1; i < n; i++) {
        int v, u;
        scanf("%d%d", &v, &u);
        g[v].push_back(u);
        g[u].push_back(v);
    }
    dfs(n, 0);
    int ans = 0;
    for (int v = 1; v < n; v++) {
        if ((int)g[v].size() == 1) ans = max(ans, v);
        if (h[v])
            ans = max(ans, v);
        else
            ans = max(ans, b[v][1]);
    }
    if ((int)g[n].size() == 1) ans = n;
    
    /*int k = 2;
    for (int u : g[n]) {
        if (k > 0 && (b[u][0] == b[n][0] || b[u][0] == b[n][1]))
            k--;
        else
            ans = max(ans, b[u][0]);
    }*/
    
    printf("%d\n", ans);
}
