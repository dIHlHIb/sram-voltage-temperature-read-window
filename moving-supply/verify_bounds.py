"""Independent exact endpoint arithmetic for all extremal suffixes."""
from read import F, num, summary, Path
from itertools import product
if not __debug__: raise RuntimeError("enable assertions")
def caps(d):
    assert d['signal']>=F('.3276') and d['c']>=F('.78')
    for k,v in dict(x='.345001',y='.345001',idleH='.1',idleL='.07',
      idleI='.0015',idleHighDraw='.000001',idleCost='.000035',recI='.026',recCost='.0038',
      C='.882',rail='.882',speed='7.3',dmain='4.51',dreturn='4.7',spanH='2.084',spanL='2.084',
      qspeed='4.5',H='.000027',reverse='.00029',load='1.014',Q='.492',HQ='.148',plateau='.224',
      comp='.0002533',burst='.000375',r0='.00123',r10='.00069',r20='.000486').items():
        assert d[k]<=F(v),(k,float(d[k]),v)
    assert max(d['x'],d['y'])<F('.345001')
    assert d['idleH']<F('.1') and d['idleL']<F('.07')
    assert 64*d['c']>=F('49.9') and 64*max(d['C'],d['rail'])<=F('56.5')
    b=F('.0015');s=F('.000315')
    assert b*max(d['speed'],d['dreturn'])<=F('.011') and s*max(d['speed'],d['dreturn'])<=F('.003')
    assert b*d['qspeed']<=F('.007') and s*d['qspeed']<=F('.0015')

def decay(x):
    a=F(1)
    for i in range(36,0,-1):a=1+x*a/i
    return 1/a

def minimum_text(x):
    from decimal import Decimal, ROUND_FLOOR, localcontext
    with localcontext() as ctx:
        ctx.prec, ctx.rounding = 10, ROUND_FLOOR
        return str(Decimal(x.numerator) / x.denominator)

def test(d,U=F('.000241'),W=F('.000231'),M=F('1.5')/1000):
    # All relevant costs piecewise affine in duration; also check the
    # extreme loads and every integer row count against the actual receipts.
    caps(d)
    s=F('.000315');tbreak=(F('.10')-M)/s
    assert M*max(d['speed'],d['dreturn'])<=F('.011')
    q=F('.1');r=F('.01')
    low={}
    def pay(k,a):
        low[k]=min(low.get(k,a),a)
        assert a>0,(k,float(a))
    for k,w,e in product(range(1,9),[F(0),F('.1')],[90,110]):
        idle=64-k;up=1+w
        c=e+64*d['c'];C=e+64*max(d['C'],d['rail'])
        cap=5 if k<=4 else 10
        base=q+idle*d['idleCost']
        charge=d['spanL']/2+F('.025')+d['dmain']*M/2
        load=charge+F('.16')*(d['spanH']+F('.05')+d['dmain']*M)
        motion=F('.005')+d['dmain']*s
        rev=r+k*up*d['reverse']
        src=cap-r-idle*up*d['idleI']-k*(up*d['load']+F('.66')*motion)
        net=(1-w)*d['signal']-motion/2-rev-F('.060')
        keep=F('.060')-r-up*(idle*d['comp']+k*d['H'])
        V=U if not w else W
        for t in [F(0),F('.1')/V]:
            pay('keeper'+str(w),F('.02')*c-base-idle*d['burst']-k*d['HQ']+
                keep*t-C*min(F('.1'),M+(1-10*M)*V*t))
        for t in [0,10,140,tbreak]:
            change=C*min(F('.1'),M+s*t)
            pay('sink',c*F('.08')-base-k*d['Q']-change+(F('.06')-rev)*t)
            if t<=10:pay('first10',c*F('.04')-base-k*d['Q']-change+(F('.06')-rev)*t)
            pay('source',c*F('.14')-base-k*(load+d['Q'])-change+src*t)
            pay('late',c*F('.04')-base-k*d['plateau']-charge-change+net*t)
            if t>=140:pay('early',net*t-base-k*d['plateau']-charge-change-C*F('.12'))
            pay('off',c*F('.01')-base-k*d['recCost']-change+
                (F('5.4')-r-up*(idle*d['idleI']+k*d['recI']))*t)
        pay('srcRate'+str(cap),src-C*s)
        assert min(keep,net,src,F('.06')-rev)>0
        low['speedCeiling'+str(w)]=min(low.get('speedCeiling'+str(w),1),
             100*keep/(C*q+base+idle*d['burst']+k*d['HQ']-c*F('.02')))
    for a,b,L,m,z,n in [('90','93.5','.4','.000014','.019','.102'),
                         ('93.5','101','.38','.000025','.023','.1024'),
                         ('101','110','.36','.00005','.028','.103')]:
        a,b,L,m,z,n=map(F,(a,b,L,m,z,n))
        assert (b+F('56.5'))*L<=60 and decay(28*L)<=m and decay(10*L)<=z
        assert q/(1-z)<=n
        assert decay(L*8)<=F('.057') and decay(L*18)<=F('.0016')
        assert F('.000204')*F('.057') + F('.00054')*F('.0016')<=F('.000744')*z
        for e in (a,b):
            c=e+F('49.9'); C=e+F('56.5')
            cost=F('.30')*F('166.5')*m+64*F('.000035')+n
            cost+=64*F('1.1')*(F('.000486')+F('.000744')*z)/L
            pay('restart',F('.003')*c-cost-C*max(F('.00154'),M/(1-z)))
            assert low['restart']>F('.00010')
    return low

