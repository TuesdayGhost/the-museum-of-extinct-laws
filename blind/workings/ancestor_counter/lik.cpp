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
int main(int c,char**v){ifstream f("spec.txt");string id,s;int ll,age;string set=v[1];while(f>>id>>ll>>age>>s){if(id.substr(0,id.find('-'))!=set)continue;
 struct R{double o;VI h;int st;};vector<R>r;int dead=0,tot=0;
 auto run=[&](VI e,int st){VI h=e;for(int i=0;i<age;i++)h.push_back(ll);auto t=comp(h);double o=openL(t,2*h.size()+1,s);tot++;if(isinf(o))dead++;else r.push_back({o,h,st});};
 if(set=="I"){for(int L=0;L<256;L++)for(int k=1;k<=3;k++)run(VI(k,L),k);}else for(int a=0;a<256;a++)for(int b=0;b<256;b++)run({a,b},2);
 sort(r.begin(),r.end(),[](auto&a,auto&b){return a.o>b.o;});double best=r[0].o;int n=0;
 printf("# %s tot %d impossible %d\n",id.c_str(),tot,dead);
 for(auto&x:r){if(x.o<best-(set=="I"?14:16)||n>400)break;n++;auto t=comp(x.h);double g=ringL(t,2*x.h.size()+1,s);printf("%s %.5f %.5f ",id.c_str(),g,x.o);if(set=="I")printf("%dx%d\n",x.h[0],x.st);else printf("%d,%d\n",x.h[0],x.h[1]);}
 fflush(stdout);}}
