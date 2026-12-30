from build import tmp
import subprocess,os
def test(k,c,n,step,D,a,d,end,p=0,T=85):
    r=subprocess.check_output([tmp/'sim',*map(str,(k,c,n,step,D,a,d,end,p))],text=True,env=dict(os.environ,TL=str(T))).strip()
    l=r.split()
    return r,{q:float(l[l.index(q)+1]) for q in ('storage','high','low','restart','guard_excess')}
def scan():
    for t in (0,27,85):
        with open('sweep%d.txt'%t,'w') as out:
            subprocess.run([tmp/'sim'],env=dict(os.environ,TL=str(t)),stdout=out,check=True)
    with open('failure.txt','w') as out:
        for kind,L,H in [('rise',.26,.45),('restart+',1.9,2.6),('restart-',2,3),('high',20,35),('low',30,55),('ripple',.3,.7)]:
            def run(x,dt):
                if kind=='rise':args=(1,110,1,dt,420,100,100/x,420)
                if kind.startswith('restart'):args=(1,90,2 if kind[-1]=='+' else -2,dt,150,x if kind[-1]=='+' else -x,.001,204)
                if kind=='high':args=(1,110,1,dt,150,x,.001,150)
                if kind=='low':args=(1,110,1,dt,150,-x,.001,150)
                if kind=='ripple':args=(1,110,1,dt,1500,100,.001,1500,314.1592653589793/x)
                r,y=test(*args)
                print(kind, x, r,file=out,flush=True)
                return y['restart']>3 if kind.startswith('restart') else y['low']<=70 if kind=='low' else y['high']>=30
            assert not run(L,.5) and run(H,.5)
            for j in range(14):
                m=(L+H)/2
                if run(m,.5):H=m
                else:L=m
            for dt in [.25,.125,.0625]:
                run(L,dt)
                run(H,dt)
            print(kind,L,H,flush=True)