def negative(root):
    r={k:(num(a),num(b)) for k,a,b in (l.split() for l in (root/'no.txt').read_text().splitlines())}
    assert len((root/'no.txt').read_text().splitlines())==len(r)==5 and all(a<=b for a,b in r.values())
    assert 0<r['I'][0]<=r['I'][1]<F('.0000003') and F('.791')<r['dd'][0]<=r['dd'][1]<F('.87')
    assert max(map(abs,r['ds']))<F('1e-12') and r['sel'][0]>-F('.000001') and r['sel'][1]<F('.000714')
    assert r['res'][1]-r['res'][0]+F('.000001')<F('.3174')
    assert F('110.82')+63*r['dd'][0]>F('160.6') and 90+64*r['dd'][1]<146
    assert 110+64*(r['dd'][0]+r['ds'][0])>F('160.6') and 110+64*r['dd'][1]<166
    L=F('.374')
    assert 60/L < F('160.6') and 166*F('.36')<60
    assert F('.3')*166*decay(18)+64*F('.0000003')/F('.36')<F('.001')
    exposure=F('.00094')*F('160.6')-64*F('.0000003')
    assert exposure>F('.001') and exposure/L*(1-decay(L*49))+F('.1')*(1-L/100000)>F('.498001')
    assert F('.073')*F('160.6')-F('.3174')>228*F('.050001')
    assert F('.00068')*146+F('.000181')+F('.000001')+64*F('.0000003')/F('.4')+44*decay(F('.4')*49)<F('.10')

def verify(root=Path('data')):
    d=summary(root);negative(root)
    for k,v in d.items():print(k,v)
    for k,v in test(d).items():print('exact replay',k,minimum_text(v))
    for change in [dict(U=F('.00027')),dict(M=F('.002')),dict(W=F('.00025'))]:
        try: test(d,**change)
        except AssertionError: continue
        raise AssertionError(change)
    for key,v in [('y','.351'),('speed','8'),('comp','.00026'),('signal','.32')]:
        try: caps(dict(d,**{key:F(v)}))
        except AssertionError: continue
        raise AssertionError(key)
    print('PASS exact aggregate inequalities and adverse mutations')
if __name__=='__main__':verify()
