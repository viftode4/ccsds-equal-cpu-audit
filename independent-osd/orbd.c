#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef unsigned __int128 u;
static u P(const char*s){u v=0;for(;*s;s++){int d=*s<='9'?*s-'0':*s-'a'+10;v=(v<<4)|d;}return v;}
static int pc(u v){return __builtin_popcountll((unsigned long long)v)+__builtin_popcountll((unsigned long long)(v>>64));}
int n,r,F;u Hh[64];u cols[128];long Q,q;u hdv;u syn0;int perm[128];u found;int ok;
/* syndrome as 64-bit from column table */
unsigned long long col[128];unsigned long long s0;
static void rec(int w,int minr,unsigned long long s,u e){ /* remaining weight w, next rank >= minr */
 if(ok||q>=Q)return;
 if(w==0){q++;if(s==s0){ok=1;found=e;}return;}
 for(int rk=minr;rk<=w&&rk<=n;rk++){ if(w-rk!=0&&w-rk<rk+1)continue; /* need next part > rk or exact */
  int j=perm[rk-1];rec(w-rk,rk+1,s^col[j],e|((u)1<<j)); if(ok||q>=Q)return;}
}
int main(int c,char**v){Q=atol(v[1]);long b;char info[64];scanf("%d %d %d %ld %63s",&n,&r,&F,&b,info);
 char s[64];for(int i=0;i<r;i++){scanf("%63s",s);Hh[i]=P(s);}
 for(int j=0;j<n;j++){unsigned long long cc=0;for(int i=0;i<r;i++)if((Hh[i]>>j)&1)cc|=1ULL<<i;col[j]=cc;}
 int fe=0;
 for(int f=0;f<F;f++){scanf("%63s",s);u tx=P(s);double x[128];for(int j=0;j<n;j++){long y;scanf("%ld",&y);x[j]=y;}
  for(int j=0;j<n;j++)perm[j]=j;
  for(int a=0;a<n;a++)for(int d=a+1;d<n;d++)if(fabs(x[perm[d]])<fabs(x[perm[a]])){int t=perm[a];perm[a]=perm[d];perm[d]=t;}
  u hd=0;s0=0;for(int j=0;j<n;j++)if(x[j]<0){hd|=(u)1<<j;s0^=col[j];}
  q=0;ok=0;found=0;
  for(int W=0;W<=n*(n+1)/2&&!ok&&q<Q;W++)rec(W,1,0,0);
  {unsigned long long st=0;for(int j=0;j<n;j++)if((tx>>j)&1)st^=col[j];static int pr=0;if(pr++<3)fprintf(stderr,"txsyn %llx ok %d q %ld nerr %d\n",st,ok,q,pc(hd^tx));}u out=ok?(hd^found):hd; if(out!=tx)fe++;
 }
 printf("orbgrand Q=%ld FE %d/%d\n",Q,fe,F);}
