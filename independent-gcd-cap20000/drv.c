#include "bplcgcd/decoder.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
int main(int argc,char**argv){
 unsigned long long lim=argc>1?strtoull(argv[1],0,10):0; int n,r,frames; long budget; char info[64];
 if(scanf("%d %d %d %ld %63s",&n,&r,&frames,&budget,info)!=5) return 2;
 BinaryMatrix H={0}; binary_matrix_init(&H,r,n);
 for(int i=0;i<r;i++){ char s[64]; scanf("%63s",s); /* hex, up to 128 bits */
  unsigned __int128 v=0; for(char*c=s;*c;c++){ int d=*c<='9'?*c-'0':*c-'a'+10; v=(v<<4)|d;}
  for(int j=0;j<n;j++) H.data[i*n+j]=(v>>j)&1;}
 BinarySystematic F={0}; if(binary_matrix_systematize(&H,&F)){fprintf(stderr,"sys\n");return 3;}
 DecodeConfig cfg={.decoder_name="gcd",.candidate_limit=lim};
 double *llr=malloc(n*sizeof(double)); BitVector est; int fe=0,inv=0,trunc=0; double cpu=0; double mx=0;
 for(int f=0;f<frames;f++){ char s[64]; scanf("%63s",s); unsigned __int128 v=0; for(char*c=s;*c;c++){int d=*c<='9'?*c-'0':*c-'a'+10; v=(v<<4)|d;}
  for(int j=0;j<n;j++){long x; scanf("%ld",&x); llr[j]=(double)x;}
  DecodeInput in={.mode=DECODE_CLASSICAL,.h=&H,.length=n,.llr=llr,.systematic=&F};
  DecodeResult res={0}; bit_vector_init(&res.estimate,n); decode_result_reset(&res);
  struct timespec a,b; clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&a);
  DecodeStatus st=decoder_decode(&cfg,&in,&res);
  clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&b); double t=(b.tv_sec-a.tv_sec)*1e9+(b.tv_nsec-a.tv_nsec); cpu+=t; if(t>mx)mx=t;
  if(st==DECODE_TRUNCATED) trunc++;
  int bad=0; if(!res.candidate_valid){inv++;bad=1;} else for(int j=0;j<n;j++) if(res.estimate.data[j]!=(unsigned)((v>>j)&1)){bad=1;break;}
  fe+=bad; bit_vector_free(&res.estimate);}
 printf("fe=%d invalid=%d trunc=%d cpu_ns_per_frame=%.0f max_ns=%.0f\n",fe,inv,trunc,cpu/frames,mx); return 0;}
