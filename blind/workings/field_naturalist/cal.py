from lib import *; from ref1 import logc
import sys
rng=np.random.default_rng(4); c=[(l,r) for r in (1,2,3) for l in range(256)]
A=coins(1<<15,301);B=coins(1<<15,302); allp=[]
for i in map(int,sys.argv[1:]):
    n=S['I-%02d'%i]['notes'];lv=(n['living_law'],n['living_law_age'])
    FA=np.array([run(A,[q,lv])[0] for q in c]);FB=np.array([run(B,[q,lv])[0] for q in c])
    la,lb=logc(FA),logc(FB); fa,fb=FA.astype(float),FB.astype(float)
    lp=logc(fa+fb)
    G=(((fa*la).sum(1)[:,None]-fa@lb.T)+((fb*lb).sum(1)[None,:]-(fb@la.T).T))/2; G=np.maximum(G,G.T); nul=np.diag(G)
    lab=-np.ones(768,int);g=0
    for j in range(768):
        if lab[j]<0: lab[(lab<0)&(G[j]<np.maximum(800,1.5*nul[j]))]=g;g+=1
    pt=[];ok=0;N=300
    for t in range(N):
        j=rng.integers(768); w=run(rng.integers(0,2**64,4,dtype=np.uint64),[c[j],lv])[0]
        m=(w*1.0)@lp.T; p=np.exp(m-m.max());p/=p.sum(); q=np.bincount(lab,p,g); h=q.argmax(); allp.append((q[h],lab[j]==h))
        pt.append(q[h]); ok+=lab[j]==h
    print(i,lv,'classes',g,'mean claimed',round(np.mean(pt),3),'hit rate',ok/N,flush=True)
a=np.array(allp,float)
for lo,hi in ((0,.3),(.3,.5),(.5,.7),(.7,.9),(.9,.99),(.99,1.01)):
    m=(a[:,0]>=lo)&(a[:,0]<hi); print(lo,hi,m.sum(),a[m].mean(0) if m.any() else '')
