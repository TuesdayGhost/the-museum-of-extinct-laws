import numpy as np, json, ctypes, os
D='/tmp/claude-0/s/095664296081/scratchpad/dig2/'
L=ctypes.CDLL(D+'sim.so')
S=json.load(open(D+'specimens.json'))
P=lambda a:a.ctypes.data_as(ctypes.c_void_p)
def coins(n,seed):
    L.ca_seed(ctypes.c_uint64(seed)); a=np.zeros(n,np.uint64); L.ca_rnd(P(a),n); return a
def run(init,seq,ex=(0,)):
    sq=np.array(seq,np.int32).ravel(); e=np.array(ex,np.int32); o=np.zeros((len(ex),1024),np.uint32)
    L.ca_run(P(init),len(init),P(sq),len(sq)//2,P(e),len(e),P(o)); return o
def pack(s):
    b=np.array([int(c) for c in s],np.uint8); return np.packbits(b,bitorder='little').view(np.uint64).copy()
def score(spec,cnt,k=10):
    """conditional word score: sum spec(w10)*log(f(w10)/f(w9)). cnt (...,1024)"""
    c=cnt.astype(float)+0.02
    pre=c.reshape(c.shape[:-1]+(2,512)).sum(-2)  # last cell = top bit
    lp=np.log(c)-np.log(np.concatenate([pre,pre],-1))
    return (spec*lp).sum(-1)
