"""Independent exact cross-check using actual extrema, loads and row counts.
The 42-term reciprocal Taylor sum here differs from the kernel proof."""
from receipts import *
def exp_bound(x):
    assert x>=0
    s=F(1)
    for i in range(42,0,-1):s=1+x*s/i
    return 1/s
def minimum_text(x):
    from decimal import Decimal, ROUND_FLOOR, localcontext
    with localcontext() as ctx:
        ctx.prec, ctx.rounding = 8, ROUND_FLOOR
        return str(Decimal(x.numerator) / x.denominator)

def checks(d, swing=F('.0255'),slew=F('.002'),w=F('.007')):
    check_caps(d)
    slack={}
    def test(key,v):
        assert v>0,(key,float(v))
        slack[key]=min(slack.get(key,v),v)
    for k,e in product(range(1,9),[90,110]):
        idle=64-k
        c=e+64*min(F('.820'),d['c'])
        C=e+64*max(F('.820'),d['C'],d['rail'])
        A=F('.1')+idle*d['idleCost']
        reverse=F('.01')+k*d['reverse']
        rating=5 if k<=4 else 10
        rate=F('.005')+slew*d['dmain']
        H=d['spanH']+F('.05')
        L=d['spanL']+F('.05')
        load=F('.16')*H+L/2
        cap=rating-F('.01')-k*(d['load']+F('.66')*rate)-idle*d['idleI']
        test('source rate',cap-slew*C)
        test('source guard',F('.14')*c-A-k*(load+d['Q']))
        test('sink rate',F('.060')-reverse)
        test('sink guard',F('.08')*c-A-k*d['Q']-C*(swing+4*slew))
        test('off guard',F('.01')*c-A-k*d['recCost'])
        test('off rate',F('5.4')-k*d['recI']-idle*d['idleI']-F('.01')-slew*C)
        net=d['signal']-rate/2-F('.060')-reverse
        test('signal rate',net)
        for t in (F(0),swing/slew):
            test('late low',F('.04')*c+net*t-C*min(swing,slew*t)-A-k*d['plateau']-L/2)
        test('early low',140*net-10*(F('.060')+reverse)-C*(F('.07')+w+swing)-A-k*d['Q']-L/2)
        a=e+idle*d['c']+k*d['ddMin']
        b=e+idle*d['C']+k*d['ddMax']
        cost=A+idle*(d['burst']+d['idleDS']*swing)+k*d['ds']*(F('.70')+swing)
        opposed=F('.010')+idle*max(d['comp'],d['idleHighDraw'])+k*d['H']
        cut=F('.00525')
        test('keeper rate',6*cut-opposed)
        test('monotonicity',a-k*d['gate'])
        # piecewise-linear upper charge difference, including starting drop
        def delta(v,z):
            x=v+z-F('.030')
            return max(a*x,b*x)+k*d['gate']*max(0,F('.020')-v)
        for v in [-swing,9*slew]:
            test('last nine',-cost-delta(v,F('.01')))
        for v in [-swing,F('.02'),swing]:
            test('high last crossing',9*(F('.06')-opposed)-cost-delta(v,cut))
            test('high from launch',9*(F('.06')-opposed)+141*(6*cut-opposed)-cost-delta(v,w))
    for e in [90,110]:
        c=e+64*d['c']; C=e+64*max(d['rail'],d['C'])
        for name,G,L,s,r,lag in [('unchanged',60,28,slew,w,0),('boost',170,10,slew,F('.003'),0),
                               ('slow finish',60,28,F('.0005'),F('.003'),12)]:
            l=G/C
            fixed=64*d['idleCost']+F('.30')*C*exp_bound(l*L)+F('.1')/(1-exp_bound(l*10))
            if G==60:fixed+=64*(d['r0']-d['r18'])*exp_bound(l*10)/l
            if lag:fixed+=(slew-s)*C*exp_bound(l*lag)/l
            test(name,c*(r-(s*C+64*d['r18'])/G)-fixed)
    return slack
def necessary(off,on):
    c=110+64*(off['dd'][0]-max(map(abs,off['ds'])))
    C=110+64*off['dd'][1]
    leakage=64*off['I'][1]
    assert F('.3')*C*exp_bound(40*60/C)+leakage*C/60<F('.001')
    for G,r,h,w in [(60,'.001','7.3','.003'),(60,'.002','1.7','.003'),
                    (60,'.00256','9.9','.007'),(170,'.00266','9.5','.003')]:
        r,h,w=map(F,(r,h,w))
        gain=c*r-leakage
        l=G/c
        assert gain*F('.01')>F('.001') and h*r<=F('.0255')
        assert gain/l*(1-exp_bound(l*(h-F('.01'))))+F('.1')*(1-l*F('1e-5'))>C*w+F('.000001')
    # Shift to the 7 mV edge for the final 10 ps. Use the unrounded
    # derivative enclosures and a different exponential comparison.
    pulse=F('.00001')
    initial=F('.001')+C*F('.007')
    loss=max(0,60*F('.007')+leakage-c*F('.00247'))
    tail=initial*exp_bound(60*(10-pulse)/C)+loss*C/60
    assert tail+(18+leakage)*pulse+F('.000001')<F('.1')
    lo=110+63*off['dd'][0]+on['dd'][0];hi=110+63*off['dd'][1]+on['dd'][1]
    err=F('.000001')+max(map(abs,on['ds']))*F('.7338')
    assert (F('.01')-6*F('.00161')+on['I'][0])*60000>hi*F('.10161')+err
    assert F('.00001')*lo>err
    assert F('.0054')*lo-err-max(map(abs,on['dg']))*F('.0338')>F('16.9')*(F('.05')-on['I'][0])
def verify(root):
    d=collect(root)
    for k,x in sorted(d.items()):print(k,x)
    for k,x in checks(d).items():print('slack',k,minimum_text(x))
    necessary(*failures(root))
    for mutation in [dict(swing=F('.027')),dict(w=F('.003')),dict(slew=F('.0025'))]:
        try:checks(d,**mutation)
        except AssertionError:continue
        raise AssertionError(mutation)
    for k,x in [('speed','3.56'),('y','.35'),('signal','.28'),('comp','.0003'),('burst','.0005')]:
        try:check_caps(dict(d,**{k:F(x)}))
        except AssertionError:continue
        raise AssertionError(k)
    print('PASS exact fractions, 8 row counts, both loads and mutations')
    return d
if __name__=='__main__':verify(home/'tables')
