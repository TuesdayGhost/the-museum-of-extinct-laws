// PERSIST: are functional legacies permanent, or only long-lived? Input (stdin): A,B pairs whose legacy survives a 2-cell-matched control.
// For reigns s of the dead law, |density(fossil world) - density(2-cell-matched world)| after 300 and after T steps of B.
#include "laws.hpp"
static double dens(const Ring&X,int B){Law l(B);Ring Y=X;u64 s=0;for(int k=0;k<8;k++){for(u64 w:Y.w)s+=__builtin_popcountll(w);Y.step(l);}return s/(8*64.0*Y.n);}
int main(int c,char**v){int T=atoi(v[1]);size_t W=atoi(v[2]);vector<std::pair<int,int>>P;int a,b;while(scanf("%d,%d",&a,&b)==2)P.push_back({a,b});int S[]={1,2,3,4,6,8,32};
  printf("A,B,s,e300,eT,dT\n");
  #pragma omp parallel for schedule(dynamic,4) collapse(2)
  for(size_t i=0;i<P.size();i++)for(int q=0;q<7;q++){int A=P[i].first,B=P[i].second,s=S[q];Rng g(99000+i*8+q);Ring X(W),M(W);X.random(g);X.run(A,s);vector<u32>c2;X.words(2,c2);double p11=(c2[1]+c2[3])?c2[3]/double(c2[1]+c2[3]):0,p01=(c2[0]+c2[2])?c2[2]/double(c2[0]+c2[2]):1;int st=X.get(0);
    for(size_t k=0;k<W;k++){u64 w=0;for(int j=0;j<64;j++){st=g.uni()<(st?p11:p01);w|=(u64)st<<j;}M.w[k]=w;}
    X.run(B,300);M.run(B,300);double e=fabs(dens(X,B)-dens(M,B));X.run(B,T-300);M.run(B,T-300);double d=dens(X,B),f=fabs(d-dens(M,B));
    #pragma omp critical
    printf("%d,%d,%d,%.4f,%.4f,%.4f\n",A,B,s,e,f,d);}}
