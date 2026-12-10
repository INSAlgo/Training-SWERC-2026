#include<iostream>
#include<vector>
#include<queue>
#include<tuple>
using namespace std;

using vi = vector<int>;
using vvi = vector<vi>;

void dfs(int act, vvi &edges, vi &depth, vi &father)
{
  for (int next: edges[act])
  if (next != father[act])
  {
    father[next] = act;
    depth[next] = depth[act]+1;
    dfs(next, edges, depth, father);
  }
}

int main()
{
  int n; cin >> n;
  
  vvi edges(n);
  for (int i=0; i<n-1; i++)
  {
    int a, b; cin >> a >> b;
    edges[a-1].push_back(b-1);
    edges[b-1].push_back(a-1);
  }
  
  vi depth(n), father(n,-1);
  dfs(n-1, edges, depth, father);
  
  int result=-1;
  
  // if n is even, Alice can get n.
  if (n % 2 == 0)
    result = n-1;
  
  for (int i=0; i<n; i++)
  {
    // Alice can get even depth nodes
    if (depth[i] % 2 == 1)
      result = max(result, i);
    
    // Alice can get leaves
    if (edges[i].size() <= 1)
      result = max(result, i);
  }
  
  vi degree(n);
  for (int i=0; i<n; i++)
    degree[i] = edges[i].size()-1;
  
  auto weight = [&degree,&father](int j)
  {
    if (degree[father[j]] > 1)
      return 1; // ok to remove
    return -father[j]; // priority
  };
  
  priority_queue<pair<int,int>> q;
  for (int i=0; i<n-1; i++)
    if (degree[i] == 0)
      q.push({weight(i),i});
  
  // remove leaves greedily
  for (int t=0; t<n-3; t++)
  {
    int w,i;
    tie(w,i) = q.top(); q.pop();
    while (w != weight(i))
    {
      q.push({weight(i), i});
      tie(w,i) = q.top(); q.pop();
    }
    
    int j = father[i];
    if (--degree[j] == 0)
    {
      q.push({weight(j),j});
      if (t % 2 == 1)
        result = max(result, j);
    }
  }
  
  cout << result+1 << endl;
}
