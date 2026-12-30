from fractions import Fraction as F
from pathlib import Path

def inputs(path):
    p={}
    for line in path.read_text().splitlines():
        name,*vs=line.split()
        row=list(map(int,vs))
        assert len(row)==8 and name not in p
        assert all(row[i]<=row[i+1] for i in range(0,8,2))
        p[name]=row
    return p

def caps(p):
    a,b,c,m,h,l=[p[x] for x in 'start rest free cool high low'.split()]
    def mag(x,i=0):return max(abs(x[i]),abs(x[i+1]))
    q=max(c[3],l[3],h[3])-min(c[2],l[2],h[2])
    s,u,r,d,o,n=[p[x] for x in 'sHi sLo rHi rMid rLo near'.split()]
    return dict(
        offRev=-a[0], idle=mag(a), rest=mag(b), act=max(mag(h),mag(l),mag(c)),recoil=mag(m),
        q=q, pay=max(mag(a,6),mag(b,6)), near=mag(n,6),
        minDD=-min(a[4],b[4],n[4]), maxDD=n[5],
        top=s[3], bottom=-u[2], charge=r[3], mid=d[3], origin=-o[2],
        span=l[3]-l[2],draw=mag(l),dd=max(a[5],b[5]))

limits=dict(offRev=350,idle=7000,rest=1900,act=2600000,recoil=206000,q=1750000,
            pay=450,near=70,minDD=-760000,maxDD=930000,top=960000,bottom=-54000,
            charge=930000,mid=720000,origin=36000,span=820000,draw=1900000,dd=1200000)

def collect(paths):
    allrows=[caps(inputs(path)) for path in paths]
    data={name:max(r[name] for r in allrows) for name in limits}
    for name,c in limits.items():
        print(name,data[name],'cap',c)
        assert data[name]<=c
    assert 90+F(76,100)*63>137 and 110+F(93,100)*64<170
    return data

def verify(z):
    # Independent rational checks in mA, ps, fC, fF and V.
    i,r,j,c,q,p,w=(F(z[x],10**6) for x in ['idle','rest','act','recoil','q','pay','near'])
    b=F(1,10)
    source=F(33,10)-F(1,100)
    assert source>max(63*i+j,64*i,63*r+c,63*F('.0015')+F('1.7'))
    assert F('.017')*137>max(q+63*p+b,64*p+b,F('.55')+63*F('.00005')+b)
    s=51*(source-64*F(z['offRev'],10**6))-110*F('.970')-64*F(z['top']+z['bottom'],10**6)-b
    def margin(t,x,d):
        return t*source-30*c-(64*t-30)*r-110*F(d)-64*F(z[x]+z['origin'],10**6)-b
    guard=margin(48,'mid','.760')
    visit=margin(57,'charge','1.017')
    assert min(s,guard,visit)>0
    assert 2*(F('2.29')-64*i)>F('.010')*(110+64*F(z['dd'],10**6))+b+64*p
    assert F('2.29')>63*r+F(z['draw'],10**6)
    assert 137*F('.864')>30*(F('3.31')+64*i)+64*p+b
    assert F('.007')*137>F(z['span'],10**6)+b+63*p
    assert 2*(source-64*r)>F('.017')*170+q+63*p+b
    assert 2*(source-c-63*r)>q+63*p+b
    assert b+64*w<F('.001')*137 and 95*F('.034')<F('3.3')
    lam=F(95,170)
    poly=F(1)
    for k in range(10,0,-1):poly=1+8*lam*poly/k
    assert poly>80
    end=F('.003')*137-(F('.034')*170/80+64*w+b+64*r/lam)
    assert end>0
    print('slack fC: setup, guard, visit, return',s,guard,visit,end)
if __name__=='__main__':
    verify(limits)

def short(z):
    # Charge loss in the unsaturated tail is < 0.88 fC.
    dd=F(z['dd'],10**6)
    rev=F(z['offRev'],10**6)
    p=F(z['pay'],10**6)
    gap1=F('.88')*(F('2.29')-64*rev)-F('.010')*(110+64*dd)-64*p-F('.1')
    gap2=51*(F('3.29')-64*rev)-110*F('.980')-64*(F(z['top']+z['bottom'],10**6)+F('.010')*dd)-F('.98')
    assert gap1>0 and gap2>0
    return gap1,gap2
