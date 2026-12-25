import json,math
from collections import defaultdict
D=defaultdict(list);dead={}
for f in('I.txt','II.txt'):
  for l in open(f):
    if l[0]=='#':p=l.split();dead[p[1]]=(int(p[3]),int(p[5]));continue
    i,g,o,h=l.split()
    if g!='-inf':D[i].append((float(g),h))
def P(h):
  if 'x' in h:a,k=h.split('x');return [[int(a),int(k)]]
  return [[int(a),1] for a in h.split(',')]
pick={'I-01':'212x3','I-02':'204x1','I-03':'204x1','I-04':'76x1','I-05':'243x1','I-06':'204x1','I-07':'141x3','I-08':'93x3','I-09':'204x1','I-10':'100x1','I-11':'177x3','I-12':'68x1',
'II-01':'97,204','II-02':'142,249','II-03':'110,75','II-04':'80,110','II-05':'50,105','II-06':'222,175'}
A={}
for i,r in D.items():
  r.sort(reverse=True);b=r[0][0];Z=sum(2**(g-b) for g,_ in r);cl=[]
  for g,h in r:
    if cl and abs(cl[-1][0]-g)<1e-3:cl[-1][1].append(h)
    else:cl.append((g,[h]))
  c=next(c for c in cl if pick[i] in c[1]);post=len(c[1])*2**(c[0]-b)/Z;n=len(c[1]);uni=n>=90
  alt=[h for h in c[1] if h!=pick[i]]
  if uni:alt=[h for h in ('170x1','51x1','90x1','150x1','30x1','45x1','105x1') if h in c[1]]
  if post<.95:
    o=[h for g,hs in cl if hs is not c[1] and g>b-4.5 for h in hs[:4]];alt=alt[:4]+o[:6] if i!='I-05' else ['242x2','242x1','79x1','242x3','186x3','207x1','187x1','221x1','231x1','189x1']
  if i=='I-12':alt=['140x3','196x3','12x1','34x1','48x1','14x1','46x1','116x1','66x1','24x1']
  if i=='II-01':alt=['134,204','204,97','204,134','97,170','97,240','134,170','51,97','90,97','90,134','150,97']
  v='undeterminable' if uni else 'ambiguous' if n>2 or post<.95 else 'identified'
  t,d=dead[i]
  note=f"{d} of {t} histories have zero ancestors; best class holds {n} histories of exactly equal likelihood with joint posterior {post:.3f}"
  if uni:note+="; the snapshot looks like a law-free (surjective) past, so only 'a surjective law, or one invisible through the living law' can be said, and 204 is a placeholder"
  A[i]=dict(best=P(pick[i]),alternatives=[P(h) for h in alt[:10]],confidence=round(min(.98,post*.99),3),verdict=v,note=note+'.')
def s(i,best,alt,c,v,n):A[i]=dict(best=best,alternatives=alt,confidence=c,verdict=v,note=n)
T=lambda *l:[[[x,2]] for x in l]
s('III-01',[[233,2]],T(218,151,182),.98,'identified','Exact sliding-minimum transfer matrix through 32 steps of rule 184: 233 beats the runner-up 218 by 131 bits and "no extinct law" by 832 bits.')
s('III-02',[[201,2]],[],.98,'identified','Rule 180 run backwards 31 steps has exactly one ancestor on this ring; in it 201 beats "none" by 908 bits and every other non-surjective law is impossible.')
s('III-05',[[127,2]],T(63,119,200),.98,'identified','Unique 31-step ancestor under rule 180; 127 beats the runners-up (63, 119, 200) by 462 bits and "none" by 2289 bits.')
s('III-08',[[212,2]],T(43),.97,'identified','Unique 31-step ancestor under rule 106; 212 and 43 (212 fed the complemented coin state) tie exactly, 937 bits above "none".')
N=T(204,170,51,240,15,150,105,30,45,180)
s('III-03',[],N,.94,'undeterminable','Rule 90 at age 31 leaves 2^62 ancestors, but for all 226 non-surjective laws none of them is compatible; so no extinct law, or a surjective one, which would leave no statistical trace.')
s('III-04',[],N,.95,'undeterminable','Rule 150 has a unique 63-step ancestor here; it is impossible under all 226 non-surjective laws and also under 60, 90, 102, 153, 165, 195, so no extinct law or one of the 24 remaining surjective laws.')
s('III-07',[],N,.95,'undeterminable','Unique 64-step ancestor under rule 180; impossible under all 226 non-surjective laws and also under 60, 90, 102, 153, 165, 195, so no extinct law or one of the 24 remaining surjective laws.')
s('III-06',[],T(204,170,51,240,15,150,105,30,71,226),.94,'undeterminable','Through 32 steps of rule 184 all laws but 32 are impossible; the 30 surjective laws and 71 tie exactly with "none", and 226 is only 1.6 bits worse.')
assert len(A)==26
json.dump(A,open('answers.json','w'),indent=1)
for k,v in A.items():print(k,v['best'],v['confidence'],v['verdict'],len(v['alternatives']),v['alternatives'][:5],v['note'][:110])
