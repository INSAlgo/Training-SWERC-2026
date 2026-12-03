"""Problem H — Have You Been To Baden-Württemberg?

Each sticker spells NWERC. Every letter appears once, so a visible
character at position i comes from a sticker that starts at i - offset.
The answer is the number of distinct start positions.
"""

STICKER = "NWERC"
OFFSET = {char: index for index, char in enumerate(STICKER)}

s = input().strip()
starts = {i - OFFSET[char] for i, char in enumerate(s)}
print(len(starts))
