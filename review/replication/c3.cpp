// C3: full census of 256^3 one-step histories, with triviality breakdown.
#include "common.h"
#include <thread>
int main(int c,char**v){int seed=c>1?atoi(v[1]):7;initY(seed);const int L=c>2?atoi(v[2]):128;
 vector<Map>one(256);vector<u64>h1(256),h11(256);vector<string>k1(256),k11(256);
 for(int a=0;a<256;a++){one[a]=elem(a);h1[a]=fingerprint(one[a],L);Map q=compose(one[a],a);h11[a]=fingerprint(q,L);k1[a]=canon(one[a]);k11[a]=canon(q);}
 u64 K0=h1[0],K1=h1[255];
 set<u64>simple(h1.begin(),h1.end());simple.insert(h11.begin(),h11.end());set<string>ks(k1.begin(),k1.end());ks.insert(k11.begin(),k11.end());
 // distribution classes of A2A1 -> present under B depends only on class
 vector<int>cls(65536);vector<char>lit2(65536),dist2(65536);unordered_map<u64,int>id;vector<Map>rep;
 for(int a=0;a<256;a++)for(int b=0;b<256;b++){Map m=compose(one[a],b);u64 h=fingerprint(m,L);auto it=id.emplace(h,(int)rep.size());if(it.second)rep.push_back(m);
   int i=a*256+b;cls[i]=it.first->second;dist2[i]=simple.count(h);lit2[i]=ks.count(canon(m));}
 int N=rep.size();printf("distinct 2-step presents: %d\n",N);fflush(stdout);
 vector<u64>H((size_t)N*256);vector<thread>T;for(int t=0;t<2;t++)T.emplace_back([&,t]{for(int i=t;i<N;i+=2)for(int b=0;b<256;b++)H[(size_t)i*256+b]=fingerprint(compose(rep[i],b),L);});for(auto&t:T)t.join();
 {set<u64>s(H.begin(),H.end());printf("distinct 3-step presents: %zu\n",s.size());}
 long ph=0,nonconst=0,onlyB=0,simpleAny=0;long cat[6]={0};set<u64>phP;set<int>pairs;long byInvA2=0,bInv=0;map<int,long>byB;
 bool inv[256];for(int n=0;n<256;n++)inv[n]=h1[n]==h1[204];
 long variantNoB=0;
 for(int b=0;b<256;b++){unordered_map<u64,vector<int>>who;set<string>lits;
  for(int q=0;q<256;q++){Map f=compose(one[q],b),g=compose(compose(one[q],q),b);who[fingerprint(f,L)].push_back(q);who[fingerprint(g,L)].push_back(q);lits.insert(canon(f));lits.insert(canon(g));}
  for(int a=0;a<256;a++)for(int d=0;d<256;d++){int i=a*256+d;u64 h=H[(size_t)cls[i]*256+b];if(h==K0||h==K1)continue;nonconst++;
   auto it=who.find(h);if(it==who.end())continue;simpleAny++;bool bad=false;for(int q:it->second)bad|=q==a||q==d;if(bad)continue;variantNoB++;if(h==h1[b])continue;
   ph++;byB[b]++;phP.insert(h);pairs.insert(i);
   if(!dist2[i])onlyB++;
   if(inv[b])bInv++;
   if(d==51||d==15||d==85)cat[0]++; else if(lit2[i])cat[1]++; else if(dist2[i])cat[2]++;
   else if(lits.count(canon(compose(compose(one[a],d),b))))cat[3]++; else cat[4]++;}}
 printf("nonconstant histories %ld; matching some single-law past (any C) %ld\nphantoms %ld (%.2f%%) onlyB %ld; without 'not B alone' condition %ld\n",nonconst,simpleAny,ph,ph*100./16777216,onlyB,variantNoB);
 const char*nm[]={"A2 is complement/shifted complement (C=255-A1)","A2A1 literally = C or CC (mod shift, input complement)","A2A1 same distribution as C/CC, not literal","only after B: B A2 A1 literally = B C / B C C","only after B, purely distributional"};
 for(int i=0;i<5;i++)printf("  %-60s %ld (%.1f%%)\n",nm[i],cat[i],100.*cat[i]/ph);
 printf("  phantoms with B measure-preserving: %ld; distinct phantom presents %zu; distinct (A1,A2) pairs %zu\n",bInv,phP.size(),pairs.size());
}
