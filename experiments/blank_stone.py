"""Specimen III-08: invert the living law 106 (new = R xor (L and C)) 31 steps from the snapshot alone, using nothing sealed."""
import json,os,math,collections
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__)));x=[int(c) for c in json.load(open(R+'/blind/specimens.json'))['III-08']['cells']];n=len(x)
def pre(y):
    out=[]
    for a in(0,1):
        for b in(0,1):
            z=[a,b]
            for i in range(1,n): z.append(y[i]^(z[i-1]&z[i]))   # z[i+1] = y[i] ^ z[i-1] z[i]
            if z[n]==a and (y[0]^(z[n-1]&z[0]))==b: out.append(z[:n])
    return out
S=[x];branch=[]
for t in range(31): S=[p for y in S for p in pre(y)];branch.append(len(S))
print('ancestors at each step back',branch)
def dev(s,m=6):
    c=collections.Counter(tuple(s[(i+j)%n] for j in range(m)) for i in range(n));return sum(abs(c.get(tuple(int(b) for b in format(k,'06b')),0)/n-1/64) for k in range(64))/2
import random;q=random.Random(1);f=[dev([q.getrandbits(1) for _ in range(n)]) for _ in range(20)]
print('6-cell deviation: surface %.3f, 31 steps down %.3f, pure coins %.3f (max of 20: %.3f)'%(dev(x),dev(S[0]),sum(f)/20,max(f)))
json.dump(dict(surface=''.join(map(str,x)),below=''.join(map(str,S[0])),ancestors=len(S),devS=round(dev(x),3),devB=round(dev(S[0]),3),devC=round(sum(f)/20,3)),open(R+'/data/blank_stone.json','w'))
