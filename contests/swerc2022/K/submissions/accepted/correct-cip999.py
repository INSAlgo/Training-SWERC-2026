def solve():
    n, m = map(int, input().strip().split())

    edges = []
    deg = [0] * (n + 1)
    for _ in range(m):
        u, v = map(int, input().strip().split())
        edges.append((u, v))
        deg[u] += 1
        deg[v] += 1
    
    c = [1] * (m + 1)
    non_full = [v for v in range(1, n + 1) if deg[v] < n - 1]

    if len(non_full) > 0:
        r = non_full[0]
        for i, e in enumerate(edges):
            if r in e: c[i + 1] = 2
    else:
        if n == 3:
            c = [1, 1, 2, 3]
        else:
            first = True
            for i, e in enumerate(edges):
                if 1 in e:
                    if first: c[i + 1] = 2
                    else: c[i + 1] = 3
                    first = False

    print(max(c))
    print(*c[1:])


t = int(input().strip())
for _ in range(t): solve()
