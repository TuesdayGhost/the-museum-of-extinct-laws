#include <stdint.h>
#include <stdlib.h>
#include <string.h>
typedef uint64_t u;
static u s[4];
static inline u rl(u x,int k){return (x<<k)|(x>>(64-k));}
static u nxt(){u r=rl(s[1]*5,7)*9,t=s[1]<<17;s[2]^=s[0];s[3]^=s[1];s[1]^=s[2];s[0]^=s[3];s[2]^=t;s[3]=rl(s[3],45);return r;}
void ca_seed(u z){for(int i=0;i<4;i++){z+=0x9e3779b97f4a7c15ULL;u y=z;y=(y^(y>>30))*0xbf58476d1ce4e5b9ULL;y=(y^(y>>27))*0x94d049bb133111ebULL;s[i]=y^(y>>31);}}
void ca_rnd(u*a,int n){for(int i=0;i<n;i++)a[i]=nxt();}
void ca_step(int law,const u*a,u*b,int n){
 u m[8];for(int k=0;k<8;k++)m[k]=((law>>k)&1)?~0ULL:0;
 for(int i=0;i<n;i++){u c=a[i],p=a[i?i-1:n-1],q=a[i+1<n?i+1:0];
  u l=(c<<1)|(p>>63),r=(c>>1)|(q<<63);
  u r0=(m[0]&~r)|(m[1]&r),r1=(m[2]&~r)|(m[3]&r),r2=(m[4]&~r)|(m[5]&r),r3=(m[6]&~r)|(m[7]&r);
  u c0=(r0&~c)|(r1&c),c1=(r2&~c)|(r3&c); b[i]=(c0&~l)|(c1&l);}}
/* bit0 of idx = leftmost cell */
void ca_count(const u*a,int n,uint32_t*C){memset(C,0,4096);
 for(int i=0;i<n;i++){u c=a[i],q=a[i+1<n?i+1:0];
  for(int s=0;s<54;s++)C[(c>>s)&1023]++;
  u z=(c>>54)|(q<<10);for(int s=0;s<10;s++)C[(z>>s)&1023]++;}}
/* evolve through seq of (law,steps); counts at each checkpoint in last law: extras ne increasing */
void ca_run(const u*init,int n,const int*seq,int nseq,const int*ex,int ne,uint32_t*out){
 u*a=malloc(8*n),*b=malloc(8*n),*t;memcpy(a,init,8*n);
 for(int k=0;k<nseq;k++)for(int j=0;j<seq[2*k+1];j++){ca_step(seq[2*k],a,b,n);t=a;a=b;b=t;}
 int cur=0;for(int e=0;e<ne;e++){while(cur<ex[e]){ca_step(seq[2*nseq-2],a,b,n);t=a;a=b;b=t;cur++;}ca_count(a,n,out+1024*e);}
 free(a);free(b);}
