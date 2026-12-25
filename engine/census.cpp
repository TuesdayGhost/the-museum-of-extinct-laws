// EXACT CENSUS. For every extinct law A (s steps from maximum-entropy creation) followed by every
// present law B (t steps), compute the exact m-block law of the present. No sampling anywhere.
// Output rows: s t A B  probhash supphash  H_m H_{m-1}  KL(bits, m-block vs control B^t) TV nforbidden nforbidden_not_in_control
#include "laws.hpp"
// Only one representative per orbit of (A,B) under mirror image and photographic negative is
// enumerated (creation is invariant under both); 'orb' is the orbit size, so weighted sums
// recover all 65536 pairs.
static int orbit(int A,int B,bool&rep){int a[4]={A,refl(A),conj(A),conj(refl(A))},b[4]={B,refl(B),conj(B),conj(refl(B))};int me=A*256+B,sz=0;rep=true;
  for(int i=0;i<4;i++){int k=a[i]*256+b[i];if(k<me)rep=false;bool dup=false;for(int j=0;j<i;j++)dup|=a[j]*256+b[j]==k;sz+=!dup;}return sz;}
int main(int c,char**v){int Rmax=atoi(v[1]);int m=atoi(v[2]);FILE*f=fopen(v[3],"w");
  fprintf(f,"s,t,A,B,orb,ph,sh,Hm,Hm1,KL,TV,nforb,newforb\n");
  for(int R=0;R<=Rmax;R++)for(int s=0;s<=R;s++){int t=R-s; int nA=s?256:1,nB=t?256:1;
    vector<vector<u32>>ctrl(256);
    #pragma omp parallel for schedule(dynamic)
    for(int B=0;B<nB;B++)block_counts({{B,t}},m,ctrl[B]);
    vector<std::string>out(nA*nB);
    #pragma omp parallel for schedule(dynamic,16)
    for(int k=0;k<nA*nB;k++){int A=s?k/nB:204,B=t?k%nB:204;bool rep;int orb=orbit(A,B,rep);if(!rep)continue;vector<u32>x;block_counts({{A,s},{B,t}},m,x);auto&y=ctrl[t?B:0];
      u64 ph=1,sh=1;double X=std::ldexp(1.0,m+2*R),Y=std::ldexp(1.0,m+2*t),KL=0,TV=0;int nf=0,nw=0;
      for(u32 i=0;i<x.size();i++){ph=mix(ph,(u64)x[i]<<(2*(8-R)));sh=mix(sh,x[i]>0);double p=x[i]/X,q=y[i]/Y;TV+=fabs(p-q);if(p>0)KL+=q>0?p*log2(p/q):INFINITY;nf+=!x[i];nw+=!x[i]&&y[i];}
      vector<u32>x1(x.size()/2);for(u32 i=0;i<x.size();i++)x1[i&(x1.size()-1)]+=x[i];
      char b[300];snprintf(b,300,"%d,%d,%d,%d,%d,%016lx,%016lx,%.9f,%.9f,%.6g,%.6g,%d,%d\n",s,t,A,B,orb,ph,sh,entropy(x),entropy(x1),KL,TV/2,nf,nw);out[k]=b;}
    for(auto&o:out)fputs(o.c_str(),f);fprintf(stderr,"R=%d s=%d t=%d\n",R,s,t);}
  fclose(f);}
