// Independent verification of the fingerprint by brute-force word counting (12-cell words), on random histories; padding test.
#include "common.h"
vector<unsigned> cnt(const Map&F,int m){int w=lg(F.size());vector<unsigned>c(1<<m);int n=m+w-1;for(unsigned x=0;x<(1u<<n);x++){unsigned y=0;for(int i=0;i<m;i++)y|=unsigned(F[(x>>i)&(F.size()-1)])<<i;c[y]+=1u<<(6-(w-1));}return c;}
int main(){initY(7);mt19937 g(3);
 int bad=0;for(int i=0;i<200;i++){Map f=compose(elem(g()&255),g()&255),h(f.size()*4);for(size_t u=0;u<h.size();u++)h[u]=f[(u>>1)&(f.size()-1)];bad+=fingerprint(f,128)!=fingerprint(h,128);}printf("padding/shift failures %d/200\n",bad);
 int tested=0,agree=0,eq=0;while(tested<1500){int a=g()&255,d=g()&255,b=g()&255,c=g()&255;bool two=g()&1;Map x=compose(compose(elem(a),d),b),y=elem(c);if(two)y=compose(y,c);y=compose(y,b);
  bool e=fingerprint(x,128)==fingerprint(y,128);if(!e&&g()%20)continue;tested++;bool r=cnt(x,12)==cnt(y,12);agree+=r==e;eq+=e;}
 printf("history pairs tested %d (equal %d) agreement with brute force on 12-cell words %d\n",tested,eq,agree);}
