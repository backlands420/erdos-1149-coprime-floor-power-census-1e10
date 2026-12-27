import math, random
from math import isqrt, gcd

def f1(n): return isqrt(n)
def f3(n): return isqrt(n**3)

def bs_floor_pow(n, k):
    # largest m with m^2 <= n^k, via binary search (k=1 or 3)
    t = n**k
    lo, hi = 0, t + 1
    while hi - lo > 1:
        mid = (lo + hi) // 2
        if mid*mid <= t: lo = mid
        else: hi = mid
    return lo

def count(A, B, f):
    return sum(1 for n in range(A, B+1) if gcd(n, f(n)) == 1)

def count_bs(A, B, k):
    return sum(1 for n in range(A, B+1) if gcd(n, bs_floor_pow(n, k)) == 1)

print("validation [1,100]")
print(" isqrt  : f1", count(1,100,f1), "f3", count(1,100,f3))
print(" bsearch: f1", count_bs(1,100,1), "f3", count_bs(1,100,3))

random.seed(1)
for (A,B) in [(9999000000,10000000000),(1999000000,2000000000)]:
    for _ in range(300):
        n = random.randint(A,B)
        assert f1(n)==bs_floor_pow(n,1) and f3(n)==bs_floor_pow(n,3)
    # f3 exactness check at edges
    for n in (A,B):
        r=f3(n); assert r*r<=n**3<(r+1)**2
print("sample/edge checks on windows passed")

for name,(A,B) in [("W1",(9999000000,10000000000)),("W2",(1999000000,2000000000))]:
    print(name, A, B, "f1", count(A,B,f1), "f3", count(A,B,f3))
