import sys

n, m = map(int, sys.stdin.readline().split())
x = [0] + list(map(int, sys.stdin.readline().split()))

p = list(range(1, n + 1))
p.sort(key=lambda i: -x[i])
p = [0] + p

xx = lambda i: x[p[i]]

k = [i for i in range(n + 1) if i == 0 or xx(i) > m // i][-1]

if k == 0:
    print("Alessia")
    sys.stdout.flush()
    chosen = [False] * (m + 1)
    for t in range(1, n + 1):
        y, last, a, = xx(t), 0, 0
        for i in range(1, m + 1):
            if chosen[i]: last = i
            if not chosen[i] and i - last == y:
                a = last + 1
                break
        print(y, a)
        sys.stdout.flush()
        b = int(sys.stdin.readline())
        chosen[b] = True
else:
    print("Bernardo")
    sys.stdout.flush()
    for _ in range(n):
        y, a = map(int, sys.stdin.readline().split())
        done = False
        for i in range(a, a + y):
            if i % xx(k) == 0:
                print(i)
                done = True
                break
        if not done: print(a)
        sys.stdout.flush()
