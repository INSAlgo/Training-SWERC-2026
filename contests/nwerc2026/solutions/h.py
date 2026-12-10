s = input()

a = "NWERC"
char_pos = {char:index for index, char in enumerate(a)}

res = 1
offset = 0
for index, char in enumerate(s):
    if index-offset != char_pos[char]:
        res += 1
        offset = index - char_pos[char]

print(res)
