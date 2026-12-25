"""Unseals the truth (needs SEAL in the environment), verifies the commitment, scores the frozen answers.
'exact' = same laws; 'class' = provably identical present (nobody could do better than naming the class)."""
import json,hashlib,subprocess,os,sys
H=os.path.dirname(os.path.abspath(__file__));R=os.path.dirname(H)
raw=subprocess.run(['openssl','enc','-d','-aes-256-cbc','-pbkdf2','-in',H+'/truth.enc','-pass','env:SEAL'],capture_output=True,check=True).stdout
assert hashlib.sha256(raw).hexdigest()==open(H+'/COMMITMENT.txt').read().strip(),'commitment broken'
T=json.loads(raw)['truth'];json.dump(T,open(H+'/truth_unsealed.json','w'),indent=1);pub=json.load(open(H+'/specimens.json'))
def same(a,b,B,t):
    if t>3:B,t=204,0            # old living laws: equality at extinction is sufficient for equality now
    f=lambda h:' '.join(f'{x} {y}' for x,y in h+[[B,t]])
    return subprocess.run([R+'/engine/bin/same'],input=f(a)+' | '+f(b)+'\n',capture_output=True,text=True).stdout.strip()=='1'
out={}
for who in('ancestor_counter','field_naturalist'):
    A=json.load(open(f'{H}/answers_{who}.json'));rows=[]
    for k,h in T.items():
        truth,(B,t)=h[:-1],h[-1];a=A[k];best=[list(x) for x in a['best']];ex=best==truth;cl=ex or same(best,truth,B,t);alt=cl or any(same([list(x) for x in q],truth,B,t) for q in a.get('alternatives',[]))
        rows.append(dict(id=k,truth=truth,living=[B,t],best=best,exact=ex,cls=cl,listed=alt,conf=a['confidence'],verdict=a['verdict']))
    out[who]=rows
    for s in('I-','II-','III-'):
        q=[r for r in rows if r['id'].startswith(s)];print(who,s,'n',len(q),'exact',sum(r['exact'] for r in q),'class',sum(r['cls'] for r in q),'class or listed',sum(r['listed'] for r in q),'mean confidence %.2f'%(sum(r['conf'] for r in q)/len(q)))
    print('Brier %.3f'%(sum((r['conf']-r['cls'])**2 for r in rows)/len(rows)))
json.dump(out,open(R+'/data/blind_score.json','w'),indent=1)
for x,y in zip(*out.values()):print(x['id'],'truth',x['truth'],'B',x['living'],'| counter',x['best'],x['cls'],x['conf'],'| naturalist',y['best'],y['cls'],y['conf'])
