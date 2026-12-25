#include "laws.hpp"
// Tests the fast engine against a deliberately naive one.
static vector<int> naive(vector<int>x,int rule,int t){int n=x.size();while(t--){vector<int>y(n);for(int i=0;i<n;i++)y[i]=rule>>(4*x[(i+n-1)%n]+2*x[i]+x[(i+1)%n])&1;x=y;}return x;}
int main(){int bad=0;Rng g(7);
  for(int r=0;r<256;r++){Ring R(3);R.random(g);vector<int>x(192);for(int i=0;i<192;i++)x[i]=R.get(i);R.run(r,5);auto y=naive(x,r,5);for(int i=0;i<192;i++)bad+=y[i]!=R.get(i);}
  printf("ring vs naive mismatches: %d\n",bad);
  int bad2=0;for(int k=0;k<200;k++){History h={{(int)g.below(256),(int)g.below(3)},{(int)g.below(256),1+(int)g.below(2)}};int m=1+g.below(4);vector<u32>c;block_counts(h,m,c);int W=m+2*radius(h);vector<u32>d(1<<m,0);
    for(u32 x=0;x<(1u<<W);x++){vector<int>v(W);for(int i=0;i<W;i++)v[i]=x>>i&1;for(auto&e:h)for(int s=0;s<e.steps;s++){vector<int>y(v.size()-2);for(size_t i=0;i<y.size();i++)y[i]=e.rule>>(4*v[i]+2*v[i+1]+v[i+2])&1;v=y;}u32 y=0;for(int i=0;i<m;i++)y|=v[i]<<i;d[y]++;}
    bad2+=c!=d;}
  printf("exact block counts vs naive mismatches: %d\n",bad2);
  // regression: words longer than 16 cells (a packing overflow once corrupted these)
  int bad3=0;for(int m:{17,18,20})for(int r:{110,18,30}){vector<u32>c,d;block_counts({{r,1}},m,c);d.assign(1u<<m,0);Law l(r);for(u64 x=0;x<(1ull<<(m+2));x++)d[l(x,x>>1,x>>2)&((1ull<<m)-1)]++;bad3+=c!=d;}
  printf("long-word mismatches: %d\n",bad3);
  // data-processing: a later law can never increase the number of distinguishable pasts
  int bad4=0;for(int B=0;B<256;B+=5){std::map<vector<u32>,vector<u32>>im;for(int A=0;A<256;A++){vector<u32>a,b;block_counts({{A,1}},10,a);block_counts({{A,1},{B,1}},8,b);auto it=im.find(a);if(it==im.end())im[a]=b;else bad4+=it->second!=b;}}
  printf("data-processing violations: %d\n",bad4);
  // surjective count: exact equality with uniform
  int surj=0;std::string list;for(int r=0;r<256;r++)if(same_measure({{r,1}},{{204,0}})){surj++;list+=std::to_string(r)+" ";}
  printf("laws whose image of uniform is uniform: %d : %s\n",surj,list.c_str());
  return bad||bad2||bad3||bad4||surj!=30;}
