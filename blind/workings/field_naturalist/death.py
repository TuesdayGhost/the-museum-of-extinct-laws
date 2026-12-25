from lib import *
def evo(a,law,n):
    a=a.copy()
    for _ in range(n):
        b=np.empty_like(a); L.ca_step(int(law),P(a),P(b),len(a)); a=b
    return a
def death(a,law=60,T=4097):
    a=a.copy()
    for t in range(T):
        if not a.any(): return t
        b=np.empty_like(a); L.ca_step(law,P(a),P(b),len(a)); a=b
    return None
if __name__=='__main__':
    # lab calibration: time until rule 60 / 90 turns the world to all zeros
    for ll,A in ((90,31),(150,63),(180,64),(106,31),(184,32),(180,31)):
        for h in (None,60,102,153,90,165,150,105,30,45,106,154,180):
            print(ll,A,h,[4096-death(evo(evo(coins(64,1000+s),h or 0,2 if h is not None else 0),ll,A)) for s in range(12)])
    for i in range(1,9):
        k='III-%02d'%i; print(k,S[k]['notes']['living_law'],'steps before 4096 at which rule 60 kills it:',4096-death(pack(S[k]['cells'])))
    # does 180 return?
    def eqshift(a,b):
        x=np.unpackbits(a.view(np.uint8),bitorder='little');y=np.unpackbits(b.view(np.uint8),bitorder='little')
        return [s for s in range(-128,129) if (np.roll(x,s)==y).all()]
    r=coins(64,3)
    for ll in (180,106):
        print(ll,[(t,eqshift(r,evo(r,ll,t))) for t in (8,16,32,64,128,256)])
