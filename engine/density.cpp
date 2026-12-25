// DENSITY CONTROL: is a fossil under law B more than a memory of how crowded the world was? Same 12 dead laws as SURVEY.
// TV(fossil, coin world) against TV(fossil, world of coins with the fossil's own density), after t steps of B.
#include "laws.hpp"
int main(int c,char**v){size_t W=1<<14;int m=6;int surj[]={15,30,45,51,60,75,85,86,89,90,101,102,105,106,120,135,149,150,153,154,165,166,169,170,180,195,204,210,225,240};
  auto isS=[&](int r){for(int q:surj)if(q==r)return true;return false;};Rng pick(20261225);vector<int>As;while(As.size()<12){int r=pick.below(256);if(!isS(r)&&std::find(As.begin(),As.end(),r)==As.end())As.push_back(r);}
  vector<int>Bs;for(int B=0;B<256;B++)if(refl(B)>=B&&conj(B)>=B&&conj(refl(B))>=B)Bs.push_back(B);printf("A,B,t,p,TV_coin,TV_density,floor\n");
  #pragma omp parallel for schedule(dynamic,1)
  for(size_t bi=0;bi<Bs.size();bi++){int B=Bs[bi];Law l(B);Rng g(31337+B);Ring K(W),K2(W);K.random(g);K2.random(g);vector<Ring>F(12,Ring(W)),D(12,Ring(W));vector<double>p(12);
    for(int i=0;i<12;i++){F[i].random(g);F[i].run(As[i],2);vector<u32>h;F[i].words(1,h);p[i]=h[1]/(64.0*W);for(size_t k=0;k<W;k++){u64 q=0;for(int j=0;j<64;j++)q|=(u64)(g.uni()<p[i])<<j;D[i].w[k]=q;}}
    std::string o;int t=0;for(int T:{0,16,100,1000}){for(;t<T;t++){K.step(l);K2.step(l);for(int i=0;i<12;i++){F[i].step(l);D[i].step(l);}}vector<u32>a,b,x,y;K.words(m,a);K2.words(m,b);double f=tv(a,b);
      for(int i=0;i<12;i++){F[i].words(m,x);D[i].words(m,y);char z[160];snprintf(z,160,"%d,%d,%d,%.4f,%.5f,%.5f,%.5f\n",As[i],B,t,p[i],tv(x,a),tv(x,y),f);o+=z;}}
    #pragma omp critical
    fputs(o.c_str(),stdout);}}
