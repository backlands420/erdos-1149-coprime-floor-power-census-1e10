// Erdos 1149: C(alpha,N) = #{1<=n<=N : gcd(n, floor(n^alpha))=1}, alpha=1/2 and 3/2.
// floor(n^(e/2)) = isqrt(n^e) exact in unsigned __int128. usage: c1149 e N   (e=1 or 3)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <omp.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
static inline u64 isqrt128(u128 v){ u64 x=(u64)sqrtl((long double)v); while((u128)x*x>v) x--; while((u128)(x+1)*(x+1)<=v) x++; return x; }
static inline u64 gcd(u64 a,u64 b){ if(!a)return b; if(!b)return a; int s=__builtin_ctzll(a|b); a>>=__builtin_ctzll(a); do{ b>>=__builtin_ctzll(b); if(a>b){u64 t=a;a=b;b=t;} b-=a; }while(b); return a<<s; }
int main(int argc,char**argv){
  int e=atoi(argv[1]); u64 N=strtoull(argv[2],0,10);
  u64 cp[16]; int nc=0; for(u64 p=10;p<=N;p*=10) cp[nc++]=p;
  u64 CH=1<<22; u64 nch=(N+CH-1)/CH; u64*cnt=calloc(nch+1,8);
  #pragma omp parallel for schedule(dynamic,1)
  for(u64 c=0;c<nch;c++){ u64 lo=c*CH+1, hi=lo+CH-1; if(hi>N)hi=N; u64 k=0; // split at checkpoints handled by recount below
    for(u64 n=lo;n<=hi;n++){ u128 v=(e==1)?(u128)n:(u128)n*n*n; u64 f=isqrt128(v); if(gcd(n,f)==1)k++; }
    cnt[c]=k; }
  // checkpoint counts need partial chunks: recompute the chunk containing each checkpoint boundary separately
  u64 run=0; int ci=0; u64 base=0;
  for(u64 c=0;c<nch;c++){ u64 lo=c*CH+1, hi=lo+CH-1; if(hi>N)hi=N;
    while(ci<nc && cp[ci]<=hi){ // checkpoint inside this chunk
      u64 k=0; for(u64 n=lo;n<=cp[ci];n++){ u128 v=(e==1)?(u128)n:(u128)n*n*n; if(gcd(n,isqrt128(v))==1)k++; }
      printf("alpha=%d/2 N=%llu count=%llu\n",e,(unsigned long long)cp[ci],(unsigned long long)(run+k)); ci++; }
    run+=cnt[c]; }
  printf("alpha=%d/2 N=%llu count=%llu\n",e,(unsigned long long)N,(unsigned long long)run);
  return 0; }
