// PHANTOMS: true past = two extinct laws A1 then A2 (one step each), then living law B (one step, known).
// Is there a simpler past - ONE extinct law C reigning 1 or 2 steps - whose present is exactly identical?
// If every such C is neither A1 nor A2, Occam's razor names a law that never existed.
// Second version. The first proved only one candidate per match and trusted an 11-cell hash for merging intermediate
// worlds; the independent replication found 568 phantoms more. Here EVERY relation used is decided by same_measure.
// Also asks whether the simpler history is the SAME FUNCTION of the first moment (up to shift and to swapping the
// two faces of the creation coin), i.e. another name for the same thing, or a coincidence of statistics only.
#include "laws.hpp"
typedef std::pair<int,int> CS;
static std::string canon0(std::string f){while(f.size()>1){size_t h=f.size()/2;bool l=f.compare(0,h,f,h,h)==0,r=true;if(l){f.resize(h);continue;}
  for(size_t i=0;i<h&&r;i++)r=f[2*i]==f[2*i+1];if(!r)break;std::string g(h,'0');for(size_t i=0;i<h;i++)g[i]=f[2*i];f=g;}return f;}
static std::string canon(const History&h){int s=0;for(auto&e:h)s+=e.steps;int w=2*s+1;std::string f(1u<<w,'0');
  for(u32 x=0;x<(1u<<w);x++){u32 y=x;int n=w;for(auto&e:h)for(int k=0;k<e.steps;k++){u32 z=0;for(int i=0;i+2<n;i++)z=z<<1|(e.rule>>(y>>(n-3-i)&7)&1);y=z;n-=2;}f[x]='0'+(y&1);}
  std::string a=canon0(f),b=canon0(std::string(f.rbegin(),f.rend()));return std::min(a,b);}
