// exhaustive ring-preimage tree for laws 106,180,150,(90): excavate y = state at the moment the living law began
#include <bits/stdc++.h>
using namespace std;
string step(int L,const string&s){int n=s.size();string o(n,'0');for(int i=0;i<n;i++){int k=4*(s[(i+n-1)%n]-'0')+2*(s[i]-'0')+(s[(i+1)%n]-'0');o[i]='0'+((L>>k)&1);}return o;}
// generic: for right-permutive walk right; left-permutive walk left
vector<string> pre(int L,const string&s,bool right){int n=s.size();vector<string>R;set<string>S;for(int q=0;q<4;q++){string x(n,'0');
 if(right){int a=q>>1,b=q&1;x[0]='0'+a;x[1]='0'+b;for(int i=1;i<=n;i++){int t=s[i%n]-'0',e;int k=4*a+2*b;if(((L>>k)&1)==t)e=0;else e=1; if(i+1<n)x[i+1]='0'+e;a=b;b=e;}}
 else{int c=q>>1,b=q&1;/*c=x[0],b=x[n-1]*/x[0]='0'+c;x[n-1]='0'+b;for(int i=n-1;i>=2;i--){int t=s[i]-'0';int k=2*b+c;int a=(((L>>k)&1)==t)?0:1;x[i-1]='0'+a;c=b;b=a;}}
 if(step(L,x)==s)S.insert(x);}
 return vector<string>(S.begin(),S.end());}
int main(){ifstream f("spec.txt");string id,s;int ll,age;while(f>>id>>ll>>age>>s){if(ll!=106&&ll!=180&&ll!=150)continue;bool right=ll!=180;vector<string>c={s};fprintf(stderr,"%s",id.c_str());
 for(int t=0;t<age;t++){vector<string>d;for(auto&x:c)for(auto&y:pre(ll,x,right))d.push_back(y);c=d;fprintf(stderr," %zu",c.size());if(c.size()>2000)break;}fprintf(stderr,"\n");
 for(auto&y:c){string z=y;for(int t=0;t<age;t++)z=step(ll,z);if(z!=s)fprintf(stderr,"BAD\n");cout<<id<<" 204 0 "<<y<<"\n";}}}
