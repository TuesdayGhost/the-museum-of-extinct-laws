// ETERNAL RETURN: how close is B^t to a pure shift, cell by cell? Measures min over shifts d in
// {-t..t step} of the fraction of cells where B^t x != shift_d x (and != its complement).
#include "laws.hpp"
int main(){int surj[]={30,45,60,75,90,105,106,120,150,154,166,180,210};size_t W=1<<15;
  printf("B,start,t,bestshift,mismatch\n");
  #pragma omp parallel for collapse(2) schedule(dynamic)
  for(int k=0;k<13;k++)for(int a=0;a<3;a++){int B=surj[k];int As[3]={204,200,232};Rng g(B*10+a);Ring X(W);X.random(g);X.run(As[a],1);auto x0=X.w;int t=0;std::string o;
    for(int T=1;T<=256;T*=2){X.run(B,T-t);t=T;double best=2;int bd=0;size_t n=W;for(int d:{-T,0,T}){size_t diff=0;for(size_t i=0;i<n;i++){long p=((long)i*64+d+(long)n*64)%((long)n*64);size_t q=p>>6;int r=p&63;u64 s=r?(x0[q]>>r)|(x0[(q+1)%n]<<(64-r)):x0[q];diff+=__builtin_popcountll(s^X.w[i]);}double f=diff/(64.0*n);f=std::min(f,1-f);if(f<best){best=f;bd=d;}}
      char b[99];snprintf(b,99,"%d,%d,%d,%d,%.6f\n",B,As[a],T,bd,best);o+=b;}
    #pragma omp critical
    fputs(o.c_str(),stdout);}}
