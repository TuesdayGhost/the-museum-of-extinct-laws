"""ROBUSTNESS: does the story depend on the coin-flip creation?  Exact (weighted enumeration, no sampling).
Creations: fair coin; biased coin p=1/4, 3/8; Markov chain with sticky cells (stay prob 3/4)."""
import numpy as np, collections, sys, json
SURJ=[15,30,45,51,60,75,85,86,89,90,101,102,105,106,120,135,149,150,153,154,165,166,169,170,180,195,204,210,225,240]
def weights(W,kind):
    x=np.arange(1<<W); b=[(x>>i)&1 for i in range(W)]
    if kind[0]=='bern':
        w=np.ones(1<<W)
        for c in b: w=w*np.where(c==1,kind[1],1-kind[1])
        return w
    w=np.full(1<<W,.5)
    for i in range(1,W): w=w*np.where(b[i]==b[i-1],kind[1],1-kind[1])
    return w
def push(rule,W):
    x=np.arange(1<<W); y=np.zeros_like(x)
    for i in range(W-2): y|=((rule>>(4*(x>>i&1)+2*(x>>(i+1)&1)+(x>>(i+2)&1)))&1)<<i
    return y
m=8; P={(r,W):None for r in range(256) for W in ()}
def dist(h,kind,m=m):
    W=m+2*len(h); d=weights(W,kind)
    for r in h: d=np.bincount(push(r,W),weights=d,minlength=1<<(W-2)); W-=2
    return d
if __name__=='__main__':
    out={}
    for kind in [('bern',.5),('bern',.25),('bern',.375),('markov',.75)]:
        base=dist([],kind)
        one=[dist([a],kind) for a in range(256)]; key=[tuple(np.round(o,13)) for o in one]
        classes=len(set(key)); size=collections.Counter(key)
        same=[a for a in range(256) if np.abs(one[a]-base).sum()<1e-12]
        H=lambda d:-(d[d>0]*np.log2(d[d>0])).sum()
        unique=sum(size[k]==1 for k in key)
        # phantoms restricted to random sample of (A1,A2) with living law random
        rng=np.random.default_rng(1); ph=tot=0; cache={}
        for B in rng.integers(0,256,12):
            single=collections.defaultdict(set)
            for C in range(256):
                for s in (1,2): single[tuple(np.round(dist([C]*s+[B],kind,6),12))].add(C)
            for _ in range(250):
                a,b=rng.integers(0,256,2); d=dist([a,b,B],kind,6)
                if d.max()>1-1e-9: continue
                tot+=1; c=single.get(tuple(np.round(d,12)),set()); ph+=bool(c) and not ({a,b}&c)
        out[str(kind)]=dict(classes=classes,unique=unique,traceless=same,phantom_rate=ph/tot,n=tot)
        print(kind,'distinct fossils',classes,'unique laws',unique,'traceless laws',len(same),same if len(same)<12 else '', 'phantom rate %.3f of %d'%(ph/tot,tot),flush=True)
    json.dump(out,open(sys.argv[1],'w'),indent=1)
