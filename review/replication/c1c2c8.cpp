#include "common.h"
int shortestOrphan(int n){ // subset construction over de Bruijn states
 map<int,int>d;queue<int>q;d[15]=0;q.push(15);while(!q.empty()){int S=q.front();q.pop();for(int o=0;o<2;o++){int T=0;
  for(int s=0;s<4;s++)if(S>>s&1)for(int b=0;b<2;b++)if(((n>>(2*s+b))&1)==o)T|=1<<((2*s+b)&3);
  if(!T)return d[S]+1; if(!d.count(T)){d[T]=d[S]+1;q.push(T);}}}return 0;}
int main(){for(u64 seed:{1,2}){initY(seed);
 // identity
 u64 id=fingerprint(elem(204),128);int inv=0;map<int,int>h;vector<int>I;bool ok=true;
 map<u64,vector<int>>c1,c2;
 for(int n=0;n<256;n++){Map f=elem(n);u64 a=fingerprint(f,128);if(a==id){inv++;I.push_back(n);}int o=shortestOrphan(n);h[o]++;ok&=(o==0)==(a==id);
  c1[a].push_back(n);c2[fingerprint(compose(f,n),128)].push_back(n);}
 printf("seed %d C1 invariant=%d consistent-with-surjectivity=%d; shortest forbidden word length histogram:",(int)seed,inv,ok);for(auto&x:h)printf(" %d:%d",x.first,x.second);puts("");
 int u1=0,u2=0;double H1=0,H2=0;for(auto&x:c1){u1+=x.second.size()==1;if(x.second.size()==1)printf("unique s=1: %d\n",x.second[0]);double p=x.second.size()/256.;H1-=p*log2(p);}for(auto&x:c2){u2+=x.second.size()==1;double p=x.second.size()/256.;H2-=p*log2(p);}
 printf("C2 s=1 classes=%zu unique=%d H=%.3f bits; s=2 classes=%zu unique=%d (%.1f%%) H=%.3f\n",c1.size(),u1,H1,c2.size(),u2,u2/2.56,H2);
 map<string,int>triv;for(int n=0;n<256;n++)triv[canon(elem(n))]++;int tu=0;for(auto&x:triv)tu+=x.second==1;
 printf("  s=1 classes explained by shift+input-complement alone: %zu (unique %d)\n",triv.size(),tu);
 // same set question when s unknown in {1,2}
 int uu=0;for(auto&x:c2)if(x.second.size()==1&&(!c1.count(x.first)))uu++;printf("  s=2 unique and also not equal to any one-step present: %d\n",uu);
 // longer eras s=3,4
 if(seed==1)for(int s=3;s<=4;s++){map<u64,int>c;for(int n=0;n<256;n++){Map f=elem(n);for(int k=1;k<s;k++)f=compose(f,n);c[fingerprint(f,2*f.size())]++;}int u=0;for(auto&x:c)u+=x.second==1;printf("  s=%d classes=%zu unique=%d\n",s,c.size(),u);}
 // extra: L sensitivity
 for(int L:{2,3,4,5,6,8,10}){set<u64>a;for(int n=0;n<256;n++)a.insert(fingerprint(elem(n),L));printf("  words<=%d: %zu classes\n",L,a.size());}
 }
 // C8 biased p=1/4, exact integer word weights for words of length m
 for(int m:{1,2,3,6,8}){for(int pn:{1,2,3}){ // p = pn/8
  vector<int>s;for(int n=0;n<256;n++){vector<u64>c(1<<m,0);for(int x=0;x<1<<(m+2);x++){int y=0;for(int i=0;i<m;i++)y|=((n>>((x>>i)&7))&1)<<i;u64 w=1;for(int i=0;i<m+2;i++)w*=(x>>i&1)?pn:8-pn;c[y]+=w;}
   bool ok=true;for(int y=0;y<1<<m;y++){u64 w=64;for(int i=0;i<m;i++)w*=(y>>i&1)?pn:8-pn;ok&=w==c[y];}if(ok)s.push_back(n);}
  printf("C8 p=%d/8 m=%d invariant laws:",pn,m);for(int n:s)printf(" %d",n);puts("");}}
}
