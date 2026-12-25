// C10, run by the principal investigator after the sceptic's report, on the SCEPTIC's machinery (common.h), not the project's engine:
// law A (one step), then d known random laws (one step each). Entropy of the partition of the 256 A's by exact present.
#include "common.h"
#include <thread>
int main(int c,char**v){initY(11);const int L=64,n=atoi(v[1]),D=5;mt19937 g(atoi(v[2]));vector<vector<int>>seq(n,vector<int>(D));for(auto&s:seq)for(int&x:s)x=g()%256;
 vector<vector<double>>H(D+1,vector<double>(n)),Z(D+1,vector<double>(n));vector<thread>T;atomic<int>nx{0};
 for(int t=0;t<2;t++)T.emplace_back([&]{for(int i;(i=nx++)<n;){vector<Map>m(256);for(int a=0;a<256;a++)m[a]=elem(a);for(int d=0;d<=D;d++){if(d)for(auto&q:m)q=compose(q,seq[i][d-1]);
   map<u64,int>h;map<string,u64>memo;int cst=0;for(auto&q:m){string k=canon0(q);cst+=k.size()==1;auto it=memo.find(k);if(it==memo.end()){Map z(k.begin(),k.end());while(z.size()<8){size_t n0=z.size();for(size_t j=0;j<n0;j++)z.push_back(z[j]);} /* pad: fingerprint() needs width >= 3 */it=memo.emplace(k,fingerprint(z,L)).first;}h[it->second]++;}
   double e=0;for(auto&p:h){double f=p.second/256.;e-=f*log2(f);}H[d][i]=e;Z[d][i]=cst/256.;}}});for(auto&t:T)t.join();
 for(int d=0;d<=D;d++){auto h=H[d];sort(h.begin(),h.end());double s=0,z=0;int dead=0;for(double x:h){s+=x;dead+=x<1e-9;}for(double x:Z[d])z+=x;printf("later laws %d: median %.3f mean %.3f quartiles %.3f %.3f; sequences with 0 bits %.1f%%; pasts ending constant %.1f%%\n",d,h.size()%2?h[n/2]:(h[n/2]+h[n/2-1])/2,s/n,h[n/4],h[3*n/4],100.*dead/n,100*z/n);}}
