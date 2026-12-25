"""T3 check: predict the resurfacing strength at t=2^k from the exact extinction-day distribution alone.
Rules 90/60: Walsh coefficients squared; rule 150: cubed. Compare with simulated TV (data from engine burial run)."""
import numpy as np
from creation import dist
def wht(p):
    p=p.copy();n=len(p);h=1
    while h<n:
        p=p.reshape(-1,2,h);p=np.concatenate([p[:,:1]+p[:,1:],p[:,:1]-p[:,1:]],axis=1).reshape(-1);h*=2
    return p
u=np.full(256,1/256);res={}
for A in (200,232,18):
    n=dist([A],('bern',.5)); w=wht(n)
    res[A]={t:round(float(np.abs(wht(w**e)/256-u).sum()/2),4) for t,e in (('extinction day',1),('rule 90/60 at 2^k',2),('rule 150 at 2^k',3),('rule 90 at 2^j+2^k',4))}
if __name__=='__main__':
    for A in res: print(A,res[A])
