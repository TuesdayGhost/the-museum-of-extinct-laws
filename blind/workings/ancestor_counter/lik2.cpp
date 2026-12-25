// exact log2 P(snapshot|history): transfer matrix over the composite rule. usage: lik I|II
#include <bits/stdc++.h>
using namespace std; typedef vector<int> VI;
vector<char> comp(const VI&laws){int r=laws.size(),w=2*r+1;vector<char>t(1<<w);
 for(int x=0;x<(1<<w);x++){int v=x,l=w;for(int L:laws){int n=0;for(int i=0;i+2<l;i++)n|=((L>>((v>>i)&7))&1)<<i;v=n;l-=2;}t[x]=v;}return t;}
// windows: bit w-1 = leftmost
double openL(const vector<char>&t,int w,const string&s){int S=1<<(w-1);vector<double>a(S,1.0/S),b(S);double L=0;
 for(char c:s){fill(b.begin(),b.end(),0);int o=c-'0';for(int q=0;q<S;q++)if(a[q]>0)for(int e=0;e<2;e++){int x=q*2+e;if(t[x]==o)b[x&(S-1)]+=a[q]*.5;}
  double z=0;for(double v:b)z+=v;if(z==0)return -INFINITY;L+=log2(z);for(auto&v:b)v/=z;swap(a,b);}return L;}
double ringL(const vector<char>&t,int w,const string&s){int S=1<<(w-1);vector<float>a((size_t)S*S,0),b((size_t)S*S);double L=0;for(int q=0;q<S;q++)a[(size_t)q*S+q]=1;
 for(char c:s){fill(b.begin(),b.end(),0);int o=c-'0';for(int q=0;q<S;q++)for(int e=0;e<2;e++){int x=q*2+e;if(t[x]==o){float*B=&b[(size_t)(x&(S-1))*S],*A=&a[(size_t)q*S];for(int j=0;j<S;j++)B[j]+=A[j]*.5f;}}
  float z=0;for(float v:b)z=max(z,v);if(z==0)return -INFINITY;L+=log2(z);float iz=1/z;for(auto&v:b){v*=iz;if(v<1e-30f&&v>0)v=1e-30f;}swap(a,b);}
 double tr=0;for(int q=0;q<S;q++)tr+=a[(size_t)q*S+q];return tr>0?L+log2(tr):-INFINITY;}
int main(int c,char**v){string id,s;int a,b;ifstream f(v[1]);while(f>>id>>a>>b>>s){vector<pair<double,int>>r;int dead=0;for(int L=0;L<256;L++){auto t=comp({L,L});double g=openL(t,5,s);if(isinf(g)){dead++;continue;}g=ringL(t,5,s);if(isinf(g))dead++;else r.push_back({g+s.size(),L});}sort(r.rbegin(),r.rend());printf("%s impossible %d; llr vs none:",id.c_str(),dead);for(size_t i=0;i<r.size()&&i<45;i++)printf(" %d:%.2f",r[i].second,r[i].first);puts("");}return 0;}
