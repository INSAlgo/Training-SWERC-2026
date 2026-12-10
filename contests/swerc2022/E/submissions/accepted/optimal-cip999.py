import sys

INF = 1e18

class Point:
    def __init__(self, x: int, y: int):
        self.x = x
        self.y = y

    def __sub__(self, other):
        return Point(self.x - other.x, self.y - other.y)
    
    def __mul__(self, other) -> int:
        return self.x * other.y - self.y * other.x

n = int(input().strip())
points = []
for i in range(n):
    x, y = map(int, input().strip().split())
    points.append((i + 1, Point(x, y)))

if n % 2 == 0:
    print('Alberto')
    sys.stdout.flush()
    play = True
else:
    print('Beatrice')
    sys.stdout.flush()
    play = False

def area(A: Point, B: Point, C: Point) -> int:
    return abs((B - A) * (C - A))

def minimum_area_triangle() -> int:
    min_area = INF
    min_idx = -1
    k = len(points)
    for i in range(k):
        cur_area = area(points[(i + k - 1) % k][1], points[i][1], points[(i + 1) % k][1])
        if cur_area < min_area:
            min_area = cur_area
            min_idx = i
    p = points[min_idx][0]
    points.pop(min_idx)
    return p

while len(points) >= 3:
    if play:
        print(minimum_area_triangle())
        sys.stdout.flush()
    else:
        q = int(input().strip())
        points.pop([i for i, x in enumerate(points) if x[0] == q][0])
    play ^= True
