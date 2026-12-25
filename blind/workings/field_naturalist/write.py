from ref1 import *
import glob
# goodness of fit: does the best history also reproduce the specimen, not merely beat rivals?
def gof(k,seq,big):
    F=run(big,seq)[0]; N=len(S[k]['cells'])//64
    s0=score(run(pack(S[k]['cells']),[(0,0)])[0],F); r=np.array([score(run(coins(N,5000+t),seq)[0],F) for t in range(200)])
    return float((s0-r.mean())/r.std())
big=coins(1<<16,31)
r={}
for g in glob.glob(D+'r1_*.json'): r.update(json.load(open(g)))
ans={}
def put(k,best,alts,conf,verdict,note):
    n=S[k]['notes'];z=gof(k,[*best,(n['living_law'],n['living_law_age'])],big)
    ans[k]=dict(best=best,alternatives=alts[:10],confidence=conf,verdict=verdict,note=note); print(k,best,conf,verdict,'gof z %.1f'%z,len(alts))
def spread(g,o,pref=()):
    """pick a varied list: distinct laws first"""
    seen={o[0]};a=[]
    for x in g:
        if x[0] not in seen and x!=o: seen.add(x[0]);a.append(x)
    a.sort(key=lambda x:(pref.index(x[0]) if x[0] in pref else 99))
    return a+[x for x in g if x!=o and x not in a]
def I(k,b,conf,v,note,extra=[],pref=()):
    g=r[k][0][0]; assert b in g,(k,b)
    put(k,[b],[[x] for x in extra]+[[x] for x in spread(g,b,pref)],conf,v,note)
U=(90,150,60,30,45,204,170,51,106,105)
I('I-01',[43,3],.99,'ambiguous','43 and 212 for 3 steps leave the same word statistics; every other history (including shorter reigns) is >6 nats worse.')
I('I-02',[90,1],.95,'undeterminable','Looks exactly like living law 62 acting on fair coins: any uniformity-preserving extinct law (about 30 laws, any reign) fits equally; 167/229 for 1 step are a ~3% outside chance.',pref=U)
I('I-03',[150,1],.98,'undeterminable','Looks exactly like living law 146 acting on fair coins: any uniformity-preserving extinct law, any reign, fits equally.',pref=U)
I('I-04',[76,1],.98,'ambiguous','Six laws (28, 50, 56, 70, 76, 98; 76 with any reign) give the same words after law 97.')
I('I-05',[187,1],.52,'ambiguous','Best class is 187/189/207/221/231/243; 242, 79 and 186 fit about equally well, as the living law 211 left few surviving words.',extra=[[242,2],[242,1],[79,1],[186,3]])
I('I-06',[60,1],.99,'undeterminable','Looks exactly like living law 118 acting on fair coins: any uniformity-preserving extinct law fits equally.',pref=U)
I('I-07',[141,3],.96,'identified','141 for 3 steps; the law is firm at ~99%, the reign (3 rather than 2) at ~97%, 197 is the only other law in reach.')
I('I-08',[93,3],.99,'identified','93 for 3 steps wins by >9 nats over a shorter reign and >10 over any other law.')
I('I-09',[90,1],.78,'undeterminable','Law 175 keeps so little that the uniformity-preserving laws (and also 10, 80, 175, 245) all fit; several dozen other laws are only ~1 nat worse.',pref=(150,60,30,45,204,175,80,170,51,106))
I('I-10',[38,1],.99,'ambiguous','38 and 100 for 1 step are indistinguishable; the rest are >6 nats worse.')
I('I-11',[177,3],.97,'identified','177 for 3 steps; 163 for 3 steps is the only serious rival (~2%).')
I('I-12',[68,1],.83,'ambiguous','A class of a dozen laws (12, 14, 24, 34, 46, 48, 66, 68, 112, 116) gives the same words; 140 for 3 steps fits equally well but is a single history.',extra=[[140,3],[196,3]])
def II(i,b,conf,v,note,pick=None):
    k='II-%02d'%i;x=json.load(open(D+'r2_%s.json'%k)); g=x[0][0]; assert b in g
    a=[h for h in g if h!=b]; 
    if len(a)>10: a=a[::max(1,len(a)//10)]
    if len(a)<10 and len(x)>1 and x[1][1]>.02: a+=x[1][0]
    put(k,b,a,conf,v,note)
P2=lambda a,b:[[a,1],[b,1]]
II(1,P2(204,97),.99,'ambiguous','Class of 72 pairs: one step of 97 or 134 (or a pair amounting to that) plus one partner that leaves uniformity intact, so one of the two laws is seen and the other leaves no trace.')
II(2,P2(142,159),.99,'identified','Only the four pairs {142 or 113} then {159 or 249} fit; they are relabellings of 0/1 in the unobserved worlds.')
II(3,P2(110,75),.99,'ambiguous','Eight pairs fit equally: first law one of 62/110/118/124 (or 131/137/145/193), second 75 (or 210).')
II(4,P2(10,238),.99,'ambiguous','32 pairs fit equally: first law 10/80/175/245, second one of 16 laws that differ only on neighbourhoods the first law never produces.')
II(5,P2(28,233),.94,'ambiguous','24 pairs fit equally (e.g. first law 28/50/56/70/76/98 or complements, then 105/233 or 150/151); 37 then 150 is the best outside chance (~4%).')
II(6,P2(132,245),.70,'ambiguous','132 then 245 leads; 132 then 175 (~16%) and 96 then 47 (~14%) are real alternatives.')
def III(i,b,a,c,v,note): put('III-%02d'%i,b,a,c,v,note)
III(1,[[233,2]],[],.995,'identified','An extinct law existed: 233 beats "none" by >600 nats and the runner-up (218) by 85.')
III(2,[[201,2]],[],.995,'identified','An extinct law existed: 201 beats "none" by >600 nats and the runner-up (151) by >300; one more step of 180 brings its fossil back as a shifted copy.')
III(5,[[127,2]],[],.995,'identified','An extinct law existed: 127 beats "none" by >1500 nats and the runner-up (126) by >200.')
al=lambda *l:[[[x,2]] for x in l]
III(3,[],al(60,102,153,195,154,166,204,170,51,45),.75,'undeterminable','No trace of an extinct law in six independent echoes; only the ~30 uniformity-preserving laws could hide here, and the death clock (64) mildly favours 60/102/153/195 among those while excluding 90/165.')
III(4,[],al(106,75,180,45,30,150,105,204,170,51),.80,'undeterminable','Running 150 to age 2048 returns the world to its state at the change of law: that state is indistinguishable from fair coins; 60/90/102/153/165/195 are excluded by the death clock.')
III(6,[],al(204,51,170,15,85,29,71,90,30,184),.80,'undeterminable','Density and words match law 184 acting on fair coins; only uniformity-preserving laws and a few density-1/2 laws (29, 71, 184, 226) could be hidden.')
III(7,[],al(106,150,105,45,120,30,180,204,170,51),.78,'undeterminable','At age 64 law 180 has returned a shifted copy of the state at the change of law and it looks like fair coins; 60/90/102/153/165/195 are excluded by the death clock.')
III(8,[],al(150,105,154,195,60,212,43,204,30,90),.78,'undeterminable','No deviation from fair coins; besides uniformity-preserving laws, a few weak ones (43, 212, 11, 121, 199) cannot be excluded after 31 steps of 106.')
ans={k:ans[k] for k in S}; assert len(ans)==26 and all(len(v['alternatives'])<=10 for v in ans.values())
json.dump(ans,open(D+'answers.json','w'),indent=1)
