#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <cmath>
#include <vector>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <queue>
#include <ctime>
#include <cassert>
#include <complex>
#include <string>
#include <cstring>
#include <chrono>
#include <random>
#include <bitset>
#include <array>
using namespace std;

#ifdef LOCAL
	#define eprintf(...) {fprintf(stderr, __VA_ARGS__);fflush(stderr);}
#else
	#define eprintf(...) 42
#endif

using ll = long long;
using ld = long double;
using uint = unsigned int;
using ull = unsigned long long;
template<typename T>
using pair2 = pair<T, T>;
using pii = pair<int, int>;
using pli = pair<ll, int>;
using pll = pair<ll, ll>;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll myRand(ll B) {
	return (ull)rng() % B;
}

#define pb push_back
#define mp make_pair
#define all(x) (x).begin(),(x).end()
#define fi first
#define se second

clock_t startTime;
double getCurrentTime() {
	return (double)(clock() - startTime) / CLOCKS_PER_SEC;
}

const int N = 55;
int ans[N * N];
vector<int> g[N];
int n;

void solve() {
	int m;
	scanf("%d%d", &n, &m);
	for (int i = 0; i < n; i++)
		g[i].clear();
	for (int i = 0; i < m; i++) {
		ans[i] = 1;
		int v, u;
		scanf("%d%d", &v, &u);
		v--;u--;
		g[v].push_back(i);
		g[u].push_back(i);
	}
	if (m == n * (n - 1) / 2) {
		for (int e : g[0]) ans[e] = 2;
		ans[g[0][0]] = 3;
		printf("3\n");
	} else {
		int v = 0;
		while(v < n && (int)g[v].size() == n - 1) v++;
		assert(v < n);
		for (int e : g[v]) ans[e] = 2;
		printf("2\n");
	}
	for (int i = 0; i < m; i++)
		printf("%d ", ans[i]);
	printf("\n");
}

int main()
{
	startTime = clock();
//	freopen("input.txt", "r", stdin);
//	freopen("output.txt", "w", stdout);
	int t;
	scanf("%d", &t);
	while(t--) solve();

	return 0;
}
