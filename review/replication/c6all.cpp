// C6 for all 256 A: TV(8 cells) at t=0 and t=1000 under 184; plus an A-free coin with the same density.
#include "ca.h"
int main(){size_t W=8192;Rng g(11);Row y(W),c0=coins(W,g),c=c0;int T=1000;for(int t=0;t<T;t++)step(c,y,184);vector<double>k0(256),k1(256);words(c0,8,k0);words(c,8,k1);
 int up=0,down=0,upHalf=0,nHalf=0;double worst=0;for(int a=0;a<256;a++){Row r=coins(W,g);step(r,y,a);double d=dens(r);
  Row b(W);for(auto&w:b){w=0;for(int j=0;j<64;j++)w|=(u64)(g.u()<d)<<j;}
  vector<double>a0(256),a1(256),b1(256),b0(256);words(r,8,a0);words(b,8,b0);for(int t=0;t<T;t++){step(r,y,184);step(b,y,184);}words(r,8,a1);words(b,8,b1);
  double t0=tv(a0,k0),t1=tv(a1,k1),s1=tv(b1,k1),s0=tv(b0,k0);bool half=__builtin_popcount(a)==4;if(t0<.02&&t1<.03)continue;
  if(half){nHalf++;upHalf+=t1>t0;}else{(t1>t0?up:down)++;}
  if(a==18||a==232||a==200||a==1||a==110||a==22||a==54||a==105)printf("A=%d dens %.3f  TV0 %.3f TV1000 %.3f | same-density coin TV0 %.3f TV1000 %.3f\n",a,d,t0,t1,s0,s1);
  if(!half)worst=max(worst,fabs(t1-s1));}
 printf("laws with non-1/2 density: TV grew for %d, shrank for %d; density-1/2 laws: grew %d of %d; max |TV_A - TV_coin| at t=1000 over non-half laws %.3f\n",up,down,upHalf,nHalf,worst);}
