"""Is the cost of naming the oldest law exponential or a power of its depth K? Least squares on log(median cost), K >= 2."""
import os,json,numpy as np,pandas as pd
D=os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),'data','');out={}
for p in(4,8,16):
    r=pd.read_csv(D+f'rock_pool{p}.csv');r=r[r.H>.5];m=r.groupby('K').cells.median();m=m[(m.index>=2)&(m>0)];K=m.index.values.astype(float);y=np.log(m.values);res={}
    for n,x in(('exponential',K),('power',np.log(K))):
        c=np.polyfit(x,y,1);res[n]=dict(param=round(float(np.exp(c[0]) if n=='exponential' else c[0]),2),rms=round(float(np.sqrt(np.mean((np.polyval(c,x)-y)**2))),3))
    out[f'pool{p}']=dict(medians=[round(float(v),1) for v in m],ratios=[round(float(b/a),2) for a,b in zip(m.values,m.values[1:])],**res)
    print(p,out[f'pool{p}'])
json.dump(out,open(D+'rock_fit.json','w'),indent=1)