int main(int c,char**v){int m=9;FILE*f=fopen(v[1],"w");
  auto key=[&](const History&h){vector<u32>x;block_counts(h,m,x);int R=radius(h);u64 k=1;for(u32 q:x)k=mix(k,(u64)q<<(2*(4-R)));return k;};
  long N=0,mim=0,ph=0,tl=0,sur=0,degenerate=0,nonmim=0,ver=0,bad=0,T[2][2]={{0,0},{0,0}};
  struct Ex{int A1,A2,B,C,s;double H;int fn;};vector<Ex>ex;
  vector<int>Bs,wB;for(int B=0;B<256;B++){int a[3]={refl(B),conj(B),conj(refl(B))};if(a[0]<B||a[1]<B||a[2]<B)continue;int sz=1;for(int i=0;i<3;i++){bool d=a[i]==B;for(int j=0;j<i;j++)d|=a[j]==a[i];sz+=!d;}Bs.push_back(B);wB.push_back(sz);}
  // Step 1: intermediate worlds A2 A1, merged only when proved identical at all lengths.
  vector<u64>pk(65536);vector<vector<u32>>dist(65536);
  #pragma omp parallel for schedule(dynamic,64)
  for(int k=0;k<65536;k++){vector<u32>x;block_counts({{k>>8,1},{k&255,1}},m+2,x);u64 h=1;for(u32 q:x)h=mix(h,q);pk[k]=h;dist[k]=x;}
  auto two=[](int k){return History{{k>>8,1},{k&255,1}};};
  std::unordered_map<u64,vector<int>>groups;for(int k=0;k<65536;k++)groups[pk[k]].push_back(k);vector<vector<int>>raw,gr;for(auto&g:groups)raw.push_back(g.second);long split=0;
  #pragma omp parallel for schedule(dynamic,8) reduction(+:split)
  for(size_t i=0;i<raw.size();i++){vector<vector<int>>cl;for(int k:raw[i]){bool ok=false;for(auto&q:cl)if(same_measure(two(q[0]),two(k))){q.push_back(k);ok=true;break;}if(!ok)cl.push_back({k});}split+=cl.size()-1;
    #pragma omp critical
    for(auto&q:cl)gr.push_back(q);}
  printf("intermediate worlds: %zu exact (an 11-cell comparison would have merged %ld of them wrongly)\n",gr.size(),split);
  std::unordered_map<u64,vector<CS>>cw;for(int s=1;s<=2;s++)for(int C=0;C<256;C++){vector<u32>x;block_counts({{C,s}},m+2,x);u64 h=1;for(u32 q:x)h=mix(h,(u64)q<<(2*(2-s)));cw[h].push_back({C,s});}
  // Step 2: push each distinct intermediate world through every living law B.
  #pragma omp parallel for schedule(dynamic,1) reduction(+:N,mim,ph,tl,sur,degenerate,nonmim,ver,bad,T[:2][:2])
  for(size_t bi=0;bi<Bs.size();bi++){int B=Bs[bi],w=wB[bi];vector<u16>map(1<<(m+2));for(u32 x=0;x<map.size();x++){u32 y=0;for(int i=0;i<m;i++)y|=(u32)(B>>(4*(x>>i&1)+2*(x>>(i+1)&1)+(x>>(i+2)&1))&1)<<i;map[x]=y;}
    std::unordered_map<u64,vector<vector<CS>>>one;for(int s=1;s<=2;s++)for(int C=0;C<256;C++){auto&l=one[key({{C,s},{B,1}})];bool ok=false;for(auto&q:l)if(same_measure({{q[0].first,q[0].second},{B,1}},{{C,s},{B,1}})){q.push_back({C,s});ok=true;break;}if(!ok)l.push_back({{C,s}});}
    std::map<CS,std::string>cf;for(int s=1;s<=2;s++)for(int C=0;C<256;C++)cf[{C,s}]=canon({{C,s},{B,1}});
    u64 none=key({{B,1}}),uni=key({{204,0}});Rng g(B+1);vector<Ex>le;vector<u32>x;
    for(auto&grp:gr){x.assign(1<<m,0);auto&d=dist[grp[0]];for(u32 i=0;i<d.size();i++)x[map[i]]+=d[i];u64 k=1;for(u32 q:x)k=mix(k,(u64)q<<2);
      long n=(long)w*grp.size();N+=n;int g0=grp[0];History h0=two(g0);h0.push_back({B,1});
      if(k==none&&same_measure(h0,{{B,1}})){tl+=n;if(k==uni)sur+=n;continue;}
      auto it=one.find(k);const vector<CS>*cl=nullptr;if(it!=one.end())for(auto&q:it->second){ver++;if(same_measure(h0,{{q[0].first,q[0].second},{B,1}})){cl=&q;break;}bad++;}
      if(!cl){nonmim+=n;continue;}mim+=n;double H=entropy(x);if(H<1e-9){degenerate+=n;continue;}
      bool before=false;auto ci=cw.find(pk[g0]);if(ci!=cw.end())for(auto&p:ci->second)if(same_measure(two(g0),{{p.first,p.second}})){before=true;break;}
      for(int kk:grp){int A1=kk>>8,A2=kk&255;bool has=false;for(auto&p:*cl)has|=p.first==A1||p.first==A2;if(has)continue;
        ph+=w;std::string me=canon({{A1,1},{A2,1},{B,1}});CS p=(*cl)[0];bool fn=false;for(auto&q:*cl)if(cf[q]==me){fn=true;p=q;break;}T[before][fn]+=w;if(g.uni()<0.002)le.push_back({A1,A2,B,p.first,p.second,H,fn});}
    }
    #pragma omp critical
    for(auto&e:le)ex.push_back(e);}
  printf("pasts %ld\n traceless (same as no extinct law) %ld (of which uniform %ld)\n exactly mimicked by ONE law %ld (degenerate constant worlds %ld)\n   ... none of whose mimics ever existed (PHANTOM) %ld\n no single-law mimic %ld\n mimicry relations proved at all lengths: %ld (refuted and removed: %ld)\n phantom already complete when A2 died: %ld ; created only by the living law B: %ld\n",N,tl,sur,mim,degenerate,ph,nonmim,ver-bad,bad,T[1][0]+T[1][1],T[0][0]+T[0][1]);
  printf(" phantom is the same function under another name: %ld (before B %ld, by B %ld)\n phantom is a coincidence of statistics only: %ld (before B %ld, by B %ld)\n",T[0][1]+T[1][1],T[1][1],T[0][1],T[0][0]+T[1][0],T[1][0],T[0][0]);
  fprintf(f,"A1,A2,B,C,s,H9,samefn\n");for(auto&e:ex)fprintf(f,"%d,%d,%d,%d,%d,%.6f,%d\n",e.A1,e.A2,e.B,e.C,e.s,e.H,e.fn);}
