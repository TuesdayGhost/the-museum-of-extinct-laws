from lib import *; from death import evo
import time
H=[None]+list(range(256))
init=coins(1<<15,99)
def summ(name,q,exp_):
    p=np.exp(q-q.max());p/=p.sum()
    o=np.argsort(-q)
    print(name,'none/(sum) with flat prior over none+256: P0 @50%% prior = %.3f'%(1/(1+np.exp(q[1:]).sum()/256)),'laws within 5 nats of none:',int((q[1:]>-5).sum()),'expected-undetectable(<5):',int((exp_[1:]<5).sum()))
    print('   ',[(H[x],round(float(q[x]),1),round(float(exp_[x]),1)) for x in o[:40]])
def ex_ll(ds):
    f=ds.astype(float);return np.array([score(4096*g/g.sum(),g)-score(4096*g/g.sum(),f[0]) for g in f])
post=np.array([run(init,[(0 if h is None else h,0 if h is None else 2)])[0] for h in H])
E0=ex_ll(post)
# lab: 150 returns after 2048
r=coins(64,8); print('150 returns at 2048 on 4096 ring:',(evo(r,150,2048)==r).all())
sp=run(evo(pack(S['III-04']['cells']),150,2048-63),[(0,0)])[0]; s=score(sp,post); summ('III-04 recovered',s-s[0],E0); print(' chi2-like counts of 0/1',sp[1::2].sum())
r=pack(S['III-07']['cells']); sp=run(r,[(0,0)])[0]; s=score(sp,post); summ('III-07 (64=shift)',s-s[0],E0)
for k,ll,A,n in (('III-02',180,31,1),('III-05',180,31,1)):
    sp=run(evo(pack(S[k]['cells']),180,1),[(0,0)])[0]; s=score(sp,post); summ(k,s-s[0],E0)
# 90: ages 32,64,...,1024 are two-cell echoes: six views
q=0;e=0;sp_=pack(S['III-03']['cells'])
d=np.array([run(init,[(0 if h is None else h,0 if h is None else 2),(90,32)])[0] for h in H]); E1=ex_ll(d)
for T in (32,64,128,256,512,1024):
    s=score(run(evo(sp_,90,T-31),[(0,0)])[0],d); q=q+s-s[0]; e=e+E1
summ('III-03 six echoes',q,e)
# 106 : all candidates, multiple times
sp_=pack(S['III-08']['cells'])
ex=[0,1,33,97,225]
d=np.array([run(init,[(0 if h is None else h,0 if h is None else 2),(106,31)],ex) for h in H]); sp=run(sp_,[(106,0)],ex)
for j,x in enumerate(ex):
    E1=ex_ll(d[:,j]); s=score(sp[j],d[:,j]); summ('III-08 +%d'%x,s-s[0],E1)
d=np.array([run(init,[(0 if h is None else h,0 if h is None else 2),(184,32)])[0] for h in H]); E1=ex_ll(d)
s=score(run(pack(S['III-06']['cells']),[(0,0)])[0],d); summ('III-06',s-s[0],E1)
