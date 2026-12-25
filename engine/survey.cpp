// SURVEY: all 88 living-law classes x a fixed random sample of extinct laws (seeded, not hand-picked),
// followed to t=1025. Records TV of 6-cell words vs control (B alone, same age) at a sparse schedule.
#include "laws.hpp"
int main(int c,char**v){int part=atoi(v[1]),parts=atoi(v[2]);bool dense=c>3; // dense mode: every t up to 260, listed living laws
  size_t W=dense?1<<14:1<<15;int m=6,s=2;
  int surj[]={15,30,45,51,60,75,85,86,89,90,101,102,105,106,120,135,149,150,153,154,165,166,169,170,180,195,204,210,225,240};
  auto isS=[&](int r){for(int q:surj)if(q==r)return true;return false;};
  Rng pick(20261225);vector<int>As;while(As.size()<12){int r=pick.below(256);if(!isS(r)&&std::find(As.begin(),As.end(),r)==As.end())As.push_back(r);}
  vector<int>Ts;for(int i=0;i<=17;i++)Ts.push_back(i);for(int k=5;k<=10;k++){Ts.push_back((1<<k)-1);Ts.push_back(1<<k);Ts.push_back((1<<k)+1);Ts.push_back((1<<k)*3/2);}if(dense){Ts.clear();for(int i=0;i<=260;i++)Ts.push_back(i);}std::sort(Ts.begin(),Ts.end());while(Ts.back()>1025)Ts.pop_back();
  vector<int>Bs;for(int B=0;B<256;B++)if(refl(B)>=B&&conj(B)>=B&&conj(refl(B))>=B)Bs.push_back(B);
  if(dense){Bs.clear();for(int i=3;i<c;i++)Bs.push_back(atoi(v[i]));}
  if(part==0)printf("A,B,t,TV,TV0,dens,dens0\n");
  #pragma omp parallel for schedule(dynamic,1)
  for(size_t bi=part;bi<Bs.size();bi+=parts){int B=Bs[bi];Law l(B);vector<Ring>R(14,Ring(W));Rng g(777+B);for(auto&r:R)r.random(g);for(int i=0;i<12;i++)R[i].run(As[i],s);
    vector<vector<u32>>h(14);std::string o;int t=0;for(int T:Ts){for(;t<T;t++)for(auto&r:R)r.step(l);for(int i=0;i<14;i++)R[i].words(m,h[i]);
      auto den=[&](int i){double d=0,n=0;for(u32 k=0;k<h[i].size();k++){n+=h[i][k];d+=(k&1)*(double)h[i][k];}return d/n;};
      double f=tv(h[12],h[13]);for(int i=0;i<12;i++){char b[128];snprintf(b,128,"%d,%d,%d,%.5f,%.5f,%.5f,%.5f\n",As[i],B,t,tv(h[i],h[12]),f,den(i),den(12));o+=b;}}
    #pragma omp critical
    fputs(o.c_str(),stdout);}}
