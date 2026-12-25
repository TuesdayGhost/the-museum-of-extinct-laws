// ROCK: how many cells must be dug to identify the OLDEST of K unknown laws? Pools of P random laws, all P^K histories.
// For a true world p, the hardest rival is the world q (with a different oldest law, not identical) of least KL(p||q) per
// 8-cell sample. Digging cost ~ log2(#histories)/KL. Also counts rivals refuted outright (impossible words).
#include "laws.hpp"
int main(int c,char**v){const int m=8;int n=atoi(v[1]),Kmax=atoi(v[2]);const int P=atoi(v[3]);printf("pool,K,trial,H,minKL,cells,frac_refuted,identical\n");
  #pragma omp parallel for schedule(dynamic,1) collapse(2)
  for(int q=0;q<n;q++)for(int K=1;K<=Kmax;K++){Rng g(90210+q);vector<int>pool;while(pool.size()<P){int r=g.below(256);if(std::find(pool.begin(),pool.end(),r)==pool.end())pool.push_back(r);}
    vector<vector<float>>w(1);w[0].assign(1u<<(m+2*K),std::ldexp(1.0,-(m+2*K)));vector<u32>id(1,0);
    for(int j=1;j<=K;j++){int Lin=m+2*(K-j+1),Lo=Lin-2;u32 Mk=(1u<<Lo)-1;vector<vector<u32>>mp(P,vector<u32>(1u<<Lin));for(int p=0;p<P;p++){Law l(pool[p]);for(u32 x=0;x<(1u<<Lin);x++)mp[p][x]=(u32)l((u64)x,(u64)x>>1,(u64)x>>2)&Mk;}
      vector<u32>nid(id.size()*P);vector<vector<float>>nw;std::unordered_map<u64,u32>dic;vector<u32>tr(w.size()*P);
      for(size_t i=0;i<w.size();i++)for(int p=0;p<P;p++){vector<float>z(1u<<Lo,0);for(u32 x=0;x<w[i].size();x++)z[mp[p][x]]+=w[i][x];u64 h=1;for(float e:z){u32 b;memcpy(&b,&e,4);h=mix(h,b);}auto it=dic.insert({h,(u32)nw.size()});if(it.second)nw.push_back(std::move(z));tr[i*P+p]=it.first->second;}
      for(size_t h=0;h<id.size();h++)for(int p=0;p<P;p++)nid[h*P+p]=tr[(size_t)id[h]*P+p];id.swap(nid);w.swap(nw);}
    size_t N=id.size(),top=N/P;vector<u16>has(w.size(),0);for(size_t h=0;h<N;h++)has[id[h]]|=1u<<(h/top);
    vector<vector<float>>lg(w.size());for(size_t i=0;i<w.size();i++){lg[i].resize(256);for(int k=0;k<256;k++)lg[i][k]=w[i][k]>0?log2f(w[i][k]):-1e9f;}
    for(int tr=0;tr<40;tr++){size_t h=((u64)g()>>8)%N;u32 a=id[h];int A=h/top;double H=0;for(float p:w[a])if(p>0)H-=p*log2(p);bool ident=has[a]&~(1u<<A);double best=1e9;long ref=0,riv=0;
      for(size_t i=0;i<w.size();i++){if(i==a||!(has[i]&~(1u<<A)))continue;riv++;float s=0;const float*x=w[a].data(),*lx=lg[a].data(),*ly=lg[i].data();
        #pragma GCC ivdep
        for(int k=0;k<256;k++)s+=x[k]*(lx[k]-ly[k])*(x[k]>0);if(s>1e4)ref++;else best=std::min(best,(double)s);}
      #pragma omp critical
      printf("%d,%d,%d,%.4f,%.4g,%.4g,%.4f,%d\n",q,K,tr,H,best,best<1e8?log2((double)N)/std::max(best,1e-7):0.0,riv?ref/(double)riv:0,ident);}}}
