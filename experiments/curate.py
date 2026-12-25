"""Applies the selection rule fixed in journal section 8 (+ post hoc category iv) to the hunt table; prints candidates."""
import pandas as pd,sys
h=pd.read_csv(sys.argv[1]).sort_values('id');h['f']=(h.a-h.am).abs();h['g']=(h.a-h.a0).abs();h['p']=h.tvm-h.tvfloor
def emit(cat,d):
    for r in d.itertuples():print(cat,r.id,r.Ab,r.As,r.Bb,r.Bs)
one=h.sort_values('f',ascending=False).head(24);emit(1,one)
two=h[(h.a>.005)&~h.id.isin(one.id)].sort_values('p',ascending=False).head(12);emit(2,two)
emit(3,h.sample(6,random_state=20261225))
four=h[(h.f>.05)&(h.g>.05)&~h.id.isin(one.id)&~h.id.isin(two.id)].sort_values('f',ascending=False);emit(4,four)
