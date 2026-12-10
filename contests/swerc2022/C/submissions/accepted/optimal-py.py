import io,os
input = io.BytesIO(os.read(0,os.fstat(0).st_size)).readline

n = int(input().strip())
s = input().strip() # R -> 82, W -> 87

cur_white = s[:n].count(87)
max_white = cur_white
for i in range(n - 1):
    cur_white -= int(s[i] == 87)
    cur_white += int(s[n + i] == 87)
    max_white = max(max_white, cur_white)

print(max_white)
