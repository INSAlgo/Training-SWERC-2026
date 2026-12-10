#include <bits/stdc++.h>
#define N 200100
using namespace std;

int n, a[N], b[N], pos[N];
int main(){
	int T;
	scanf("%d", &T);
	while (T--){
		scanf("%d", &n);
		for (int i = 1; i <= n; i++){
			scanf("%d", &a[i]);
			pos[a[i]] = i;
		}
		for (int i = 1; i <= n; i++){
			scanf("%d", &b[i]);
		}
		
		int prev = n + 1;
		int ans = 0;
		for (int i = n; i > 0; i--){
			if (pos[b[i]] < prev){
				prev = pos[b[i]];
				ans ++;
			} else {
				break;
			}
		}
		
		printf("%d\n", n - ans);
	}
	return 0;
}
