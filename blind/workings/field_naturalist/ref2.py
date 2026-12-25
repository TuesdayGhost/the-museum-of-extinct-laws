from ref1 import *
out={}
for i in map(int,sys.argv[1:]):
    k='II-%02d'%i;n=S[k]['notes'];sp=run(pack(S[k]['cells']),[(0,0)])[0]
    s=np.load(D+'s2a_%s.npy'%k).ravel(); o=[int(j) for j in np.argsort(-s) if s[j]>s.max()-8][:350]
    c=[(j//256,j%256) for j in o]
    lab,sc,G,F=refine(k,[[(a,1),(b,1)] for a,b in c],(n['living_law'],1),sp)
    p=np.exp(sc-sc.max());p/=p.sum(); gs=sorted(set(lab),key=lambda h:-p[lab==h].sum())
    print(k,'living',n['living_law'],'cands',len(o),'nullG',np.diag(G).max().round())
    for h in gs[:10]: print('    P=%.3f'%p[lab==h].sum(),'LL-max %.2f'%(sc[lab==h][0]-sc.max()),(lab==h).sum(),[c[j] for j in np.where(lab==h)[0]][:36])
    json.dump([([[[c[j][0],1],[c[j][1],1]] for j in np.where(lab==h)[0]],float(p[lab==h].sum())) for h in gs],open(D+'r2_%s.json'%k,'w'))
