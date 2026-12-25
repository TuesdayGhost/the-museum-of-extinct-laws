// CONFOUNDING: pools of 16 laws drawn at random; ALL 16^K histories of K one-step epochs are enumerated and
// grouped by their exact 8-cell present. How much does the present say about the law d epochs ago
//   (known)   if every later law is known;   (unknown) if nothing but the pool is known?
#include "laws.hpp"
int main(int c,char**v){const int m=8,K=5,P=16;int n=atoi(v[1]);printf("pool,surjOnly,d,known,unknown,maxbits\n");
  int surj[]={15,30,45,51,60,75,85,86,89,90,101,102,105,106,120,135,149,150,153,154,165,166,169,170,180,195,204,210,225,240};
  #pragma omp parallel for schedule(dynamic,1)
  for(int q=0;q<n;q++){Rng g(90210+q);vector<int>pool;bool so=q%3==2;while(pool.size()<P){int r=so?surj[g.below(30)]:g.below(256);if(std::find(pool.begin(),pool.end(),r)==pool.end())pool.push_back(r);}
    // worlds at level j are exact distributions of words of length m+2(K-j)
    vector<vector<double>>w(1);w[0].assign(1u<<(m+2*K),std::ldexp(1.0,-(m+2*K)));vector<u32>id(1,0);
    vector<vector<u32>>lvl; 
    for(int j=1;j<=K;j++){int Lin=m+2*(K-j+1),Lo=Lin-2;u32 M=(1u<<Lo)-1;vector<vector<u32>>mp(P,vector<u32>(1u<<Lin));for(int p=0;p<P;p++){Law l(pool[p]);for(u32 x=0;x<(1u<<Lin);x++)mp[p][x]=(u32)l((u64)x,(u64)x>>1,(u64)x>>2)&M;}
      vector<u32>tr(w.size()*P);vector<vector<double>>nw;std::unordered_map<u64,u32>dic;
      for(size_t i=0;i<w.size();i++)for(int p=0;p<P;p++){vector<double>z(1u<<Lo,0);auto&a=w[i];auto&f=mp[p];for(u32 x=0;x<a.size();x++)z[f[x]]+=a[x];u64 h=1;for(double e:z){u64 b;memcpy(&b,&e,8);h=mix(h,b);}auto it=dic.insert({h,(u32)nw.size()});if(it.second)nw.push_back(std::move(z));tr[i*P+p]=it.first->second;}
      vector<u32>nid(id.size()*P);for(size_t h=0;h<id.size();h++)for(int p=0;p<P;p++)nid[h*P+p]=tr[(size_t)id[h]*P+p];id.swap(nid);w.swap(nw);}
    // history index = digits base P, most significant = oldest
    size_t N=id.size();for(int d=0;d<K;d++){size_t lo=1;for(int i=0;i<d;i++)lo*=P; // law with d later laws: digit d
      auto cond=[&](bool known){ // H(A_d | present [, later laws])
        std::unordered_map<u64,std::array<u32,16>>T;for(size_t h=0;h<N;h++){u64 key=id[h];if(known)key=key<<24|(h%lo);auto it=T.find(key);if(it==T.end()){std::array<u32,16>z;z.fill(0);it=T.insert({key,z}).first;}it->second[(h/lo)%P]++;}
        double H=0;for(auto&k:T){double s=0;for(u32 x:k.second)s+=x;for(u32 x:k.second)if(x)H-=x/(double)N*log2(x/s);}return 4-H;};
      double a=cond(true),b=cond(false);
      #pragma omp critical
      printf("%d,%d,%d,%.4f,%.4f,4\n",q,so,d,a,b);}}}
