n, h = list(map(int, input().split(' ')))
a = list(map(int, input().split(' ')))

dp = [[0 for _ in range(n + 1)] for _ in range(n + 1)]
for llen in range(2, n + 1):
	for l in range(n - llen + 1):
		r = l + llen
		for m in range(l + 1, r):
			dp[l][r] = max(dp[l][r], dp[l][m] + dp[m][r])
		dp[l][r] += max(0, h + 1 - (a[r - 1] - a[l] + 1) // 2)
print(str(h * n - dp[0][n]))
