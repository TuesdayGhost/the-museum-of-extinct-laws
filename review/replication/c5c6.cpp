#include "ca.h"
// args: B m W seed times... ; laws A list fixed.  Prints TV(A then B^t, control) and TV(control,control') noise floor
int main(int c,char**v){int B=atoi(v[1]),m=atoi(v[2]);size_t W=atol(v[3]);u64 seed=atol(v[4]);set<int>T;for(int i=6;i<c;i++)T.insert(atoi(v[i]));
 vector<int>As;{stringstream s(v[5]);string q;while(getline(s,q,','))As.push_back(stoi(q));}
 Rng g(seed);vector<Row>X;Row y(W);for(int a:As){Row r=coins(W,g);step(r,y,a);X.push_back(r);}Row c1=coins(W,g),c2=coins(W,g);
 printf("B=%d m=%d N=%zu seed=%lu\n   t  floor  ",B,m,W*64,(unsigned long)seed);for(int a:As)printf(" A%-6d",a);printf(" dens(ctrl)\n");int t=0;
 for(int q:T){for(;t<q;t++){for(auto&r:X)step(r,y,B);step(c1,y,B);step(c2,y,B);}
  vector<double>k1(1<<m),k2(1<<m);words(c1,m,k1);words(c2,m,k2);printf("%6d %.4f",t,tv(k1,k2));for(auto&r:X){vector<double>k(1<<m);words(r,m,k);printf("  %.4f",tv(k,k1));}printf("  %.4f\n",dens(c1));fflush(stdout);}}
