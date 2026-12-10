#include <bits/stdc++.h>

using namespace std;
#define MAXN 105
#define F first
#define S second
typedef pair<int, int> pii;
typedef vector<vector<int>> graph;
typedef pair<vector<int>, graph> c_graph;

int diam;
int vis[1000005];

graph init_graph(int n) {
  graph g;
  for (int i = 0; i < n; i++)
    g.push_back(vector<int>());
  return g;
}

c_graph init_cgraph(int n) {
  graph g = init_graph(n);
  vector<int> c(n, 0);
  return c_graph(c, g);
}

c_graph double_graph(c_graph& cg, int n, int m) {
  graph g = init_graph(2 * n);
  vector<int> c(2 * n, 0);
  for (int i = 0; i < n; i++) {
    c[i] = c[i + n] = cg.F[i];
    g[i].push_back(i + n);
    g[i + n].push_back(i);
  }
  
  for (int i = 0; i < n; i++)
    for (int j = 0; j < int(cg.S[i].size()); j++) {
      int v = cg.S[i][j];
      if (cg.F[i] == cg.F[v]) {
	g[i].push_back(v);
	g[v].push_back(i);
	g[i + n].push_back(v + n);
	g[v + n].push_back(i + n);
      }
      else {
	g[i].push_back(v + n);
	g[v + n].push_back(i);
	g[i + n].push_back(v);
	g[v].push_back(i + n);
      }
    }

  return c_graph(c, g);
}

void calc(graph& g, int ini) {
  queue<pii> q;
  q.push(pii(ini, 0));
  int n = int(g.size());

  for (int i = 0; i < n; i++)
    vis[i] = -1;
  vis[ini] = 0;

  while (!q.empty()) {
    pii nx = q.front();
    q.pop();

    int cr = nx.F;
    int dis = nx.S;

    for (int i = 0; i < int(g[cr].size()); i++) {
      int ncr = g[cr][i];
      int ndis = dis + 1;

      if (vis[ncr] != -1 && vis[ncr] <= ndis)
	continue;
      vis[ncr] = ndis;
      q.push(pii(ncr, ndis));
    }
  }

  for (int i = 0; i < n; i++)
    diam = max(diam, vis[i]);
}

int main() {
  int n, m, k;
  scanf("%d %d %d", &n, &m, &k);

  c_graph cg = init_cgraph(n);

  for (int i = 0; i < n; i++)
    scanf("%d", &cg.F[i]);

  int a, b;
  for (int i = 0; i < m; i++) {
    scanf("%d %d", &a, &b);
    a--, b--;
    cg.S[a].push_back(b);
    cg.S[b].push_back(a);
  }

  diam = 0;
  for (int i = 0; i < n; i++)
    calc(cg.S, i);

  printf("%d\n", diam);
  
  return 0;
}
