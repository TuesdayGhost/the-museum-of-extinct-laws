from lib import *; import time
t=time.time(); init=coins(1<<15,11)
res={}
for i in range(1,13):
    k='I-%02d'%i; n=S[k]['notes']; sp=run(pack(S[k]['cells']),[(0,0)])[0]
    ps=[];ds=[]
    c=[(l,r) for r in (1,2,3) for l in range(256)]
    for l,r in c:
        ds.append(run(init,[(l,r),(n['living_law'],n['living_law_age'])])[0])
    ds=np.array(ds); sc=score(sp,ds); res[k]=sc
    o=np.argsort(-sc); p=np.exp(sc-sc.max());p/=p.sum()
    print(k,n['living_law'],n['living_law_age'],[(c[j],round(sc[j]-sc[o[0]],2),round(p[j],3)) for j in o[:14]],round(time.time()-t))
np.save(D+'s1.npy',np.array([res[k] for k in res]))
