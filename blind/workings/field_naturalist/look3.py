from lib import *
ex=list(range(0,70))
for i in range(1,9):
    k='III-%02d'%i;n=S[k]['notes'];a=pack(S[k]['cells']);c=run(a,[(n['living_law'],0)],ex).astype(float)
    print(k,n['living_law'],n['living_law_age'],'ones',S[k]['cells'].count('1')/4096)
    for w in (4,6,8):
        m=c.reshape(70,1024>>w,1<<w).sum(1); e=4096/2**w
        x=((m-e)**2/e).sum(1); # word chi2 w/ overlaps; standardise by diff
        m2=c.reshape(70,2048>>w,1<<(w-1)).sum(1); x2=((m2-2*e)**2/(2*e)).sum(1)
        z=((x-x2)-2**(w-1))/np.sqrt(2**w)
        print(' w',w,[(ex[j],round(z[j],1)) for j in np.argsort(-z)[:6]])
