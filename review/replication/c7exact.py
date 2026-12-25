# exact density of the fatal word after s steps, by full enumeration of the light cone
import numpy as np
def go(n,s,m,pats):
    w=2*s+m; X=np.arange(1<<w,dtype=np.uint32); k=w; T=np.array([(n>>i)&1 for i in range(8)],np.uint32)
    for _ in range(s):
        Y=np.zeros_like(X)
        for i in range(k-2): Y|=T[(X>>i)&7]<<i
        X=Y;k-=2
    return {p:int((X==int(p,2)).sum()) for p in pats},w
for s in range(1,11):
    a,w=go(78,s,2,['00']); print(f"78^{s}: P(00)={a['00']}/2^{w}  ratio to 3*2^-(s+3): {a['00']/2**w/(3*2.**-(s+3)):.4f}",end=' | ')
    b,w=go(178,s,3,['000','111']); print(f"178^{s}: P(000)={b['000']}/2^{w} P(111)={b['111']}/2^{w}")
for s in range(1,11):
    b,w=go(78,s,3,['111']);print(f"78^{s} P(111)*2^s={b['111']/2**w*2**s:.4f}",end=' ')
print()
