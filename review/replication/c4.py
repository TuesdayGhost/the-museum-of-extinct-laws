# C4 exhaustive for t<=8 (2^17 inputs), planted+random for larger t; law 120: best single-cell / any shift agreement
import numpy as np
rng=np.random.default_rng(5)
def step(x,n): return ((n>>(4*np.roll(x,1,-1)+2*x+np.roll(x,-1,-1)))&1).astype(np.uint8)
def cone(X,n,t):
    for _ in range(t): X=((n>>(4*X[:,:-2]+2*X[:,1:-1]+X[:,2:]))&1).astype(np.uint8)
    return X[:,0]
for t in [1,2,4,8,3,5,6,7]:
    w=2*t+1; X=((np.arange(1<<w)[:,None]>>np.arange(w-1,-1,-1))&1).astype(np.uint8)
    y=cone(X,180,t); odd=X[:,1::2].all(1); pred=X[:,0]^(odd&(X[:,-1]==0))
    y2=cone(X,120,t); ag=[max((y2==X[:,j]).mean(),(y2!=X[:,j]).mean()) for j in range(w)]
    print(f"t={t}: law180 formula violations {(y!=pred).sum()} of {1<<w}; P180(x_t!=shift)={(y!=X[:,0]).mean():.5f} (2^-(t+1)={2.**-(t+1):.5f}); law120 best single-cell agreement {max(ag):.4f} at offset {int(np.argmax(ag))-t}")
for t in [16,32,64,128,256]:
    w=2*t+1; X=rng.integers(0,2,(20000,w),dtype=np.uint8); X[:10000,1::2]=1; X[10000:15000,1::2]=1; X[np.arange(10000,15000),1+2*rng.integers(0,t,5000)]=0
    y=cone(X,180,t); pred=X[:,0]^(X[:,1::2].all(1)&(X[:,-1]==0)); print(f"t={t}: violations {(y!=pred).sum()} of 20000 (half planted all-ones, quarter planted single-zero)")
# who else has shift/identity-like returns at t=2^k ?
N=1<<16; x=rng.integers(0,2,N,dtype=np.uint8); res={}
from numpy.fft import rfft,irfft
for n in range(256):
    y=x.copy(); out=[]
    for t in range(1,257):
        y=step(y,n)
        if t in (64,128,256,100,200):
            c=irfft(rfft(2.*y-1-(2*y.astype(float)-1).mean())*np.conj(rfft(2.*x-1)),N)/N; out.append(abs(c).max())
    if out[0]>.9 and out[2]>.9 and out[4]>.9: res[n]=[round(float(v),2) for v in out]
print("laws whose state at t=64,(100),128,(200),256 is >0.9 correlated with a shift of creation:");print(res)
