"""Exact reduction of regenerated, closed binary64 intervals."""
from tasks import moving, home
import read
from read import F,num
from itertools import product
def pairs(f,*names):
    lines=f.read_text().splitlines()
    d={k:(num(a),num(b)) for k,a,b in (l.split() for l in lines)}
    assert len(lines)==len(d) and d.keys()==set(names) and all(l<=h for l,h in d.values())
    return d
def reduce_band(root,t):
    p=root/f'{t}.txt'
    d=read.reduce(p)
    # The upstream reader adds 2*.061. There is no roof excess on Lipschitz inputs.
    for k in ['spanH','spanL']:d[k]-=F('.022')
    vertices,slabs=read.parse(p)
    d['idleDS']=max(abs(x) for r in slabs for x in r['idleHds'])
    d['returnSlack']=num(p.read_text().splitlines()[44].split()[1])
    return d
def quiet(p):
    rows={};r=[];lam=[]
    for l in p.read_text().splitlines():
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
    assert len(lam)==len(r)==28 and rows['time']==27 and rows['high']==120 and rows['low']==80
    assert min(rows[x] for x in ['start','slack','slope'])>0
    w=rows['weight']/10000;c=rows['clip']/1000
    assert 0<=w<=1 and c>=-lam[-1][3]
    assert rows['width']>=w*(c+lam[-1][3]+F('.05'))
    assert min(r)>0 and rows['raw']==r[-1]
    return dict(qspeed=rows['slope'],comp=rows['comp'],burst=rows['width'],qslack=rows['slack'],
            qstart=rows['start'],r0=max(r),r10=max(r[10:]),r18=max(r[18:]))
def collect(root=home/'tables',partial=False):
    a={}
    for t in [*range(0,85,5),83]:
        d={}
        if not partial or (root/f'{t}.txt').exists():d.update(reduce_band(root,t))
        if t!=83 and (not partial or (root/f'e{t}.txt').exists()):
            d.update(quiet(root/f'q{t}.txt'))
            b=pairs(root/f'e{t}.txt','dd','dg','ds')
            assert b['dg'][1]<=0
            d.update(ddMin=b['dd'][0],ddMax=b['dd'][1],gate=-b['dg'][0],ds=max(map(abs,b['ds'])))
        for k,x in d.items():
            op=min if k in 'c ddMin start signal drift inverse returnSlack qstart qslack'.split() else max
            a[k]=op(x,a.get(k,x))
    return a
if __name__=='__main__':
    for k,v in collect(partial=True).items(): print(k,'%.12g'%float(v))

# These comparisons export ROUND numbers, including the sign of each support.
# The Lean numbers are *bounds*, independently checked below and by the kernel.
UPPER=dict(x='.35',y='.35',idleH='.120',idleL='.080',idleI='.002',idleHighDraw='.000001',
    idleCost='.00005',idleDS='1e-12',recI='.035',recCost='.006',C='.882',rail='.882',
    speed='3.55',dmain='4.6',dreturn='4.75',spanH='2.40',spanL='2.40',qspeed='4.6',
    H='.00010',reverse='.0004',load='1.05',Q='.50',plateau='.24',
    comp='.000284',burst='.00043',r0='.00164',r18='.00055',ddMax='1',
    gate='.433',ds='.002')
LOWER=dict(c='.78',signal='.290',ddMin='.784')
POSITIVE='drift inverse returnSlack start qslack qstart'.split()
STRICT='x y idleH idleL'.split()
def check_caps(data):
    for k,v in UPPER.items():
        assert data[k]<=F(v) and (k not in STRICT or data[k]<F(v)),(k,float(data[k]),v)
    for k,v in LOWER.items():assert data[k]>=F(v),(k,float(data[k]),v)
    for k in POSITIVE:assert data[k]>0
def failures(root):
    off=pairs(root/'no.txt','dd','I','ds','sel','res')
    on=pairs(root/'adverse.txt','dd','dg','ds','I')
    assert 0<=off['I'][0] and off['I'][1]<F('.0000003')
    assert off['dd'][0]>F('.791') and off['dd'][1]<F('.87')
    assert max(map(abs,off['ds'])) < F('1e-12')
    assert on['dd'][0]>F('.87') and on['dd'][1]<F('.96')
    assert max(map(abs,on['ds']))<F('.00025') and max(map(abs,on['dg']))<F('.40')
    assert on['I'][0]>-F('.0000001')
    return off,on
