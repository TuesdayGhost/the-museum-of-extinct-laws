import sys,math
from collections import defaultdict
D=defaultdict(list)
for f in sys.argv[1:]:
  for l in open(f):
    if l[0]=='#':continue
    i,g,o,h=l.split();g=float(g)
    if math.isfinite(g):D[i].append((g,h))
for i,r in D.items():
  r.sort(reverse=True);b=r[0][0];Z=sum(2**(g-b) for g,_ in r);cl=[]
  for g,h in r:
    if cl and abs(cl[-1][0]-g)<1e-3:cl[-1][1].append(h)
    else:cl.append((g,[h]))
  print(i,'n',len(r),' | '.join(f"{g-b:.2f} p={len(h)*2**(g-b)/Z:.3f} [{len(h)}] {' '.join(h[:12])}" for g,h in cl[:5]))
