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

const ll INF = (ll)1e15;
const int N = 505;
int n;
ll a[N];
ll dp[N][N];
int par[N][N];

ll restore(int l, int r, ll H) {
	if (r - l <= 1) return 0;
	ll res = max(0LL, H + 1 - (a[r - 1] - a[l] + 1) / 2);
	res += restore(l, par[l][r], H);
	res += restore(par[l][r], r, H);
	return res;
}

int main()
{
	startTime = clock();
//	freopen("input.txt", "r", stdin);
//	freopen("output.txt", "w", stdout);

	ll H;
	scanf("%d%lld", &n, &H);
	for (int i = 0; i < n; i++)
		scanf("%lld", &a[i]);
	for (int i = 0; i < n; i++)
		for (int j = i + 1; j <= n; j++)
			dp[i][j] = -INF;
	for (int i = 0; i < n; i++)
		dp[i][i + 1] = 0;
	for (int len = 2; len <= n; len++)
		for (int l = 0; l + len <= n; l++) {
			int r = l + len;
			for (int m = l + 1; m < r; m++) {
				if (dp[l][r] >= dp[l][m] + dp[m][r]) continue;
				dp[l][r] = dp[l][m] + dp[m][r];
				par[l][r] = m;
			}
			dp[l][r] -= (a[r - 1] - a[l] + 1) / 2;
		}
	printf("%lld\n", H * n - restore(0, n, H));

	return 0;
}
