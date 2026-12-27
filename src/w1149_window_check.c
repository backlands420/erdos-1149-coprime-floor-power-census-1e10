#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
static inline u64 isqrt128(u128 v){ u64 x=(u64)sqrtl((long double)v); while((u128)x*x>v) x--; while((u128)(x+1)*(x+1)<=v) x++; return x; }
static inline u64 gcd(u64 a,u64 b){ while(b){u64 t=a%b;a=b;b=t;} return a; }
int main(int c,char**v){ int e=atoi(v[1]); u64 A=strtoull(v[2],0,10),B=strtoull(v[3],0,10),k=0; for(u64 n=A;n<=B;n++){ u128 x=(e==1)?(u128)n:(u128)n*n*n; if(gcd(n,isqrt128(x))==1)k++; } printf("alpha=%d/2 window [%llu,%llu] count=%llu\n",e,(unsigned long long)A,(unsigned long long)B,(unsigned long long)k); return 0;}
