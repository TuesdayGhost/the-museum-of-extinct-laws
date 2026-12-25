// Independent replication: exact machinery. A present produced by a block map F of width w from fair coins
// Fingerprints of maps of different width are normalised, so they can be compared directly (tested in c3check.cpp).
// is a hidden Markov process with 2^(w-1) states. fingerprint() evaluates
//   sum_{words u of length L} count(u) * prod_j y[j][u_j]   mod 2^61-1, y random.
// By Schwartz-Zippel two fingerprints agree iff (w.h.p.) ALL words of length L (hence <=L) have equal probability.
// Two HMMs of dims d1,d2 that agree on words up to length d1+d2-1 agree on all words; so L=2^w is a full proof length.
#pragma once
#include <bits/stdc++.h>
using namespace std; typedef uint64_t u64; typedef unsigned __int128 u128; typedef vector<uint8_t> Map;
const u64 P=(1ULL<<61)-1;
inline u64 red(u128 z){z=(z&P)+(z>>61);u64 r=(u64)(z&P)+(u64)(z>>61);return r>=P?r-P:r;} // two folds: one fold overflows silently (a bug I hit)
inline u64 mul(u64 a,u64 b){return red((u128)a*b);}
static u64 Y[20000][2];
inline void initY(u64 seed){mt19937_64 g(seed);for(auto&y:Y){y[0]=g()%P;y[1]=g()%P;}}
inline int lg(size_t n){int k=0;while((1u<<k)<n)k++;return k;}
inline Map elem(int n){Map f(8);for(int i=0;i<8;i++)f[i]=(n>>i)&1;return f;}
inline Map compose(const Map&F,int n){int w=lg(F.size());size_t m=F.size()-1;Map G(F.size()*4);
 for(size_t u=0;u<G.size();u++)G[u]=(n>>(4*F[u>>2]+2*F[(u>>1)&m]+F[u&m]))&1;return G;}
inline u64 fingerprint(const Map&F,int L,int w0=0){ // normalised by 2^(w+L) via inverse powers
 int w=lg(F.size());size_t S=F.size()/2;vector<u64>v(S,1),z(S);
 for(int j=0;j<L;j++){for(size_t t=0;t<S;t++){ // predecessors of t: (t>>1), (t>>1)|S/2
   size_t a=t>>1,b=a|(S/2);u64 fa=Y[j][F[(a<<1)|(t&1)]],fb=Y[j][F[(b<<1)|(t&1)]];
   z[t]=red((u128)v[a]*fa+(u128)v[b]*fb);} v.swap(z);}
 u64 s=0;for(u64 x:v)s=(s+x)%P;
 // normalise: divide by 2^(w-1): multiply by 2^(61-(w-1))
 return mul(s,1ULL<<(61-(w-1)));}
// essential-window canonical form (mod shift); flip = also mod complementing the input coins
inline string canon0(Map f){while(f.size()>1){size_t h=f.size()/2;bool l=true,r=true;
  for(size_t i=0;i<h&&l;i++)l=f[i]==f[i+h]; if(l){f.resize(h);continue;}
  for(size_t i=0;i<h&&r;i++)r=f[2*i]==f[2*i+1]; if(r){Map g(h);for(size_t i=0;i<h;i++)g[i]=f[2*i];f=g;continue;} break;}
 return string(f.begin(),f.end());}
inline string canon(const Map&f){string a=canon0(f),b(a.rbegin(),a.rend());return min(a,b);}
