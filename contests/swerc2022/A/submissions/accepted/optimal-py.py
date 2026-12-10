import sys

MAXTIME = 1440
WALKTIME = 120

t = int(sys.stdin.readline().strip())

for _ in range(t):
    n = int(sys.stdin.readline().strip())
    a = list(map(int, sys.stdin.readline().split()))
    walk_count = 0
    for s, t in zip([0] + a, a + [MAXTIME]):
        walk_count += (t - s) // WALKTIME
    print('YES' if walk_count >= 2 else 'NO')
