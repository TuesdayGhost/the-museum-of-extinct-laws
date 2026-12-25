// exact P(open snapshot | law^k then 184^t) through the Lax-Hopf (sliding-minimum) form of rule 184
#include <bits/stdc++.h>
using namespace std;typedef vector<int> V;
struct Sol{int m,t;V M,U;
 Sol(const string&s,int t):m(s.size()),t(t){M.assign(m+1,0);for(int i=0;i<m;i++)M[i+1]=M[i]+(s[i]=='1'?-1:1);
  U.assign(m+2*t+1,-1e9);for(int u=-t;u<=m+t;u++)for(int x=max(0,u-t+0);x<=min(m,u+t);x++)if(((x-u-t)&1)==0)U[u+t]=max(U[u+t],M[x]);}
 // T: table over w-bit window -> y bit
 double run(const vector<char>&T,int w){int S=1<<(w-1);const int DM=2*t+3;typedef vector<double> A;map<pair<int,int>,A> cur,nx;
  auto put=[&](int u,int G,int q0,int q1,const double*src,map<pair<int,int>,A>&mp){ // process bond u with height G
   int L=U[u+t];if(G<L)return;int p=(u+t)&1;int&q=p?q1:q0;if(G==L){while(q<=m&&q<=u+t&&M[q]==L)q+=2;}
   if(q<=m&&q<=u-t)return;for(int z:{q0,q1})if(z<=m&&abs(G-M[z])>z+t-u)return;
   int D=G-L;if(D>=DM){if(q0>m&&q1>m)D=DM-1;else{fprintf(stderr,"D overflow\n");exit(1);}}
   A&a=mp[{q0,q1}];if(a.empty())a.assign(DM*S,0);for(int k=0;k<S;k++)a[D*S+k]+=src[k];};
  vector<double>ini(S,1./S);for(int G=U[0];G<=M[0]+2*t;G+=2)put(-t,G,0,1,ini.data(),cur);
  double Lg=0;vector<double>o0(S),o1(S);
  for(int u=-t;u<m+t;u++){nx.clear();double z=0;for(auto&kv:cur)for(int D=0;D<DM;D++){double*a=&kv.second[D*S];double sm=0;for(int k=0;k<S;k++)sm+=a[k];if(sm==0)continue;
    fill(o0.begin(),o0.end(),0);fill(o1.begin(),o1.end(),0);for(int k=0;k<S;k++)if(a[k]>0)for(int e=0;e<2;e++){int x=2*k+e;(T[x]?o1:o0)[x&(S-1)]+=a[k]*.5;}
    int G=U[u+t]+D;double s0=0,s1=0;for(int k=0;k<S;k++)s0+=o0[k],s1+=o1[k];
    if(s0>0)put(u+1,G+1,kv.first.first,kv.first.second,o0.data(),nx);if(s1>0)put(u+1,G-1,kv.first.first,kv.first.second,o1.data(),nx);}
   for(auto&kv:nx)for(double v:kv.second)z+=v;if(z==0)return -INFINITY;Lg+=log2(z);for(auto&kv:nx)for(double&v:kv.second)v/=z;swap(cur,nx);}
  return Lg;}};
vector<char> comp2(int L){vector<char>t(32);for(int x=0;x<32;x++){int n=0;for(int i=0;i<3;i++)n|=((L>>((x>>i)&7))&1)<<i;t[x]=(L>>n)&1;}return t;}
int main(int c,char**a){if(string(a[1])=="test"){mt19937 g(1);double worst=0;for(int tr=0;tr<60;tr++){int t=1+g()%4,m=3+g()%7,Lw=g()%256;int n=m+2*t+4;if(n>18){continue;}
   map<string,double>P;for(int X=0;X<(1<<n);X++){V y(n);for(int i=0;i<n;i++)y[i]=X>>i&1;auto ap=[&](int L){V z;for(size_t i=0;i+2<y.size();i++)z.push_back((L>>(4*y[i]+2*y[i+1]+y[i+2]))&1);y=z;};ap(Lw);ap(Lw);for(int k=0;k<t;k++)ap(184);string s;for(int b:y)s+='0'+b;P[s]+=1./(1<<n);}
   auto T=comp2(Lw);for(int S=0;S<(1<<m);S++){string s;for(int i=0;i<m;i++)s+='0'+(S>>i&1);double q=exp2(Sol(s,t).run(T,5)),p=P.count(s)?P[s]:0;worst=max(worst,fabs(p-q));}}
  printf("brute-force max abs error %g\n",worst);return 0;}
 ifstream f(a[1]);string want=a[2];int lo=atoi(a[3]),hi=atoi(a[4]),len=c>5?atoi(a[5]):4096;string id,s;int ll,age;while(f>>id>>ll>>age>>s)if(id==want){Sol S(s.substr(0,len),age);for(int L=lo;L<hi;L++){double g=S.run(comp2(L),5);if(!isinf(g))printf("%d %.4f\n",L,g);else printf("%d dead\n",L);fflush(stdout);}}}
