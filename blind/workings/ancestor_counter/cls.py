# same composite map up to input complement / translation? and print full membership of the top classes
import math
from collections import defaultdict
D=defaultdict(list)
for f in('I.txt','II.txt'):
  for l in open(f):
    if l[0]!='#':
      i,g,o,h=l.split()
      if g!='-inf':D[i].append((float(g),h))
for i,r in D.items():
  r.sort(reverse=True);b=r[0][0];k=[(round(g-b,2),h) for g,h in r if g>b-6]
  if len(k)<60 or i=='II-01' : print(i,k)
