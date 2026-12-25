from lib import *; import time
t=time.time(); init=coins(1<<15,77)
ex=list(range(0,66,1)); 
H=[None]+list(range(256))
import collections
done={}
for i in range(1,9):
    k='III-%02d'%i;n=S[k]['notes'];ll,A=n['living_law'],n['living_law_age']
    # checkpoints: 0 and steps bringing the total age to a multiple of 8, plus few
    E_=sorted(set([0,1,2]+[j for j in range(0,66) if (A+j)%16==0]))
    if ll==184:E_=[0]
    sp=run(pack(S[k]['cells']),[(ll,0)],E_)
    ds=np.array([run(init,[(0 if h is None else h,0 if h is None else 2),(ll,A)],E_) for h in H])
    np.savez(D+'s3_%s.npz'%k,ds=ds,sp=sp,ex=E_)
    print(k,ll,A,round(time.time()-t))
    for e,j in enumerate(E_):
        sc=score(sp[e],ds[:,e]); q=sc-sc[0]; o=np.argsort(-sc); p=np.exp(sc-sc.max());p/=p.sum()
        # expected LLR vs none
        f=ds[:,e].astype(float); 
        exp_=np.array([score(4096*g/g.sum(),g)-score(4096*g/g.sum(),f[0]) for g in f])
        print('  +%d'%j,'detectable laws(>5 nats):',int((exp_>5).sum()),'none rank',int((sc>sc[0]).sum()),'p0 %.3g'%p[0],[(H[x],round(float(q[x]),1),round(float(exp_[x]),1)) for x in o[:7]])
