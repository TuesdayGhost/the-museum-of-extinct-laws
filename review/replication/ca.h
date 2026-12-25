// bit-parallel ring simulator (64 cells/word); cell i = bit i%64 of word i/64; left neighbour = lower index
#pragma once
#include <bits/stdc++.h>
using namespace std; typedef uint64_t u64; typedef vector<u64> Row;
struct Rng{u64 s;Rng(u64 x):s(0){mt19937_64 m(x);s=m();} /* first version used s=x*golden: consecutive seeds were the same stream shifted by one word */ u64 operator()(){u64 z=(s+=0x9E3779B97F4A7C15ULL);z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL;z=(z^(z>>27))*0x94D049BB133111EBULL;return z^(z>>31);}double u(){return ((*this)()>>11)*0x1p-53;}};
inline Row coins(size_t W,Rng&g){Row r(W);for(auto&x:r)x=g();return r;}
inline void step(Row&x,Row&y,int n){size_t W=x.size();u64 M[8];for(int k=0;k<8;k++)M[k]=(n>>k&1)?~0ULL:0;
 for(size_t i=0;i<W;i++){u64 c=x[i],l=(c<<1)|(x[i?i-1:W-1]>>63),r=(c>>1)|(x[i+1<W?i+1:0]<<63);
  u64 a=(~c&((~r&M[0])|(r&M[1])))|(c&((~r&M[2])|(r&M[3]))),b=(~c&((~r&M[4])|(r&M[5])))|(c&((~r&M[6])|(r&M[7])));y[i]=(~l&a)|(l&b);}
 x.swap(y);}
inline double dens(const Row&x){u64 s=0;for(u64 v:x)s+=__builtin_popcountll(v);return s/(64.*x.size());}
inline void words(const Row&x,int m,vector<double>&c,double w=1){size_t W=x.size();u64 M=(1u<<m)-1;for(size_t i=0;i<W;i++){unsigned __int128 v=((unsigned __int128)x[i+1<W?i+1:0]<<64)|x[i];for(int j=0;j<64;j++)c[(u64)(v>>j)&M]+=w;}}
inline double tv(const vector<double>&a,const vector<double>&b){double A=0,B=0,s=0;for(double x:a)A+=x;for(double x:b)B+=x;for(size_t i=0;i<a.size();i++)s+=fabs(a[i]/A-b[i]/B);return s/2;}
