"""Turns raw tables in data/ into data/summary.json and museum/data.js (the only file the museum reads)."""
import pandas as pd,numpy as np,json,os,re,glob
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__)));D=R+'/data/'
SURJ=[15,30,45,51,60,75,85,86,89,90,101,102,105,106,120,135,149,150,153,154,165,166,169,170,180,195,204,210,225,240]
out={'gentle':SURJ}
# --- census
d=pd.read_csv(D+'census.csv',dtype={'ph':str,'sh':str});w=lambda m,g:int(g.orb[m].sum())
g=d[(d.s==1)&(d.t==1)];As=g.A.isin(SURJ)
out['census']={f's{s}t{t}':dict(n=int(g.orb.sum()),traceless=w(g.TV==0,g),traceless_destroyers=w((g.TV==0)&~g.A.isin(SURJ),g),logical=w(g.newforb>0,g),whisper=w((g.TV>0)&(g.newforb==0),g)) for (s,t),g in d[d.s>0].groupby(['s','t'])}
# --- twins
tw={}
for p in sorted(glob.glob(D+'twins_s*.csv')):
    q=pd.read_csv(p);q['n']=q.groupby(['B','cls']).A.transform('count');W=q.wB.sum()
    tw[re.search(r's\dt\d',p.replace('_t','t')).group()]=dict(unique=round(q.wB[q.n==1].sum()/W,4),bits=round(8-(q.wB*np.log2(q.n)).sum()/W,3))
out['twins']=tw
log=open(D+'twins_log.txt').read();out['hairs']=[list(map(int,m)) for m in re.findall(r's=(\d) t=(\d) B=(\d+) laws (\d+) (\d+)',log)]
q=pd.read_csv(D+'twins_s2_t1.csv');q=q[(q.how=='measure')&~q.A.isin(SURJ)]
cc=d[(d.s==2)&(d.t==1)][['A','B','Hm']];q=q.merge(cc,on=['A','B']).sort_values('Hm',ascending=False)
out['twinEx']=[dict(A=int(r.A),C=int(r.cls),B=int(r.B),H=round(r.Hm,2)) for r in q.drop_duplicates('A').head(12).itertuples()]
# --- phantoms
t=open(D+'phantom.txt').read();num=lambda k:int(re.search(k+r'[^\d]*?(\d{3,})',t).group(1))
out['phantom']=dict(total=16777216,traceless=num(r'no extinct law\)'),mimicked=num('ONE law'),phantom=num(r'\(PHANTOM\)'),before=num('when A2 died:'),after=num('living law B:'),samefn=num('under another name:'),stat=num('statistics only:'))
e=pd.read_csv(D+'phantom_examples.csv');e=e[(e.samefn==0)&~e.A1.isin(SURJ)&~e.A2.isin(SURJ)&~e.C.isin(SURJ)].sort_values('H9',ascending=False).drop_duplicates('C').head(10)
out['phantomEx']=[[int(x) for x in r[1:6]]+[round(r[6],2)] for r in e.itertuples()]
# --- fates of fossils under the 88 living laws
v=pd.read_csv(D+'survey.csv');P=v.groupby(['B','t']).TV.mean().unstack();F=v.groupby('B').TV0.mean();fate={}
for B in P.index:
    p=P.loc[B];late=[t for t in p.index if t>=63];hi=p[[128,256,512,1024]].mean();mid=p[[96,192,384,768]].mean();last=p[late].max();fl=max(3*F[B],.004)
    if p.min()>.97*p[0]: k='kept'
    elif B==154: k='focus'                                # the class of 180: never leaves, see THEOREMS T4
    elif B in (60,90,105,150): k='tidal'
    elif p[1024]>p[64]+.005>p[8]+.02: k='grows'          # rises through even steps 8, 64, 1024
    elif p[1024]<fl: k='sunk' if B in SURJ else 'lost'
    else: k='altered'
    fate[int(B)]=[k,round(float(p[0]),3),round(float(p[16]),3),round(float(hi),3),round(float(mid),3)]
