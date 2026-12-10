n = int(input())

a = input().split()
b = input().split()
b_pos = {value:i for i, value in enumerate(b)}

values = [0 for _ in range(n)]

for i in range(n):
    key = i - b_pos[a[i]]
    if key < 0:
        key += n
    values[key] += 1

print(n - max(values))
