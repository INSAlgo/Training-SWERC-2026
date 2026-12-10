#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;

using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int,int>;

pii dfs(int act, int prev, int depth, vvi &edges)
{
  pii res = {-1, -1};
  
  if (edges[act].size() <= 1)
    // Alice can get leaves
    res.first = act;
  
  if (depth % 2 == 0)
    // max id of an even depth
    res.second = act; 
    
  if (depth % 2 == 1)
    // Alice can get odd depth nodes
    res.first = act; 
    
  vi vals; // even depth nodes
  if (depth > 0)
    vals.push_back(edges.size()-1);
  
  for (int next: edges[act])
  if (next != prev)
  {
    pii tmp = dfs(next, act, depth+1, edges);
    res.first = max(res.first, tmp.first);
    res.second = max(res.second, tmp.second);
    
    if (tmp.second != -1)
      vals.push_back(tmp.second);
  }
  
  sort(vals.begin(), vals.end(), greater<int>());
  if (depth % 2 == 0 && vals.size() > 2)
    res.first = max(res.first, vals[2]);
  
  return res;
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
  
  if (n % 2 == 1)
    cout << dfs(n-1, -1, 0, edges).first+1 << endl;
  else
    cout << n << endl;
}
