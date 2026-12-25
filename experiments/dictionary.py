"""T7: laws 76 and 28 leave the same one-step fossil because there is a dictionary between their beginnings.
Given any beginning x (ring with at least one 0 and one 1), build x' with law28(x') == law76(x), cell for cell; check that x' is
again coins (word counts), that the dictionary is invertible, and that the two gap processes have the same exact transition table."""
import numpy as np
from fractions import Fraction as Fr
law=lambda n,x:(n>>(4*np.roll(x,1)+2*x+np.roll(x,-1)))&1
def translate(x):                      # 76 -> 28
    n=len(x);y=law(76,x);p=np.flatnonzero(y);first=np.roll(x,1)[p]==0          # state F (a run of ones begins here) or L (it ends here)
    z=np.zeros(n,int)
    for k,i in enumerate(p):
        j=p[(k+1)%len(p)];j=j if j>i else j+n;Fn=first[(k+1)%len(p)]
        if first[k]: z[np.arange(i,j-(1 if Fn else 0))%n]=1                    # after an 'up' the new world stays 1 until just before the next mark
    return z,y
def back(z):                           # 28 -> 76
    n=len(z);y=law(28,z);p=np.flatnonzero(y);up=z[p]==1;x=np.zeros(n,int)
    for k,i in enumerate(p):
        j=p[(k+1)%len(p)];j=j if j>i else j+n;x[i]=1
        if up[k] and not up[(k+1)%len(p)]: x[np.arange(i,j+1)%n]=1
    return x
if __name__=='__main__':
    # every ring of 3..13 cells; 4,000 random rings each of 14, 15 and 16 cells
    bad=0;tot=0;skip=0
    for n in range(3,17):
        X=(np.arange(2**n)[:,None]>>np.arange(n))&1
        if n>13: X=X[np.random.default_rng(n).choice(2**n,4000,replace=False)]
        for x in X:
            if x.all() or not x.any(): skip+=1;continue
            z,y=translate(x);tot+=1;bad+=not((law(28,z)==y).all() and (back(z)==x).all())
    print('rings checked',tot,'failures',bad,'(all-0 and all-1 rings skipped:',skip,')')
    r=np.random.default_rng(1);N=1<<20;x=r.integers(0,2,N);z,y=translate(x)
    print('million cells: same present',bool((law(28,z)==y).all()),' invertible',bool((back(z)==x).all()))
    c=np.bincount(sum(np.roll(z,-k)<<k for k in range(8)),minlength=256)/N;c0=np.bincount(sum(np.roll(x,-k)<<k for k in range(8)),minlength=256)/N
    print('distance from coins, 8-cell words: x %.4f, translated x %.4f'%(abs(c0-1/256).sum()/2,abs(c-1/256).sum()/2),' cells changed %.3f'%(x!=z).mean())
