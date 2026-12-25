// TWINS: for each living law B (one per symmetry class, weighted), partition all 256 candidate extinct
// laws A (each reigning s steps) by EXACT equality of the present-day measure B^t A^s(uniform).
// Screening by m-block hash; every merge is then proved for all word lengths (linear algebra mod 2^61-1),
// or by an explicit input symmetry (reflect/complement creation) of the composite local map.
#include "laws.hpp"
static u64 key(const History&h,int m){vector<u32>x;block_counts(h,m,x);u64 k=1;int R=radius(h);for(u32 c:x)k=mix(k,(u64)c<<(2*(8-R)));return k;}
int main(int c,char**v){int s=atoi(v[1]),t=atoi(v[2]),m=atoi(v[3]);FILE*f=fopen(v[4],"w");fprintf(f,"s,t,B,wB,A,cls,how\n");
  vector<int>Bs,wB;for(int B=0;B<256;B++){int a[3]={refl(B),conj(B),conj(refl(B))};if(a[0]<B||a[1]<B||a[2]<B)continue;int sz=1;for(int i=0;i<3;i++){bool d=a[i]==B;for(int j=0;j<i;j++)d|=a[j]==a[i];sz+=!d;}Bs.push_back(B);wB.push_back(sz);}
  if(t==0){Bs={204};wB={1};}
  long proved=0,refuted=0,bysym=0;vector<std::string>out(Bs.size());
  #pragma omp parallel for schedule(dynamic,1) reduction(+:proved,refuted,bysym)
  for(size_t bi=0;bi<Bs.size();bi++){int B=Bs[bi];std::map<u64,vector<int>>bk;for(int A=0;A<256;A++)bk[key({{A,s},{B,t}},m)].push_back(A);
    std::string o;for(auto&kv:bk){vector<int>rep;for(int A:kv.second){int cls=-1;const char*how="self";
        auto ta=local_table({{A,s},{B,t}});int W=2*(s+t)+1;u32 M=(1u<<W)-1;
        for(int r:rep){auto tr=local_table({{r,s},{B,t}});bool eq=true,co=true;for(u32 x=0;x<=M;x++){eq&=ta[x]==tr[x];co&=ta[x]==tr[~x&M];}
          if(eq){cls=r;how="samemap";bysym++;break;}if(co){cls=r;how="complement";bysym++;break;}
          if(same_measure({{A,s},{B,t}},{{r,s},{B,t}})){cls=r;how="measure";proved++;break;}refuted++;
          #pragma omp critical
          fprintf(stderr,"hairsbreadth s=%d t=%d B=%d laws %d %d agree on all %d-cell words but are different\n",s,t,B,r,A,m);}
        if(cls<0){cls=A;rep.push_back(A);}
        o+=std::to_string(s)+","+std::to_string(t)+","+std::to_string(B)+","+std::to_string(wB[bi])+","+std::to_string(A)+","+std::to_string(cls)+","+how+"\n";}}
    out[bi]=o;}
  for(auto&o:out)fputs(o.c_str(),f);fclose(f);fprintf(stderr,"s=%d t=%d  merges: by symmetry %ld, proved by algebra %ld; hash collisions refuted %ld\n",s,t,bysym,proved,refuted);}
