// LEGACY: can a dead law decide which PHASE its successor lives in? For every living-law class B and every extinct
// law A (32 steps), compare late density/activity of B after A with B after (i) coin-flip creation of the SAME density and
// (ii) a Markov creation with the SAME 2-cell statistics. What survives (ii) is due to A's structure, not its averages.
#include "laws.hpp"
struct Obs{double d,a;};
static Obs late(Ring&X,int B,int T){Law l(B);for(int i=0;i<T;i++)X.step(l);double d=0,a=0;for(int k=0;k<16;k++){auto w=X.w;X.step(l);for(size_t i=0;i<X.n;i++){d+=__builtin_popcountll(X.w[i]);a+=__builtin_popcountll(X.w[i]^w[i]);}}double N=X.n*64.0*16;return{d/N,a/N};}
int main(int c,char**v){int T=atoi(v[1]);size_t W=512;vector<int>Bs;for(int B=0;B<256;B++)if(refl(B)>=B&&conj(B)>=B&&conj(refl(B))>=B)Bs.push_back(B);
  printf("A,B,dA,aA,dR,aR,dBern,aBern,dMark,aMark\n");
  #pragma omp parallel for schedule(dynamic,1)
  for(size_t bi=0;bi<Bs.size();bi++){int B=Bs[bi];std::string o;Rng g(4242+B);Ring Z(W);Z.random(g);Obs r=late(Z,B,T);
    for(int A=0;A<256;A++){Ring X(W);X.random(g);X.run(A,32);vector<u32>c2;X.words(2,c2);double N=W*64.0;double p1=(c2[1]+c2[3])/N;double p11=(c2[1]+c2[3])?c2[3]/double(c2[1]+c2[3]):0,p01=(c2[0]+c2[2])?c2[2]/double(c2[0]+c2[2]):1;
      Ring Y(W),M(W);int st=g.uni()<p1;for(size_t i=0;i<W;i++){u64 a=0,b=0;for(int k=0;k<64;k++){a|=(u64)(g.uni()<p1)<<k;st=g.uni()<(st?p11:p01);b|=(u64)st<<k;}Y.w[i]=a;M.w[i]=b;}
      Obs x=late(X,B,T),y=late(Y,B,T),m=late(M,B,T);char z[200];snprintf(z,200,"%d,%d,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f\n",A,B,x.d,x.a,r.d,r.a,y.d,y.a,m.d,m.a);o+=z;}
    #pragma omp critical
    fputs(o.c_str(),stdout);}}
