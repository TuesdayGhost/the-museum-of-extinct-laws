# brute-force ancestor counts on 14-cell rings vs the ring transfer matrix (single ring with 1- and 2-step extinct reigns)
import subprocess,random,math,collections,os
import numpy as np
def st(L,x): return (L>>(4*np.roll(x,1,1)+2*x+np.roll(x,-1,1)))&1
N=14;X=((np.arange(1<<N)[:,None]>>np.arange(N))&1)
random.seed(3);os.makedirs('chk',exist_ok=True);bad=0;n=0
for tr in range(25):
  living=random.randrange(256);age=random.choice([1,2]);law=random.randrange(256)
  y=X
  for L in [law]*2+[living]*age:y=st(L,y)
  s=''.join(map(str,y[random.randrange(1<<N)]));open('chk/spec.txt','w').write(f"I-99 {living} {age} {s}\n")
  out=subprocess.run(['../lik','I'],cwd='chk',capture_output=True,text=True).stdout
  t=np.array(list(map(int,s)))
  for l in random.sample([l for l in out.split('\n') if l.startswith('I-99')],min(12,out.count('I-99 ')-1)):
    _,g,o,h=l.split();a,k=map(int,h.split('x'));y=X
    for L in [a]*k+[living]*age:y=st(L,y)
    c=int((y==t).all(1).sum());p=0 if g=='-inf' else 2**float(g);n+=1
    if abs(p-c/2**N)>1e-3*max(p,c/2**N): bad+=1;print(living,age,h,p*2**N,c)
print('checked',n,'bad',bad)
