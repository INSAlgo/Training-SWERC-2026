n = int(input().strip())
s = input().strip()

negative = s.count('-')
positive = n - negative
d = negative - positive

q = int(input().strip())

for _ in range(q):
    a, b = map(int, input().split())
    if d == 0:
        print('YES')
    elif a == b:
        print('NO')
    else:
        k = b * d // (a - b)
        if k * (a - b) == b * d and -negative <= k <= positive:
            print('YES')
        else:
            print('NO')
