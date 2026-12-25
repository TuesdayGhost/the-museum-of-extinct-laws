// BURIAL: after the extinct law A dies (s steps), follow the living law B for a long time on a very
// large ring and measure how far the present differs from the control world (B alone, same age).
// Statistic: max over words-parities (Walsh coefficients) and total variation of m-blocks,
// compared with the sampling floor from a second independent control.
#include "laws.hpp"
static double tvw(const vector<u32>&a,const vector<u32>&b){return tv(a,b);}
int main(int c,char**v){size_t words=1ull<<atoi(v[1]);int s=atoi(v[2]);int m=atoi(v[3]);int T=atoi(v[4]);FILE*f=fopen(v[5],"w");
  vector<int>Bs;std::string bl=v[6];for(size_t p=0;p<bl.size();){size_t q=bl.find(',',p);if(q==std::string::npos)q=bl.size();Bs.push_back(atoi(bl.substr(p,q-p).c_str()));p=q+1;}
  vector<int>As;std::string al=v[7];for(size_t p=0;p<al.size();){size_t q=al.find(',',p);if(q==std::string::npos)q=al.size();As.push_back(atoi(al.substr(p,q-p).c_str()));p=q+1;}
  fprintf(f,"s,A,B,t,TV,TV0,maxw,argS\n");
  vector<std::pair<int,int>>P;for(int B:Bs)for(int A:As)P.push_back({A,B});
  #pragma omp parallel for schedule(dynamic,1)
  for(size_t i=0;i<P.size();i++){int A=P[i].first,B=P[i].second;Rng g(1000003ull*A+B+17),g2(99991ull*B+5),g3(77773ull*B+9);
    Ring X(words),Y(words),Z(words);X.random(g);Y.random(g2);Z.random(g3);X.run(A,s);std::string o;vector<u32>x,y,z;
    for(int t=0;t<=T;t++){ bool rec=t<=70||(t&(t-1))==0||((t+1)&t)==0||t%50==0;
      if(rec){X.words(m,x);Y.words(m,y);Z.words(m,z);
        vector<double>w(1<<m);double N=words*64.0;for(int k=0;k<1<<m;k++)w[k]=((double)x[k]-y[k])/N;
        for(int b=0;b<m;b++)for(int k=0;k<1<<m;k++)if(!(k>>b&1)){double p=w[k],q=w[k|1<<b];w[k]=p+q;w[k|1<<b]=p-q;}
        double mx=0;int ar=0;for(int k=1;k<1<<m;k++)if(fabs(w[k])>mx){mx=fabs(w[k]);ar=k;}
        char b[160];snprintf(b,160,"%d,%d,%d,%d,%.6g,%.6g,%.6g,%d\n",s,A,B,t,tvw(x,y),tvw(z,y),mx,ar);o+=b;}
      Law l(B);X.step(l);Y.step(l);Z.step(l);}
    #pragma omp critical
    {fputs(o.c_str(),f);fflush(f);}}
  fclose(f);}
