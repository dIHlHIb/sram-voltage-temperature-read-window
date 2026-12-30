"""All dyadic endpoints, projected normal speeds and port reductions are exact."""
from fractions import Fraction as F
from pathlib import Path
from itertools import product
import math
N=[(8,0),(0,8),(-8,0),(0,-8)]+[(a*i,b*(8-i)) for i in range(1,8) for a,b in product((1,-1),repeat=2)]
def num(s):
    # Require an exact finite binary64 spelling, including zero and subnormals.
    x = float.fromhex(s)
    a, e = s.split('p')
    whole, _, frac = a.partition('.')
    q = F(int(whole+frac,16)) * F(2)**(int(e)-4*len(frac))
    assert math.isfinite(x) and q == F(x)
    return q
def unit(x):return F(int(x),2**26)
def take(f,l,k):
    a,*z=l.split()
    assert a==k
    return list(map(f,z))
def parse(file):
    src=iter(file.read_text().splitlines())
    vertex=[take(unit,next(src),'vertex') for _ in range(21)]
    off=[take(unit,next(src),'off') for _ in range(23)]
    for v in vertex+off:
        assert len(v)==32 and min(v)>=0
    for a,b in zip(off,off[1:]):
        assert all(x>=y for x,y in zip(a,b))
    a,b=take(num,next(src),'return')
    assert 0<a==b
    ds=[]
    for l in src:
        key,a,b=l.split()
        if key=='slab':
            v=950+5*len(ds)
            assert [int(a),int(b)]==[v,v+5]
            ds.append({})
        else:
            assert key not in ds[-1] and num(a)<=num(b)
            ds[-1][key]=num(a),num(b)
    assert len(ds)==20
    for k in ['weight','comp']:del ds[-1][k]
    keys=set('x y drift start inverse Hprime Lprime hprime lprime signal load'.split())
    for k in 'HL':
        keys.update(k+i for i in ['near','I','Q','P'])
        keys.update(s+k+i for s in ('idle','rec') for i in ['V','I','dd','ds'])
    for d in ds:
        assert d.keys()==keys
        for k in ['drift','start','inverse','signal','load','Hnear','Lnear']:
            assert d[k][0]==d[k][1]
        for k in ['idleH','recH']:
            assert d[k+'dd'][0]>max(map(abs,d[k+'ds']))
    return vertex,ds

def quiet(path):
    rows={};r=[];lam=[]
    for l in path.read_text().splitlines():
        k,*u=l.split()
        if k=='face':
            f=list(map(num,u))
            assert len(f)==32 and min(f)>=0 and (not lam or all(a>=b for a,b in zip(lam[-1],f)))
            lam.append(f)
        elif k=='stage':
            a,b=map(num,u)
            assert a==b
            r.append(a)
        else:
            lo,hi=map(num,u)
            assert k not in rows and lo<=hi and (k=='width' or lo==hi)
            rows[k]=hi
    assert rows.keys()==set('slope high low time start raw comp clip weight width slack'.split())
    assert len(lam)==len(r)==28 and rows['time']==27 and rows['high']==100 and rows['low']==70
    assert min(rows[x] for x in ['start','slack','slope'])>0
    w=rows['weight']/10000;c=rows['clip']/1000
    assert 0<=w<=1 and c>=-lam[-1][3]
    assert rows['width']>=w*(c+lam[-1][3]+F('.064'))
    assert min(r)>0 and rows['raw']==r[-1]
    return dict(qspeed=rows['slope'],comp=rows['comp'],burst=rows['width'],
        **{'r'+str(j):max(r[j:]) for j in [0,10,15,18,20,21,22,23,24,25,26,27]})

def reduce(path):
    vertex,ds=parse(path)
    def lo(k):return min(d[k][0] for d in ds)
    def hi(k):return max(d[k][1] for d in ds)
    def rad(k):return max(hi(k),-lo(k))
    def width(k):return hi(k)-lo(k)
    out={k:lo(k) for k in ['signal','start','drift','inverse']}
    assert min(out.values())>0
    out.update(x=rad('x'),y=rad('y'),H=hi('HI'),load=hi('load'),
       reverse=max(0,-lo('Hnear'),-lo('Lnear')),HQ=hi('HP')-lo('HQ'),
       Q=max(width('HQ'),width('LQ')),plateau=max(width('HP'),width('LP')))
    for s in ('idle','rec'):
        keys=[s+x for x in 'HL']
        assert min(lo(k+'I') for k in keys)>=0
        out[s+'I']=max(hi(k+'I') for k in keys)
        out[s+'HighDraw']=hi(s+'HI')
        for k in keys:
            assert lo(k+'V')<=0<=hi(k+'V')
            out[k]=rad(k+'V')
        out[s+'Cost']=2*max(rad(k+'V')*rad(k+'ds') for k in keys)
    tags=[s+x for s in ['rec','idle'] for x in 'HL']
    out['c']=min(lo(k+'dd') for k in tags)
    out['C']=max(hi(k+'dd') for k in tags)
    out['rail']=max(hi(k+'dd')+(rad(k+'ds') if k.endswith('H') else 0) for k in tags)
    out['dmain']=max(rad('Hprime'),rad('Lprime'))
    out['dreturn']=max(rad('hprime'),rad('lprime'))
    out['speed']=max(abs((a*h+b*u)/8+200*(y-x))
       for d,v,w in zip(ds,vertex[:-1],vertex[1:])
       for (a,b),x,y in zip(N,v,w) for h in d['Hprime'] for u in d['Lprime'])
    for i,k in enumerate('HL'):
        out['span'+k]=max(v[i] for v in vertex)+max(v[2+i] for v in vertex)+2*F('.061')
    return out
def summary(root=Path('data'),full=True):
    agg={}
    for t in range(0,85,5):
        for prefix,op in [('',reduce),('q',quiet)]:
            file=root/(prefix+str(t)+'.txt')
            if not file.exists() and not full: continue
            for k,v in op(file).items():
                best=min if k in ('signal','start','inverse','drift','c') else max
                agg[k]=best(agg.get(k,v),v)
    return agg
if __name__=='__main__':
    for k,v in summary(full=False).items(): print(k,'%.10g'%float(v))
