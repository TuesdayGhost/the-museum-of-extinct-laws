// The Museum of Extinct Laws -- simulation engine core.
// Laws are the 256 elementary cellular automata (Wolfram numbering):
//   new(i) = bit (4*x[i-1] + 2*x[i] + x[i+1]) of the rule number.
// Everything is bit-sliced. No randomness enters except the creation state.
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <string>
#include <array>
#include <map>
#include <unordered_map>
#include <algorithm>
#include <cmath>
#include <functional>
#include <omp.h>
using u8=uint8_t; using u16=uint16_t; using u32=uint32_t; using u64=uint64_t; using u128=unsigned __int128;
using std::vector;

struct Law { // algebraic normal form over GF(2): xor of monomials in L,C,R
  int n; u64 a[8];
  Law(int rule=204):n(rule){ int f[8]; for(int i=0;i<8;i++) f[i]=(rule>>i)&1;
    for(int b=0;b<3;b++) for(int i=0;i<8;i++) if(i>>b&1) f[i]^=f[i^(1<<b)];
    for(int i=0;i<8;i++) a[i]=f[i]?~0ull:0ull; }
  template<class V> inline V operator()(V L,V C,V R) const {
    V cr=C&R;
    return (a[0]) ^ (a[1]&R) ^ (a[2]&C) ^ (a[3]&cr) ^ (L&((a[4]) ^ (a[5]&R) ^ (a[6]&C) ^ (a[7]&cr))); }
};
typedef u64 v8 __attribute__((vector_size(64)));

struct Epoch{int rule; int steps;};
using History=vector<Epoch>;
inline int radius(const History&h){int r=0;for(auto&e:h)r+=e.steps;return r;}

// ---- 64-bit mixing / rng (xoshiro256**) ----
struct Rng{u64 s[4]; static u64 rotl(u64 x,int k){return x<<k|x>>(64-k);}
  explicit Rng(u64 seed){for(int i=0;i<4;i++){seed+=0x9e3779b97f4a7c15ull;u64 z=seed;z=(z^z>>30)*0xbf58476d1ce4e5b9ull;z=(z^z>>27)*0x94d049bb133111ebull;s[i]=z^z>>31;}}
  u64 operator()(){u64 r=rotl(s[1]*5,7)*9,t=s[1]<<17;s[2]^=s[0];s[3]^=s[1];s[1]^=s[2];s[0]^=s[3];s[2]^=t;s[3]=rotl(s[3],45);return r;}
  u32 below(u32 n){return (u32)(((*this)()>>32)*(u64)n>>32);} double uni(){return ((*this)()>>11)*0x1p-53;}
};
inline u64 mix(u64 h,u64 x){h^=x+0x9e3779b97f4a7c15ull+(h<<6)+(h>>2);h=(h^h>>30)*0xbf58476d1ce4e5b9ull;h=(h^h>>27)*0x94d049bb133111ebull;return h^h>>31;}

