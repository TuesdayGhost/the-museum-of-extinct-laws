// IDEAL HISTORIAN: the exact Bayesian posterior over all 256 extinct laws given N cells of the present.
// Likelihood = exact probability of the snapshot (weighted ancestor count, transfer matrix). No better
// inference can exist, so any remaining error is a property of the universe, not of the method.
#include "laws.hpp"
static double loglik(const vector<u8>&t,int R2,const vector<u8>&y,vector<double>&a,vector<double>&b){int S=1<<R2;a.assign(S,1.0/S);double L=0;for(u8 o:y){b.assign(S,0);double z=0;for(int s=0;s<S;s++)if(a[s]>0)for(int q=0;q<2;q++){u32 w=s|(q<<R2);if(t[w]==o){b[w>>1]+=a[s]*.5;z+=a[s]*.5;}}if(z<=0)return -INFINITY;L+=log2(z);for(auto&x:b)x/=z;a.swap(b);}return L;}
int main(int c,char**v){int s=atoi(v[1]),t=atoi(v[2]),n=atoi(v[3]);vector<int>Ns={8,16,32,64,128,256,512,1024};
  printf("s,t,B,A,N,correct_class,post_true_class,refuted,classsize\n");
  #pragma omp parallel for schedule(dynamic)
  for(int q=0;q<n;q++){Rng g(5150+q*31+s*7+t);int A=g.below(256),B=g.below(256);vector<vector<u8>>T(256);vector<u64>k(256);for(int r=0;r<256;r++){T[r]=local_table({{r,s},{B,t}});vector<u32>x;block_counts({{r,s},{B,t}},8,x);u64 h=1;for(u32 z:x)h=mix(h,z);k[r]=h;}
    int R=s+t;int W=1024+2*R;vector<u8>x(W);for(auto&e:x)e=g()&1;vector<u8>y(1024);for(int i=0;i<1024;i++){u32 w=0;for(int j=0;j<=2*R;j++)w|=x[i+j]<<j;y[i]=T[A][w];}
    std::map<u64,int>rep;for(int r=0;r<256;r++)rep.insert({k[r],r});std::string o;vector<double>a,b;std::map<u64,int>cs;for(auto e:k)cs[e]++;
    for(int N:Ns){vector<u8>yy(y.begin(),y.begin()+N);std::map<u64,double>L;double mx=-INFINITY;for(auto&e:rep){double l=loglik(T[e.second],2*R,yy,a,b);L[e.first]=l;mx=std::max(mx,l+log2(cs[e.first]));}
      double Z=0;int ref=0;u64 best=0;double bl=-INFINITY;for(auto&e:L){if(std::isinf(e.second)){ref+=cs[e.first];continue;}double w=e.second+log2(cs[e.first]);Z+=exp2(w-mx);if(w>bl){bl=w;best=e.first;}}
      char z[128];snprintf(z,128,"%d,%d,%d,%d,%d,%d,%.6f,%d,%d\n",s,t,B,A,N,best==k[A],exp2(L[k[A]]+log2(cs[k[A]])-mx)/Z,ref,cs[k[A]]);o+=z;}
    #pragma omp critical
    fputs(o.c_str(),stdout);}}
