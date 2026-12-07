#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef unsigned __int128 u;
static u P(const char*s){u v=0;for(;*s;s++){int d=*s<='9'?*s-'0':*s-'a'+10;v=(v<<4)|d;}return v;}
static int pc(u v){return __builtin_popcountll((unsigned long long)v)+__builtin_popcountll((unsigned long long)(v>>64));}
int NP=2,SH=8;int n,r,F,ord,W2=64;u Hh[64];
int main(int c,char**v){ord=atoi(v[1]);if(c>2)W2=atoi(v[2]);if(c>3)NP=atoi(v[3]);if(c>4)SH=atoi(v[4]);long b;char info[64];scanf("%d %d %d %ld %63s",&n,&r,&F,&b,info);
 char s[64];for(int i=0;i<r;i++){scanf("%63s",s);Hh[i]=P(s);}
 /* generator: nullspace */
 u A[64];for(int i=0;i<r;i++)A[i]=Hh[i];int piv[64],np=0,row=0;
 for(int cc=0;cc<n&&row<r;cc++){int p=-1;for(int i=row;i<r;i++)if((A[i]>>cc)&1){p=i;break;}if(p<0)continue;u t=A[row];A[row]=A[p];A[p]=t;
  for(int i=0;i<r;i++)if(i!=row&&((A[i]>>cc)&1))A[i]^=A[row];piv[np++]=cc;row++;}
 int isp[128]={0};for(int i=0;i<np;i++)isp[piv[i]]=1;int fr[128],k=0;for(int j=0;j<n;j++)if(!isp[j])fr[k++]=j;
 u G[128];for(int q=0;q<k;q++){u g=(u)1<<fr[q];for(int i=0;i<np;i++)if((A[i]>>fr[q])&1)g|=(u)1<<piv[i];G[q]=g;}
 int fe=0,miss=0;
 for(int f=0;f<F;f++){scanf("%63s",s);u tx=P(s);double x[128];for(int j=0;j<n;j++){long y;scanf("%ld",&y);x[j]=y;}
  static double TB[16][256];for(int bb=0;bb<16;bb++)for(int q=0;q<256;q++){double m=0;for(int t=0;t<8;t++)if((q>>t)&1&&8*bb+t<n)m+=fabs(x[8*bb+t]);TB[bb][q]=m;}
  int perm[128];for(int j=0;j<n;j++)perm[j]=j;
  for(int a=0;a<n;a++)for(int d=a+1;d<n;d++)if(fabs(x[perm[d]])>fabs(x[perm[a]])){int t=perm[a];perm[a]=perm[d];perm[d]=t;}
  u hd;double bm=1e30;u best=0;int perm0[128];for(int j=0;j<n;j++)perm0[j]=perm[j];
  for(int pass=0;pass<NP;pass++){ for(int j=0;j<n;j++)perm[j]=perm0[(j+pass*SH)%n];
  /* systematize G over columns in perm order */
  u M[128];for(int q=0;q<k;q++)M[q]=G[q];int pv[128],rw=0;
  for(int jj=0;jj<n&&rw<k;jj++){int cc=perm[jj];int p=-1;for(int i=rw;i<k;i++)if((M[i]>>cc)&1){p=i;break;}if(p<0)continue;u t=M[rw];M[rw]=M[p];M[p]=t;
   for(int i=0;i<k;i++)if(i!=rw&&((M[i]>>cc)&1))M[i]^=M[rw];pv[rw]=cc;rw++;}
  hd=0;for(int j=0;j<n;j++)if(x[j]<0)hd|=(u)1<<j;
  u base=0;for(int i=0;i<k;i++)if((hd>>pv[i])&1)base^=M[i];
  /* codeword with info bits = hd on pivots */

  #define EVAL(cw) {u e=(cw)^hd;double m=0;for(int bb=0;bb<16;bb++)m+=TB[bb][(unsigned)((e>>(8*bb))&255)];if(m<bm){bm=m;best=(cw);}}
  EVAL(base);
  if(ord>=1)for(int i=0;i<k;i++){u c1=base^M[i];EVAL(c1);
   if(ord>=2&&i>=k-W2)for(int j=i+1;j<k;j++){u c2=c1^M[j];EVAL(c2);
    if(ord>=3)for(int l=j+1;l<k;l++){u c3=c2^M[l];EVAL(c3);}}}
  }
  if(best!=tx)fe++;
  double mt=0;u e=tx^hd;for(int j=0;j<n;j++)if((e>>j)&1)mt+=fabs(x[j]);if(mt<bm-1e-9)miss++;
 }
 printf("order %d FE %d/%d search_miss %d\n",ord,fe,F,miss);}
