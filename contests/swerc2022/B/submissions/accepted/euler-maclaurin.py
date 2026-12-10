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


bernoulli = [1, 1/6, -1/30, 1/42, -1/30, 5/66, -691/2730, 7/6, -3617/510, 43867/798, -174611/330]

def inverse_power_sum(k, b):
    a = 5
    if b <= a:
        return sum(i**(-k) for i in range(1, b + 1))
    fact = 1
    de = [-k * a**(-(k + 1)), -k * b**(-(k + 1))]
    residual = 0
    for h in range(1, 11):
        fact *= (2 * h * (2 * h - 1))
        residual += bernoulli[h] / fact * (de[1] - de[0])
        de = [de[0] * ((k + 2 * h) * (k + 2 * h - 1)) / a**2, de[1] * ((k + 2 * h) * (k + 2 * h - 1)) / b**2]
    return sum(i**(-k) for i in range(1, a)) \
        + (log(b / a) if k == 1 else (a**(-(k - 1)) - b**(-(k - 1))) / (k - 1)) \
        + 0.5 * (a**(-k) + b**(-k)) \
        + residual

def compute_probabilities(h: int):
    x = FPS(coeff=([0] + [(1 if j % 2 else -1) / j * inverse_power_sum(j, h - 2) for j in range(1, FPS.MAXDEG)]))
    # Taking exp(x/8)**8 seems to be more numerically stable :)
    y = exp(x * (1.0 / 8))
    y = y * y
    y = y * y
    y = y * y
    return [0] + (y * (1 / (h - 1))).coefficients

n, m = map(int, input().strip().split())
s = list(map(int, input().strip().split()))

p = [compute_probabilities(n - x + 1) for x in s]
suffix = [[sum(p[i][j:]) for j in range(len(p[i]))] for i in range(m)]

print(*[sum(p[i][j] * reduce(lambda x, k: x * suffix[k][j], [h for h in range(m) if h != i], 1) for j in range(FPS.MAXDEG)) for i in range(m)])
