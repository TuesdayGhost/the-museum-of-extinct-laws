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
int main(int c,char**v){int n=atoi(v[1]);u64 seed=atoll(v[2]);printf("id,Ab,As,Bb,Bs,dA,aA,d,a,d0,a0,dm,am,tv0,tvm,tvfloor\n");
  #pragma omp parallel for schedule(dynamic,8)
  for(int i=0;i<n;i++){Rng g(seed+i);auto draw=[&](){return Rule2{g.below(256)<<1,g.below(512)};};Rule2 A=draw(),B=draw();G x,y,z,w;rnd(x,g,.5);run(x,A,100);M mA=meas(x,A);
    rnd(y,g,.5);rnd(z,g,mA.d);rnd(w,g,mA.d);run(x,B,1000);run(y,B,1000);run(z,B,1000);run(w,B,1000);M X=meas(x,B),Y=meas(y,B),Z=meas(z,B),W=meas(w,B);
    char b[256];snprintf(b,256,"%d,%u,%u,%u,%u,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f\n",i,A.b,A.s,B.b,B.s,mA.d,mA.a,X.d,X.a,Y.d,Y.a,Z.d,Z.a,tv(X.h,Y.h),tv(X.h,Z.h),tv(Z.h,W.h));
    #pragma omp critical
    fputs(b,stdout);}}
