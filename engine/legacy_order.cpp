// LEGACY BY ORDER: how deep in the fossil does its function sit? As in legacy.cpp, but the control worlds copy the fossil's
// statistics up to m-cell words, m = 1..6 (Markov chains of order m-1). Requested by the independent sceptic.
#include "laws.hpp"
struct Obs{double d,a;};
static Obs late(Ring X,int B,int T){Law l(B);for(int i=0;i<T;i++)X.step(l);double d=0,a=0;for(int k=0;k<16;k++){auto w=X.w;X.step(l);for(size_t i=0;i<X.n;i++){d+=__builtin_popcountll(X.w[i]);a+=__builtin_popcountll(X.w[i]^w[i]);}}double N=X.n*64.0*16;return{d/N,a/N};}
int main(int c,char**v){int T=atoi(v[1]);size_t W=atoi(v[2]);const int M=6;vector<int>Bs;for(int B=0;B<256;B++)if(refl(B)>=B&&conj(B)>=B&&conj(refl(B))>=B)Bs.push_back(B);
  // Two independent fossils (a, b): their difference is the experiment's own scatter.
  printf("A,B,d_fossil,a_fossil,d_fossil2,a_fossil2");for(int m=1;m<=M;m++)printf(",d%d,a%d",m,m);puts("");
  #pragma omp parallel for schedule(dynamic,2) collapse(2)
  for(size_t bi=0;bi<Bs.size();bi++)for(int A=0;A<256;A++){int B=Bs[bi];Rng g(777000+B*256+A);std::string o;char z[200];Ring X(W),X2(W);X.random(g);X.run(A,32);X2.random(g);X2.run(A,32);Obs x=late(X,B,T),x2=late(X2,B,T);
    snprintf(z,200,"%d,%d,%.4f,%.4f,%.4f,%.4f",A,B,x.d,x.a,x2.d,x2.a);o=z;
    for(int m=1;m<=M;m++){vector<u32>cn;X.words(m,cn); // bit k of the word index = cell i+k
      u32 half=1u<<(m-1),ctx=0;{double r=g.uni()*W*64;for(u32 i=0;i<cn.size();i++){r-=cn[i];if(r<0){ctx=i>>1;break;}}} // start from a context that occurs
      Ring Y(W);for(size_t i=0;i<W;i++){u64 q=0;for(int k=0;k<64;k++){double n1=cn[ctx|half],n0=cn[ctx];u32 b=g.uni()*(n0+n1)<n1;q|=(u64)b<<k;ctx=(ctx|b<<(m-1))>>1;}Y.w[i]=q;}
      Obs y=late(Y,B,T);snprintf(z,200,",%.4f,%.4f",y.d,y.a);o+=z;}
    o+="\n";
    #pragma omp critical
    fputs(o.c_str(),stdout);}}