// ---- exact m-block distribution of F_H(uniform): integer counts, sum = 2^(m+2R) ----
inline void block_counts(const History&h,int m,vector<u32>&cnt){
  int R=radius(h),W=m+2*R; if(m>24||W>40){fprintf(stderr,"block_counts: m<=24 and m+2R<=40 required\n");abort();} cnt.assign(1u<<m,0);
  static const u64 P[6]={0xAAAAAAAAAAAAAAAAull,0xCCCCCCCCCCCCCCCCull,0xF0F0F0F0F0F0F0F0ull,0xFF00FF00FF00FF00ull,0xFFFF0000FFFF0000ull,0xFFFFFFFF00000000ull};
  vector<Law> L; for(auto&e:h) for(int i=0;i<e.steps;i++) L.push_back(Law(e.rule));
  if(W<9){ // scalar path for tiny windows
    for(u32 x=0;x<(1u<<W);x++){u64 b[32];for(int i=0;i<W;i++)b[i]=(x>>i&1)?~0ull:0;int w=W;for(auto&l:L){for(int i=0;i+2<w;i++)b[i]=l(b[i],b[i+1],b[i+2]);w-=2;}u32 y=0;for(int i=0;i<m;i++)y|=(u32)(b[i]&1)<<i;cnt[y]++;}
    return; }
  u64 blocks=1ull<<(W-9);
  for(u64 q=0;q<blocks;q++){
    v8 b[40];
    for(int i=0;i<W;i++){ if(i<6){for(int k=0;k<8;k++)b[i][k]=P[i];}
      else if(i<9){for(int k=0;k<8;k++)b[i][k]=(k>>(i-6)&1)?~0ull:0;}
      else {u64 v=(q>>(i-9)&1)?~0ull:0;for(int k=0;k<8;k++)b[i][k]=v;} }
    int w=W; for(auto&l:L){for(int i=0;i+2<w;i++)b[i]=l(b[i],b[i+1],b[i+2]);w-=2;}
    for(int k=0;k<8;k++){ // transpose m planes x 64 -> words, by bytes
      static bool init=false; static u64 sp[256]; if(!init){for(int v=0;v<256;v++){u64 s=0;for(int j=0;j<8;j++)if(v>>j&1)s|=1ull<<(8*j);sp[v]=s;}init=true;}
      for(int by=0;by<8;by++){u64 lo=0,hi=0,top=0;for(int i=0;i<m&&i<8;i++)lo|=sp[(b[i][k]>>(8*by))&255]<<i;for(int i=16;i<m;i++)top|=sp[(b[i][k]>>(8*by))&255]<<(i-16);for(int i=8;i<m&&i<16;i++)hi|=sp[(b[i][k]>>(8*by))&255]<<(i-8);
        for(int j=0;j<8;j++)cnt[(lo>>(8*j)&255)|((hi>>(8*j)&255)<<8)|((top>>(8*j)&255)<<16)]++;}
    } }
}
// window convention: bit i of a word = cell i (left to right), L = lower index.

inline double entropy(const vector<u32>&c){double S=0,T=0;for(u32 x:c)T+=x;for(u32 x:c)if(x){double p=x/T;S-=p*std::log2(p);}return S;}
inline double tv(const vector<u32>&a,const vector<u32>&b){double A=0,B=0,s=0;for(u32 x:a)A+=x;for(u32 x:b)B+=x;for(size_t i=0;i<a.size();i++)s+=std::fabs(a[i]/A-b[i]/B);return s/2;}

// ---- exact equality of the two infinite-volume measures (all word lengths) ----
// The measure is a hidden Markov process on de Bruijn states of 2R cells; equality is
// Schuetzenberger equivalence of weighted automata, decided by linear algebra mod p.
constexpr u64 MP=(1ull<<61)-1;
inline u64 mulm(u64 a,u64 b){u128 t=(u128)a*b;u64 r=(u64)(t&MP)+(u64)(t>>61);return r>=MP?r-MP:r;}
inline u64 addm(u64 a,u64 b){u64 r=a+b;return r>=MP?r-MP:r;} inline u64 subm(u64 a,u64 b){return a>=b?a-b:a+MP-b;}
inline u64 powm(u64 a,u64 e){u64 r=1;while(e){if(e&1)r=mulm(r,a);a=mulm(a,a);e>>=1;}return r;}
inline vector<u8> local_table(const History&h){ // output bit for each (2R+1)-window
  int W=2*radius(h)+1; vector<Law>L;for(auto&e:h)for(int i=0;i<e.steps;i++)L.push_back(Law(e.rule));
  vector<u8>t(1u<<W);for(u32 x=0;x<(1u<<W);x++){u64 b[32];for(int i=0;i<W;i++)b[i]=(x>>i&1)?~0ull:0;int w=W;for(auto&l:L){for(int i=0;i+2<w;i++)b[i]=l(b[i],b[i+1],b[i+2]);w-=2;}t[x]=b[0]&1;}return t;}
