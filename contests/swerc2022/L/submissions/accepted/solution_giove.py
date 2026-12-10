
def solve():
    n, h = list(map(int, input().strip().split()))
    x = list(map(int, input().strip().split()))

    # print(x)

    sol = {
        (l, l): h
        for l in range(n)
    }

    for d in range(1, n):
        for l in range(n-d):
            r = l + d
            sol[l, r] = min(sol[l, m] + sol[m+1, r] for m in range(l, r)) - max(0, h + 1 - (x[r] - x[l] + 1) // 2)

            # print(f'Sol {l} {r}: {sol[l, r]}')

    print(sol[0, n-1])


if __name__ == '__main__':
    solve()
