// CLI: reads lines "r1 s1 r2 s2 ... | r1 s1 ..." and prints 1 if the two histories have identical presents (all word lengths).
#include "laws.hpp"
#include <iostream>
#include <sstream>
int main(){std::string l;while(std::getline(std::cin,l)){History h[2];int k=0;std::istringstream i(l);std::string a;while(i>>a){if(a=="|"){k=1;continue;}int t;i>>t;h[k].push_back({atoi(a.c_str()),t});}vector<u32>x,y;int R0=radius(h[0]),R1=radius(h[1]);block_counts(h[0],8,x);block_counts(h[1],8,y);bool q=true;for(int j=0;j<256&&q;j++)q=((u64)x[j]<<2*R1)==((u64)y[j]<<2*R0);printf("%d\n",q&&same_measure(h[0],h[1]));}}
