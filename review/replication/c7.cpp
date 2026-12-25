// C7: A^s then B on rings; reports density, defect density (000 / 111 / 00) and extinction time.
#include "ca.h"
double patt(const Row&x,int m,u64 p){vector<double>c(1<<m);words(x,m,c);return c[p]/(64.*x.size());}
int main(int c,char**v){int A=atoi(v[1]),s=atoi(v[2]),B=atoi(v[3]);size_t W=atol(v[4]);long T=atol(v[5]);int seeds=atoi(v[6]);
 for(int q=1;q<=seeds;q++){Rng g(1000+q);Row x=coins(W,g),y(W);for(int t=0;t<s;t++)step(x,y,A);
  double d0=dens(x);printf("A=%d^%d B=%d N=%zu seed%d dens %.4f 00:%.2e 000:%.2e 111:%.2e |",A,s,B,W*64,q,d0,patt(x,2,0),patt(x,3,0),patt(x,3,7));
  long nx=1,t=0;for(;t<T;){step(x,y,B);t++;if(t==nx){double d=dens(x);printf(" t%ld:%.4f",t,d);nx*=4;if(d==0)break;}}printf(" end t%ld:%.5f\n",t,dens(x));fflush(stdout);}}
