from lib import *; import sys,time
s1=np.load(D+'s1.npy'); c=[(l,r) for r in (1,2,3) for l in range(256)]
A=coins(1<<17,101); B=coins(1<<17,202)
def logc(f):
    f=f.astype(float)+0.02; pre=f.reshape(f.shape[:-1]+(2,512)).sum(-2); return np.log(f)-np.log(np.concatenate([pre,pre],-1))
def groups(FA,FB):
    """connected groups: G statistic between A-run of i and B-run of j vs null (dof~512)"""
    n=len(FA);la,lb=logc(FA),logc(FB);tot=FA[0].sum()
    # symmetric KL * N /2 *... G ~ chi2(512) for equal: N/2*J where J=sum (fa-fb)(la-lb)
    G=np.zeros((n,n))
    for i in range(n): G[i]=((FA[i].astype(float)-FB)*(la[i]-lb)).sum(-1)/2
    return G
def refine(name,cands,live,sp,quiet=False):
    FA=np.array([run(A,[*q,live])[0] for q in cands]);FB=np.array([run(B,[*q,live])[0] for q in cands])
    G=groups(FA,FB); G=np.maximum(G,G.T); nul=np.diag(G)
    lab=-np.ones(len(cands),int);g=0
    for i in range(len(cands)):
        if lab[i]<0: lab[(lab<0)&(G[i]<max(800,2*nul[i]))]=g;g+=1
    F=FA.astype(float)+FB
    # pool counts inside a group -> less simulation noise
    sg=np.array([score(sp,F[lab==h].sum(0)) for h in range(g)])
    sc=sg[lab]; return lab,sc,G,F
if __name__=='__main__':
    out={};t=time.time()
    for i in map(int,sys.argv[1:]):
        k='I-%02d'%i;n=S[k]['notes'];sp=run(pack(S[k]['cells']),[(0,0)])[0]
        s=s1[i-1];o=[j for j in np.argsort(-s) if s[j]>s.max()-9]
        lab,sc,G,F=refine(k,[[c[j]] for j in o],(n['living_law'],n['living_law_age']),sp)
        p=np.exp(sc-sc.max());p/=p.sum()
        gs=sorted(set(lab),key=lambda h:-p[lab==h].sum())
        f=F[[list(lab).index(gs[0])]][0]; f=f/f.sum()
        print(k,'living',n['living_law'],'nullG',np.diag(G).max().round())
        for h in gs[:14]: print('    P=%.3f'%p[lab==h].sum(),'LL-max %.2f'%(sc[lab==h][0]-sc.max()),[c[o[j]] for j in np.where(lab==h)[0]])
        out[k]=[([ [int(x) for x in c[o[j]]] for j in np.where(lab==h)[0]],float(p[lab==h].sum())) for h in gs]
        json.dump(out,open(D+'r1_%s.json'%'_'.join(sys.argv[1:]),'w'))
