# is each leading class really one class? 134M cells per member, 10-word and gapped-word check
from ref1 import *
import glob
A=coins(1<<21,901)
def chk(name,mem,live):
    F=[];FF=[]
    for m in mem:
        B=coins(1<<21,int(np.random.default_rng(abs(hash(str(m)))%2**32).integers(2**62)))
        F.append(run(B,[*m,live])[0])
    F=np.array(F);la=logc(F); f0=F[0].astype(float)
    print(name,'G vs first member (null~512, inflated for correlated words):',[(tuple(x[0] for x in m),m[0][1],round(float(((f0-F[j])*(la[0]-la[j])).sum()/2))) for j,m in enumerate(mem)][1:],flush=True)
r={}
for g in glob.glob(D+'r1_*.json'): r.update(json.load(open(g)))
for k in ('I-01','I-04','I-05','I-10','I-12'):
    n=S[k]['notes'];chk(k,[[m] for m in r[k][0][0]],(n['living_law'],n['living_law_age']))
for i in (2,3,5,6):
    k='II-%02d'%i;x=json.load(open(D+'r2_%s.json'%k)); chk(k,x[0][0][:14],(S[k]['notes']['living_law'],1))
