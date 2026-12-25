// Replicates and exports 2-D specimens chosen by experiments/curate.py (selection rule: journal, section 8)
// THE HUNT (2-D wing). Pairs of outer-totalistic laws (B/S, 8 neighbours, no birth from nothing) are drawn uniformly at
// random. World: 128x128 torus, coin-flip creation, extinct law 100 steps, living law 1000 steps.
// Controls: living law from coin flips; from coin flips with the SAME density the extinct law left behind.
#include "laws.hpp"
typedef u64 v8_;const int N=128;
struct G{u64 r[N][2];};
struct Rule2{u32 b,s;};
static inline void add(u64 x,u64&a,u64&b,u64&c,u64&d){u64 t=a&x;a^=x;u64 u=b&t;b^=t;t=c&u;c^=u;d^=t;}
static void step(const G&g,G&o,Rule2 R){for(int y=0;y<N;y++){const u64*U=g.r[(y+N-1)%N],*M=g.r[y],*D=g.r[(y+1)%N];for(int k=0;k<2;k++){int q=k^1;u64 a=0,b=0,c=0,d=0;for(const u64*p:{U,M,D}){u64 l=p[k]<<1|p[q]>>63,r=p[k]>>1|p[q]<<63;add(l,a,b,c,d);add(r,a,b,c,d);if(p!=M)add(p[k],a,b,c,d);}
      u64 z=0,cc=M[k];for(int n=0;n<=8;n++){if(!((R.b>>n|R.s>>n)&1))continue;u64 e=(n&1?a:~a)&(n&2?b:~b)&(n&4?c:~c)&(n&8?d:~d);z|=e&((R.b>>n&1?~cc:0)|(R.s>>n&1?cc:0));}o.r[y][k]=z;}}}
struct M{double d,a;vector<u32>h;};
static void rnd(G&g,Rng&r,double p){for(auto&y:g.r)for(auto&w:y){if(p==.5){w=r();continue;}u64 z=0;for(int i=0;i<64;i++)z|=(u64)(r.uni()<p)<<i;w=z;}}
static void run(G&g,Rule2 R,int t){G o;for(int i=0;i<t;i++){step(g,o,R);g=o;}}
static M meas(G&g,Rule2 R){M m;m.d=m.a=0;m.h.assign(512,0);for(int k=0;k<8;k++){G o;step(g,o,R);for(int y=0;y<N;y++)for(int q=0;q<2;q++){m.d+=__builtin_popcountll(o.r[y][q]);m.a+=__builtin_popcountll(o.r[y][q]^g.r[y][q]);}
    if(k==0)for(int y=0;y<N;y++)for(int x=0;x<N;x++){int p=0;for(int dy=0;dy<3;dy++)for(int dx=0;dx<3;dx++){int X=(x+dx)%N;p=p<<1|(int)(g.r[(y+dy)%N][X>>6]>>(X&63)&1);}m.h[p]++;}
    g=o;}double T=8.0*N*N;m.d/=T;m.a/=T;return m;}
static void b64(const G&g,FILE*f){static const char*T="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";vector<u8>b;for(auto&y:g.r)for(u64 w:y)for(int i=0;i<8;i++)b.push_back(w>>(8*i));for(size_t i=0;i<b.size();i+=3){u32 v=b[i]<<16|(i+1<b.size()?b[i+1]<<8:0)|(i+2<b.size()?b[i+2]:0);fputc(T[v>>18],f);fputc(T[v>>12&63],f);fputc(i+1<b.size()?T[v>>6&63]:'=',f);fputc(i+2<b.size()?T[v&63]:'=',f);}}
// input lines: cat id Ab As Bb Bs ; replicates on 8 fresh seeds and exports the bitmaps of the original seed
int main(int c,char**v){struct J{int cat,id;Rule2 A,B;double r[8][3];G ext,end,ctl;};vector<J>js;int a[6];while(scanf("%d %d %d %d %d %d",a,a+1,a+2,a+3,a+4,a+5)==6){J j;j.cat=a[0];j.id=a[1];j.A={(u32)a[2],(u32)a[3]};j.B={(u32)a[4],(u32)a[5]};js.push_back(j);}
  #pragma omp parallel for schedule(dynamic,1)
  for(size_t q=0;q<js.size();q++){auto&j=js[q];for(int k=0;k<8;k++){Rng g(555000111ull+j.id*64+k);G x,y,z;rnd(x,g,.5);run(x,j.A,100);M m=meas(x,j.A);rnd(y,g,.5);rnd(z,g,m.d);run(x,j.B,1000);run(y,j.B,1000);run(z,j.B,1000);j.r[k][0]=meas(x,j.B).a;j.r[k][1]=meas(y,j.B).a;j.r[k][2]=meas(z,j.B).a;}
    Rng g(1000000ull+j.id);g.below(256);g.below(512);g.below(256);g.below(512);G x,z;rnd(x,g,.5);run(x,j.A,100);j.ext=x;run(x,j.B,1000);j.end=x;Rng h(9000000ull+j.id);double d=0;for(auto&y:j.ext.r)for(u64 w:y)d+=__builtin_popcountll(w);rnd(z,h,d/(N*N));run(z,j.B,1000);j.ctl=z;}
  printf("[");for(size_t q=0;q<js.size();q++){auto&j=js[q];printf("%s{\"cat\":%d,\"id\":%d,\"A\":[%u,%u],\"B\":[%u,%u],\"rep\":[",q?",\n":"",j.cat,j.id,j.A.b,j.A.s,j.B.b,j.B.s);for(int k=0;k<8;k++)printf("%s[%.4f,%.4f,%.4f]",k?",":"",j.r[k][0],j.r[k][1],j.r[k][2]);printf("],\"ext\":\"");b64(j.ext,stdout);printf("\",\"end\":\"");b64(j.end,stdout);printf("\",\"ctl\":\"");b64(j.ctl,stdout);printf("\"}");}printf("]\n");}