struct Hmm{int S;vector<u8>t;int R2;Hmm(const History&h):t(local_table(h)){R2=2*radius(h);S=1<<R2;}
  void step(const u64*v,int sym,u64*o,u64 half)const{for(int i=0;i<S;i++)o[i]=0;for(int s=0;s<S;s++)if(v[s])for(int b=0;b<2;b++){u32 w=s|(b<<R2);if(t[w]==sym){int n=w>>1;o[n]=addm(o[n],v[s]);}}for(int i=0;i<S;i++)o[i]=mulm(o[i],half);}};
inline bool same_measure(const History&a,const History&b,int*rank=nullptr){
  Hmm A(a),B(b);int n=A.S+B.S;u64 half=powm(2,MP-2);
  vector<vector<u64>>basis;vector<int>piv;vector<vector<u64>>q;
  vector<u64>v(n);u64 ia=powm(half,A.R2),ib=powm(half,B.R2);for(int i=0;i<A.S;i++)v[i]=ia;for(int i=0;i<B.S;i++)v[A.S+i]=subm(0,ib);
  q.push_back(v);size_t qi=0;
  while(qi<q.size()){vector<u64>x=q[qi++];
    u64 s=0;for(u64 e:x)s=addm(s,e);if(s){if(rank)*rank=basis.size();return false;}
    vector<u64>r=x;for(size_t k=0;k<basis.size();k++){u64 c=r[piv[k]];if(c)for(int i=0;i<n;i++)if(basis[k][i])r[i]=subm(r[i],mulm(c,basis[k][i]));}
    int p=-1;for(int i=0;i<n;i++)if(r[i]){p=i;break;}if(p<0)continue;
    u64 inv=powm(r[p],MP-2);for(int i=0;i<n;i++)r[i]=mulm(r[i],inv);
    basis.push_back(r);piv.push_back(p);
    for(int sym=0;sym<2;sym++){vector<u64>o(n);A.step(r.data(),sym,o.data(),half);B.step(r.data()+A.S,sym,o.data()+A.S,half);q.push_back(o);}
  }
  if(rank)*rank=basis.size();return true;}

// ---- ring simulation (N multiple of 64), cell i = bit i%64 of word i/64 ----
struct Ring{vector<u64>w,t;size_t n;Ring(size_t words):w(words),t(words),n(words){}
  void random(Rng&g){for(auto&x:w)x=g();}
  void step(const Law&l){size_t n=this->n;
    auto f=[&](size_t i,size_t p,size_t q){u64 c=w[i];t[i]=l(c<<1|w[p]>>63,c,c>>1|w[q]<<63);};
    f(0,n-1,n>1?1:0);for(size_t i=1;i+1<n;i++)f(i,i-1,i+1);if(n>1)f(n-1,n-2,0);w.swap(t);}
  void run(int rule,int steps){Law l(rule);for(int i=0;i<steps;i++)step(l);}
  int get(size_t i)const{return w[i>>6]>>(i&63)&1;}
  void words(int m,vector<u32>&c)const{c.assign(1u<<m,0);u64 mask=(1ull<<m)-1;for(size_t i=0;i<n;i++){u64 a=w[i],b=w[i+1<n?i+1:0];c[a&mask]++;for(int k=1;k<64;k++)c[((a>>k)|(b<<(64-k)))&mask]++;}}
};
inline std::string hs(const History&h){std::string s;for(auto&e:h)s+=(s.empty()?"":">")+std::to_string(e.rule)+"^"+std::to_string(e.steps);return s;}
inline int refl(int r){int o=0;for(int i=0;i<8;i++)if(r>>i&1)o|=1<<((i&1)<<2|(i&2)|(i>>2));return o;}
inline int conj(int r){int o=0;for(int i=0;i<8;i++)if(!(r>>(7-i)&1))o|=1<<i;return o;}
