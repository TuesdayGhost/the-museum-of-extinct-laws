from lib import *; import sys,time
# all ordered pairs, 512k cells, first pass; reuse of the living law table
init=coins(1<<13,5); t=time.time()
k=sys.argv[1]; n=S[k]['notes']; sp=run(pack(S[k]['cells']),[(0,0)])[0]
def st(law,a):
    b=np.empty_like(a); L.ca_step(int(law),P(a),P(b),len(a)); return b
sc=np.zeros((256,256))
for a in range(256):
    x=st(a,init); C=np.zeros((256,1024),np.uint32)
    for b in range(256):
        y=st(n['living_law'],st(b,x)); L.ca_count(P(y),len(y),P(C[b]))
    sc[a]=score(sp,C)
np.save(D+'s2a_%s.npy'%k,sc)
o=np.argsort(-sc.ravel()); p=np.exp(sc.ravel()-sc.max());p/=p.sum()
print(k,round(time.time()-t),'eff',round(1/(p**2).sum(),1),'n within 5:',(sc>sc.max()-5).sum(),[(int(j//256),int(j%256),round(float(p[j]),4)) for j in o[:12]],flush=True)
