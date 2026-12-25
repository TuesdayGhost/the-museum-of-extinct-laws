// HORIZON: a restless universe whose law is replaced every step. Law A reigned one step, then d further
// random laws. Knowing EVERYTHING ELSE (all later laws, exact word frequencies up to 8 cells), how many of the
// 256 candidate laws can still be told apart? Exact; the only randomness is which later laws are drawn.
#include "laws.hpp"
int main(int c,char**v){int ens=atoi(v[1]),n=atoi(v[2]);const int m=8,D=5;int surj[]={15,30,45,51,60,75,85,86,89,90,101,102,105,106,120,135,149,150,153,154,165,166,169,170,180,195,204,210,225,240};
  vector<vector<u32>>dA(256);
  #pragma omp parallel for schedule(dynamic)
  for(int A=0;A<256;A++)block_counts({{A,1}},m+2*D,dA[A]);  // each: 2^18 words
  printf("ens,depth,trial,classes,bits,Hmean,cl_1e2,cl_1e3\n");
  #pragma omp parallel for collapse(2) schedule(dynamic)
  for(int d=0;d<=D;d++)for(int q=0;q<n;q++){if(d==0&&q)continue;Rng g(ens*1000003+d*7919+q);vector<int>h;for(int i=0;i<d;i++)h.push_back(ens?surj[g.below(30)]:g.below(256));
    int W=m+2*d;vector<u8>mp(1u<<W);for(u32 x=0;x<(1u<<W);x++){u32 y=x;int w=W;for(int r:h){Law l(r);y=(u32)l((u64)y,(u64)y>>1,(u64)y>>2);w-=2;y&=(1u<<w)-1;}mp[x]=y;}
    std::map<vector<u32>,int>cl;vector<u32>p(1<<W);double H=0;vector<vector<u32>>all;for(int A=0;A<256;A++){vector<u32>z(256,0);u32 M=(1u<<W)-1;auto&a=dA[A];for(u32 x=0;x<a.size();x++)z[mp[x&M]]+=a[x];H+=entropy(z)/256;cl[z]++;}
    double b=8;for(auto&k:cl)b-=k.second/256.0*log2(k.second);
    // finite observers: greedy count of worlds mutually separated by TV > eps
    int cc[2];double eps[2]={1e-2,1e-3};for(int e=0;e<2;e++){vector<const vector<u32>*>R;for(auto&k:cl){bool ok=true;for(auto r:R)if(tv(*r,k.first)<eps[e]){ok=false;break;}if(ok)R.push_back(&k.first);}cc[e]=R.size();}
    #pragma omp critical
    printf("%d,%d,%d,%zu,%.4f,%.4f,%d,%d\n",ens,d,q,cl.size(),b,H,cc[0],cc[1]);}}
