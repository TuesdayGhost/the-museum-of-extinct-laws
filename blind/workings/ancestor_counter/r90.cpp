// III-03: rule 90 age 31. (90)^31 kernel on ring 4096 is 62-dim inside {period-64 strings}. Beam-sum over the unknown periodic mask p, 64 rows sharing p.
#include <bits/stdc++.h>
using namespace std;const int N=4096;typedef vector<int> V;
V st(const V&s){V o(N);for(int i=0;i<N;i++)o[i]=s[(i+N-1)%N]^s[(i+1)%N];return o;}
V app(V s,int k){while(k--)s=st(s);return s;}
int main(int c,char**a){ifstream f("spec.txt");string id,s;int ll,age;V S(N);bool shuffle=c>1&&string(a[1])=="null";int plant=c>2?atoi(a[2]):-1;
 while(f>>id>>ll>>age>>s)if(id=="III-03")for(int i=0;i<N;i++)S[i]=s[i]-'0';
 if(shuffle){mt19937 g(5);V x(N);for(auto&b:x)b=g()&1;if(plant>=0)for(int k=0;k<2;k++){V o(N);for(int i=0;i<N;i++)o[i]=(plant>>(4*x[(i+N-1)%N]+2*x[i]+x[(i+1)%N]))&1;x=o;}S=app(x,31);}
 V z=st(S);/*z[i]=y[i-32]^y[i+32]*/ V y(N,0);bool ok=true;for(int q=0;q<64;q++){int i=q;for(int r=0;r<63;r++){int j=i+64;y[j%N]=y[i]^z[(i+32)%N];i=j;}ok&=((y[i]^y[q])==z[(i+32)%N]);}
 // now fix p so that 90^31(y0+p)=S : residual linear constraints
 V e=app(y,31);V res(N);int per=1;for(int i=0;i<N;i++){res[i]=e[i]^S[i];if(res[i]!=res[i%64])per=0;}
 // response of unit periodic masks
 vector<array<uint64_t,2>>eq;{vector<V>resp;for(int q=0;q<64;q++){V p(N,0);for(int i=q;i<N;i+=64)p[i]=1;resp.push_back(app(p,31));}
  set<pair<uint64_t,int>>u;for(int i=0;i<64;i++){uint64_t m=0;for(int q=0;q<64;q++)m|=(uint64_t)resp[q][i]<<q;u.insert({m,res[i]});}printf("chains ok %d periodic %d constraints %zu:",ok,per,u.size());for(auto&x:u){printf(" %016lx=%d",x.first,x.second);eq.push_back({x.first,(uint64_t)x.second});}puts("");}
 struct B{uint64_t p;double L;vector<double>f;};vector<tuple<double,int,uint64_t,int,int>>out;int dead=0;
 const int BW=300;
 for(int L=0;L<256;L++){int t[32];for(int x=0;x<32;x++){int n=0;for(int i=0;i<3;i++)n|=((L>>((x>>i)&7))&1)<<i;t[x]=(L>>n)&1;}
  vector<B>b={{0,0,vector<double>(64*16,1./16)}};bool pr=false;
  for(int q=0;q<64&&b.size();q++){vector<B>d;for(auto&x:b)for(int v=0;v<2;v++){B n{x.p|((uint64_t)v<<q),x.L,vector<double>(64*16,0)};bool good=true;
    for(int r=0;r<64&&good;r++){int o=y[r*64+q]^v;double Z=0;double*A=&x.f[r*16],*C=&n.f[r*16];for(int k=0;k<16;k++)if(A[k]>0)for(int e=0;e<2;e++){int w=2*k+e;if(t[w]==o){C[w&15]+=A[k]*.5;Z+=A[k]*.5;}}
     if(Z==0){good=false;break;}n.L+=log2(Z);for(int k=0;k<16;k++)C[k]/=Z;}
    if(good)d.push_back(move(n));}
   if(d.size()>BW){pr=true;nth_element(d.begin(),d.begin()+BW,d.end(),[](auto&a,auto&b){return a.L>b.L;});d.resize(BW);}b=move(d);}
  if(b.empty()){if(!pr)dead++;else printf("law %d beam died after pruning\n",L);continue;}
  double m=-1e18;uint64_t bp=0;for(auto&x:b){bool g=true;for(auto&e:eq)g&=(__builtin_popcountll(x.p&e[0])&1)==(int)e[1];if(g&&x.L>m)m=x.L,bp=x.p;}
  double sm=0;int cnt=0;for(auto&x:b){bool g=true;for(auto&e:eq)g&=(__builtin_popcountll(x.p&e[0])&1)==(int)e[1];if(g){sm+=exp2(x.L-m);cnt++;}}
  if(m>-1e17)out.push_back({m+log2(sm)+N-62,L,bp,cnt,(int)pr});else printf("law %d: %zu survivors violate constraints, pruned=%d\n",L,b.size(),pr);}
 sort(out.rbegin(),out.rend());printf("dead without pruning %d\n",dead);for(size_t i=0;i<out.size();i++){auto[g,L,p,cn,pr]=out[i];if(i<14||g>-61.9+0)printf("%d llr>=%.2f n=%d pruned=%d\n",L,g,cn,pr);}
 if(!shuffle){ofstream o("y90.txt");for(int i=0;i<(int)out.size()&&i<4;i++){auto[g,L,p,cn,pr]=out[i];o<<"III-03/"<<L<<" 204 0 ";for(int j=0;j<N;j++)o<<(y[j]^(int)((p>>(j%64))&1));o<<"\n";}}}
