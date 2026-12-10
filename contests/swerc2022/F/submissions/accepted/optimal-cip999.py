def solve():
    n = int(input().strip())
    a = list(map(int, input().strip().split()))
    b = list(map(int, input().strip().split()))
    
    a.reverse()
    b.reverse()

    i, j = 0, 0
    while i < n:
        while j < n and b[i] != a[j]: j += 1
        if j == n: break
        i += 1
    
    print(n - i)


t = int(input().strip())

for _ in range(t): solve()
