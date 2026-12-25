"""Creates the sealed specimens. Truth comes from the OS entropy pool, is encrypted at once with a passphrase that is not stored
in the repository, and is never printed. Only the snapshot, the field notes and a SHA-256 commitment reach the disk."""
import os,json,hashlib,subprocess,sys,random
R=random.SystemRandom(); SURJ=[15,30,45,60,75,86,89,90,101,102,105,106,120,135,149,150,153,154,165,166,169,180,195,210,225]
def step(x,r): n=len(x); return [r>>(4*x[i-1]+2*x[i]+x[(i+1)%n])&1 for i in range(n)]
def run(h,n):
    x=[R.getrandbits(1) for _ in range(n)]
    for r,t in h:
        for _ in range(t): x=step(x,r)
    return x
truth={};pub={}
def add(name,h,n,notes):
    truth[name]=h; pub[name]=dict(cells=''.join(map(str,run(h,n))),notes=notes)
def alive(f):
    while True:
        h,n=f(); x=run(h,n)
        if .02<sum(x)/n<.98: return h,n
for k in range(12):
    h,n=alive(lambda:([(R.randrange(256),R.randint(1,3)),(R.randrange(256),R.randint(1,2))],256))
    add(f'I-{k+1:02d}',h,n,dict(living_law=h[-1][0],living_law_age=h[-1][1],extinct_laws=1,extinct_reign='1, 2 or 3 steps'))
for k in range(6):
    h,n=alive(lambda:([(R.randrange(256),1),(R.randrange(256),1),(R.randrange(256),1)],1024))
    add(f'II-{k+1:02d}',h,n,dict(living_law=h[-1][0],living_law_age=1,extinct_laws=2,extinct_reign='1 step each'))
for k in range(8):
    B=R.choice([30,90,180,150,106,184]);t=R.choice([31,32,63,64]);kind=R.choice(['none','gentle','destroyer','destroyer'])
    h=[(B,t)] if kind=='none' else [((R.choice(SURJ) if kind=='gentle' else R.choice([a for a in range(1,255) if a not in SURJ+[51,85,170,204,240]])),2),(B,t)]
    if kind!='none' and not .02<sum(run(h,4096))/4096<.98: h=[(18,2),(B,t)]
    add(f'III-{k+1:02d}',h,4096,dict(living_law=B,living_law_age=t,extinct_laws='0 or 1 (possibly none ever existed)',extinct_reign='2 steps, if any'))
blob=json.dumps(truth); salt=os.urandom(16).hex(); blob=json.dumps(dict(salt=salt,truth=truth),sort_keys=True)
here=os.path.dirname(os.path.abspath(__file__))
json.dump(pub,open(here+'/specimens.json','w'),indent=1)
open(here+'/COMMITMENT.txt','w').write(hashlib.sha256(blob.encode()).hexdigest()+'\n')
subprocess.run(['openssl','enc','-aes-256-cbc','-pbkdf2','-salt','-out',here+'/truth.enc','-pass','env:SEAL'],input=blob.encode(),check=True)
print('sealed',len(pub))
