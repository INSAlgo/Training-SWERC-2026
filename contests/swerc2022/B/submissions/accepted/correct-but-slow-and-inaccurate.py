from math import log
from functools import reduce

class FPS:
    MAXDEG = 128

    def __repr__(self):
        return str(self.coefficients)

    def __init__(self, deg=MAXDEG, coeff=None):
        self.deg = deg if coeff is None else len(coeff)
        self.coefficients = coeff if coeff is not None else []
        self.resize(self.deg)

    def __add__(self, other):
        self.uniform(other)
        return FPS(coeff=[x + y for x, y in zip(self.coefficients, other.coefficients)])
    
    def __sub__(self, other):
        self.uniform(other)
        return FPS(coeff=[x - y for x, y in zip(self.coefficients, other.coefficients)])

    def __mul__(self, other):
        if isinstance(other, FPS):
            self.uniform(other)
            return FPS(coeff=[
                sum(self.coefficients[i] * other.coefficients[k - i] for i in range(k + 1))
                for k in range(self.deg)
            ])
        else:
            return FPS(coeff=[c * other for c in self.coefficients])
    
    def resize(self, deg):
        if len(self.coefficients) > deg:
            self.coefficients = self.coefficients[:deg]
        elif len(self.coefficients) < deg:
            self.coefficients += [0] * (deg - len(self.coefficients))
        self.deg = deg
        return self
    
    def uniform(self, other):
        if self.deg < other.deg:
            self.resize(other.deg)
        elif self.deg > other.deg:
            other.resize(self.deg)
    
    def copy(self):
        return FPS(coeff=self.coefficients.copy())


def derivative(fps: FPS) -> FPS:
    return FPS(coeff=([c * (k + 1) for k, c in enumerate(fps.coefficients[1:])]))

def integral(fps: FPS) -> FPS:
    ans = FPS(coeff=([0] + [c / (k + 1) for k, c in enumerate(fps.coefficients)]))
    if ans.deg > FPS.MAXDEG:
        ans.resize(FPS.MAXDEG)
    return ans


def exp(fps: FPS) -> FPS:
    dv = derivative(fps)
    f, g = FPS(coeff=[1]), FPS(coeff=[1])
    m = 1
    while m < FPS.MAXDEG:
        g = g * (FPS(coeff=[2]) - f * g)
        q = dv.copy().resize(m - 1).resize(2 * m - 1)
        w = q + g * (derivative(f) - f * q)
        h = fps.copy().resize(2 * m)
        f = f * (FPS(coeff=[1]) + h - integral(w))
        m *= 2
    return f


def exp_negative_one(k: int):
    return -1 if k % 2 else 1


LIMIT = FPS.MAXDEG + 1
LOWER_BOUND = 1000

def compute_probabilities(h: int):
    binoms = [[1] + [0] * (LIMIT - 1) for _ in range(LIMIT)]
    for i in range(1, LIMIT):
        for j in range(1, i + 1):
            binoms[i].append(binoms[i - 1][j - 1] + binoms[i - 1][j])
    lb = min(LOWER_BOUND, h - 1)
    ub = h - 1
    magic_numbers = [None] * LIMIT
    for k in reversed(range(2, LIMIT)):
        magic_numbers[k] = (lb**(-k + 1) - ub**(-k + 1)
            - sum(exp_negative_one(j + k - 1) * binoms[j - 1][k - 2] * magic_numbers[j]
            for j in range(k + 1, LIMIT))) / (k - 1)
    magic_numbers[1] = log(ub / lb) + sum(exp_negative_one(j) / j * magic_numbers[j] for j in range(2, LIMIT))
    for k in range(1, LIMIT):
        magic_numbers[k] += sum(1 / i**k for i in range(1, lb))
    y = exp(FPS(
            coeff=([0] + [exp_negative_one(j + 1) / j * magic_numbers[j] for j in range(1, LIMIT)])
        ) * (1 / 8))
    y = y * y
    y = y * y
    y = y * y
    return [0] + (y * (1 / (h - 1))).coefficients

n, m = map(int, input().strip().split())
s = list(map(int, input().strip().split()))

p = [compute_probabilities(n - x + 1) for x in s]
suffix = [[sum(p[i][j:]) for j in range(len(p[i]))] for i in range(m)]

print(*[sum(p[i][j] * reduce(lambda x, k: x * suffix[k][j], [h for h in range(m) if h != i], 1) for j in range(FPS.MAXDEG)) for i in range(m)])
