import numpy as np
rng=np.random.default_rng(8);N=1<<22
def run(n,T,shift):
    x0=rng.integers(0,2,N,dtype=np.uint8);x=x0.copy();o={}
    for t in range(1,T+1):
        x=((n>>(4*np.roll(x,1)+2*x+np.roll(x,-1)))&1).astype(np.uint8)
        o[t]=(x!=np.roll(x0,t)).mean()
    return o
a=run(180,72,1);v=lambda t:(t&-t)
print("law180 mismatch with pure shift vs 2^-(2^v2(t)+1):");print("max |diff|",max(abs(a[t]-2.**-(v(t)+1)) for t in a),"max mismatch",max(a.values()))
print({t:round(a[t],4) for t in (1,2,3,4,5,6,7,12,20,24,33,50,63,71)})
b=run(120,72,1);print("law120:",{t:round(b[t],3) for t in (1,2,3,4,8,16,32,64)})
