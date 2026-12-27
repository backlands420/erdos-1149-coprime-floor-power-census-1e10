# Own check for #1149, written from the definition.
# alpha=1/2: floor(sqrt n)=m on [m^2,(m+1)^2-1]; count n there coprime to m by Moebius over the
# squarefree divisors of m (exact, covers every n up to N; no per-n loop).
# alpha=3/2: direct count with math.isqrt up to 10^6, compared with the census.
import sys
from math import isqrt, gcd
def sqfree_divs(m):
    ps=[];x=m;p=2
    while p*p<=x:
        if x%p==0:
            ps.append(p)
            while x%p==0: x//=p
        p+=1
    if x>1: ps.append(x)
    ds=[(1,1)]
    for p in ps: ds+= [(d*p,-s) for d,s in ds]
    return ds
def cop_upto(x,m,ds): return sum(s*(x//d) for d,s in ds)
def C_half(N):
    tot=0; M=isqrt(N)
    for m in range(1,M+1):
        lo=m*m; hi=min((m+1)**2-1,N); ds=sqfree_divs(m)
        tot+=cop_upto(hi,m,ds)-cop_upto(lo-1,m,ds)
    return tot
def C_32(N): return sum(1 for n in range(1,N+1) if gcd(n,isqrt(n**3))==1)
census={}
for l in open(sys.argv[1]):
    a,N,c=[t.split('=')[1] for t in l.split()]; census[(a,int(N))]=int(c)
bad=0
for k in range(1,11):
    N=10**k; v=C_half(N); ok=v==census[('1/2',N)]; bad+=not ok
    print('alpha=1/2 N=10^%d'%k, v, 'OK' if ok else 'MISMATCH')
for k in range(1,7):
    N=10**k; v=C_32(N); ok=v==census[('3/2',N)]; bad+=not ok
    print('alpha=3/2 N=10^%d'%k, v, 'OK' if ok else 'MISMATCH')
print('mismatches',bad)