out['fate']=fate
c=pd.read_csv(D+'calendar.csv');out['calendar']={int(B):[round(float(x),4) for x in g.groupby('t').TV.mean()] for B,g in c.groupby('B')};out['calFloor']={int(B):round(float(x),4) for B,x in c.groupby('B').TV0.mean().items()}
# --- experiments added after the sceptic's report
lo=pd.read_csv(D+'legacy_order.csv');out['order']=dict(scatter=round(float(((lo.d_fossil-lo.d_fossil2).abs()>.05).mean()),4),by=[round(float(((lo.d_fossil-lo[f'd{m}']).abs()>.05).mean()),4) for m in range(1,7)])
lt=pd.read_csv(D+'lifetime.csv');out['life58']=[[int(k),int(g.t_event.median())] for k,g in lt[(lt.B==40)&(lt.A==58)&(lt.s<=10)].groupby('s')];lt=lt[(lt.B==40)&(lt.A==78)];out['life']=[[int(k),int(g.t_event.median()),round(2**(k+1)*0.693147,1)] for k,g in lt.groupby('s')]
dn=pd.read_csv(D+'density.csv');m=dn.groupby(['B','t'])[['TV_coin','TV_density']].mean();a=dn.groupby('t')[['TV_coin','TV_density']].mean();out['density']=dict(all=[round(float(x),3) for x in a.loc[1000]],**{str(B):[[round(float(x),3) for x in m.loc[(B,t)]] for t in(0,1000)] for B in(184,14,43,142)})
ps=pd.read_csv(D+'persist.csv');out['persist']={int(k):[int((g.e300>.05).sum()),int(((g.e300>.05)&(g.eT>.05)).sum()),len(g)] for k,g in ps.groupby('s')}
out['rockfit']=json.load(open(D+'rock_fit.json'))
# --- horizon, confound, rock, historian
h=pd.concat([pd.read_csv(D+f) for f in('horizon_all.csv','horizon_gentle.csv')]);out['horizon']={('all','gentle')[e]:[dict(d=int(k),median=round(x.bits.median(),3),mean=round(x.bits.mean(),3),dead=round(float((x.classes==1).mean()),3)) for k,x in g.groupby('depth')] for e,g in h.groupby('ens')}
c=pd.read_csv(D+'confound.csv');c=c[c.surjOnly==0].groupby('d')[['known','unknown']].mean().round(3);out['confound']=c.values.tolist()
out['rock']={}
for f in('pool16','pool8','pool4'):
    r=pd.read_csv(D+f'rock_{f}.csv');r=r[r.H>.5];out['rock'][f]=[[int(k)]+[round(float(x)) for x in g.cells.quantile([.25,.5,.75])] for k,g in r.groupby('K')]
out['historian']={s:[[int(N),round(g.correct_class.mean(),3),round(g.refuted.mean(),1)] for N,g in pd.read_csv(D+f'historian_{s}.csv').groupby('N')] for s in('s1','s2')}
l=pd.read_csv(D+'legacy.csv');out['legacy']=dict(pairs=len(l),rnd=round(float(((l.dA-l.dR).abs()>.05).mean()),4),bern=round(float(((l.dA-l.dBern).abs()>.05).mean()),4),markov=round(float(((l.dA-l.dMark).abs()>.05).mean()),4))
out['creation']=json.load(open(D+'creation.json'))
H=pd.read_csv(D+'hunt2d.csv');out['hunt']=dict(n=len(H),functional=int(((H.a-H.am).abs()>.05).sum()),both=int((((H.a-H.am).abs()>.05)&((H.a-H.a0).abs()>.05)).sum()))
out['blank']=json.load(open(D+'blank_stone.json'))
if os.path.exists(D+'blind_score.json'): out['blind']=json.load(open(D+'blind_score.json'))
json.dump(out,open(D+'summary.json','w'),indent=1)
# --- specimens for the gallery (rule: journal section 8; category 4 is post hoc)
J=json.load(open(D+'specimens2d.json'));keep=[];n={1:0,2:0,3:0,4:0};cap={1:8,2:7,3:6,4:6}
for j in J:
    r=np.array(j['rep']);fok=int((np.abs(r[:,0]-r[:,2])>.05).sum());gok=int((np.abs(r[:,0]-r[:,1])>.05).sum());k=j['cat']
    if k==1 and fok<6 or k==4 and min(fok,gok)<6 or n[k]>=cap[k]: continue
    n[k]+=1;keep.append(dict(cat=k,id=j['id'],A=j['A'],B=j['B'],fok=fok,gok=gok,act=[round(x,3) for x in r.mean(0)],ext=j['ext'],end=j['end'],ctl=j['ctl']))
out['specimens']=keep
open(R+'/museum/data.js','w').write('window.MUSEUM_DATA='+json.dumps(out,separators=(',',':'))+';\n')
print('specimens',n,'fates',pd.Series([v[0] for v in fate.values()]).value_counts().to_dict());print({k:out[k] for k in('phantom','legacy','hunt','hairs','twinEx','phantomEx')})
