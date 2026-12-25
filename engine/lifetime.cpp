// LIFETIME: how long does a dead law's influence last, as a function of how long it reigned?
// (78^s then 40): law 40 is kept alive by the dead law 78. Record when the density of ones falls to half its value at extinction.
// All six laws that protect law 40 are measured (58, 78, 79, 92, 93, 114).
// (178^s then 126): law 126 is poisoned by the dead law 178. Record the lowest density and when it climbs back to 0.25.
#include "laws.hpp"
static double dens(const Ring&X){u64 s=0;for(u64 w:X.w)s+=__builtin_popcountll(w);return s/(64.0*X.n);}
int main(int c,char**v){size_t W=atoi(v[1]);int seeds=atoi(v[2]);struct J{int A,B,s,q;};vector<J>J_;for(int q=0;q<seeds;q++){for(int s=1;s<=12;s++)J_.push_back({78,40,s,q});for(int A:{58,79,92,93,114})for(int s=1;s<=10;s++)J_.push_back({A,40,s,q});for(int A:{58,114})for(int s:{15,20,30,40,50,60})J_.push_back({A,40,s,q});for(int s=1;s<=6;s++)J_.push_back({178,126,s,q});}
  std::sort(J_.begin(),J_.end(),[](const J&a,const J&b){return a.s*(a.B==126?2:1)>b.s*(b.B==126?2:1);});
  printf("A,B,s,seed,defect,t_event,d0,dmin\n");
  #pragma omp parallel for schedule(dynamic,1)
  for(size_t j=0;j<J_.size();j++){auto [A,B,s,q]=J_[j];Rng g(5150+1000*q+10*s+(B==126));Ring X(W);X.random(g);X.run(A,s);int m=B==40?2:3;vector<u32>cn;X.words(m,cn);double def=cn[0]/(64.0*W),d0=dens(X),mn=d0;long t=0,ev=-1;Law l(B);long cap=200000;
    for(;t<cap;){long k=std::max(1L,t/50);for(long i=0;i<k;i++)X.step(l);t+=k;double d=dens(X);if(B==126)mn=std::min(mn,d);else mn=d;
      if(B==40&&d<d0/2){ev=t;break;}if(B==126&&t>8&&mn<.2&&d>.25){ev=t;break;}if(B==126&&t>=400&&mn>=.2){ev=0;break;}}
    #pragma omp critical
    printf("%d,%d,%d,%d,%.3g,%ld,%.4f,%.4f\n",A,B,s,q,def,ev,d0,mn);}}
