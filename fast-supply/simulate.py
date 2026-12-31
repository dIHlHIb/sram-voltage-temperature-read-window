"""Numerical probes only. Write reproducible settings and both solvers' outputs."""
from tasks import *
import csv, math
from itertools import product
def experiments(tmp,folder):
    # j=0,2 has already contributed an inverter gate terminal on j=1,3.
    # Preserve it and its self derivative when adding the 0.2 fF shunt.
    s=(moving/'sim.cpp').read_text()
    # Accept the parent file before or after its published correction.
    old='r.c[j][j]=.2;r.q[j]=.2*x[j];'
    new='r.c[j][j]+=.2;r.q[j]+=.2*x[j];'
    assert s.count(old)+s.count(new)==1
    (tmp/'sim.cpp').write_text(s.replace(old,new))
    compile_at(tmp,'sim',tmp)
    compile_at(tmp,'charge',home)
    fields=['case','method','T','k','load','mode','dt','mV','slew','lastG','period',
            'high','low','restart','storage','guard_excess']
    with (folder/'trials.csv').open('w',newline='') as out,(folder/'crossings.txt').open('w') as summ:
        w=csv.writer(out,lineterminator='\n')
        w.writerow(fields)
        def probe(case,method,dt,mode,amp,slew,G=60,k=1,E=110,T=85,period=0):
            if method=='RK4':
                raw=run(tmp,'charge',[k,mode,E,dt,amp,slew,G,period],T).split()
                x=dict(zip(raw[::2],map(float,raw[1::2])))
            else:
                assert G==60 and method in ('TR','BE')
                _,x=sim(tmp,[k,E,mode,dt,150,amp,abs(amp)/slew,
                        204 if abs(mode)==4 else 150,period],T,method=='BE')
            assert all(math.isfinite(v) for v in x.values())
            w.writerow([case,method,T,k,E,mode,dt,amp,slew,G,period]+[x[f] for f in fields[-5:]])
            return x
        def say(*s):
            print(*s,flush=True)
            print(*s,file=summ,flush=True)
        # First experiment, including the original 3 mV restart requirement.
        for n,a,s in product([4,-4,3,1],[20,30,45],[1,2,100000]):
            u=-a if n in (-4,1) else a
            probe('baseline','TR',.25,n,u,s)
        # Bracket a crossing on a specified one-dimensional family.
        # The boundary is not assumed unique, nor an optimum over other inputs.
        for case,n,left,right,target,varG in [
            ('old_up_1',4,.5,12,3,60),('old_down_1',-4,.5,12,3,60),
            ('old_up_2',4,.5,6,3,60),('old_down_2',-4,.5,6,3,60),
            ('high_2',3,25.5,36,30,60),('high_1',3,25.5,45,30,60),
            ('low_step',1,30,55,70,60),
            ('slew_up',4,2,3.5,7,60),('slew_down',-4,2,3.5,7,60),
            ('boost_up',4,2,3.5,3,170),('boost_down',-4,2,3.5,3,170)]:
            field='high' if n==3 else 'low' if n==1 else 'restart'
            def fail(x,method='TR',dt=.25):
                if case.startswith(('slew','boost')):a,s=25.5,x
                else:a,s=x,(100000 if n==1 else int(case[-1]))
                y=probe(case,method,dt,n,-a if n in (-4,1) else a,s,varG)
                return y[field]<=target if n==1 else y[field]>=target
            met='TR' if varG==60 else 'RK4'
            assert not fail(left,met) and fail(right,met),case
            for _ in range(12):
                mid=(left+right)/2
                if fail(mid,met):right=mid
                else:left=mid
            pad=.003 if case.startswith(('slew','boost')) else .03
            l,h=left-pad,right+pad
            for method,dt in [('RK4',.125),('RK4',.0625)]+([] if varG>60 else [('TR',.0625)]):
                assert not fail(l,method,dt) and fail(h,method,dt),(case,l,h,method)
            say(case, 'coarse bracket',round(left,6),round(right,6),'rechecked',round(l,6),round(h,6))
        # All waveforms here lie in the claimed class, including full-scale
        # precharge ramps and a periodic rise and drop during observation.
        hist=[]
        for T,k,E in product([0,27,85],[1,8],[90,110]):
            for m,a,s,G,p in [(3,25.5,2,60,0),(1,-25.5,2,60,0),
                             (4,100,2,60,0),(-4,-100,2,60,0),
                             (4,25.5,2,170,0),(-4,-25.5,2,170,0),
                             (3,25.5,2,60,40.1),(1,-25.5,2,60,40.1),
                             (3,25.5,2,60,150)]:
                assert not p or math.pi*abs(a)/p <= s
                z=probe('inside','RK4',.25,m,a,s,G,k,E,T,p)
                assert z['high']<30 and z['low']>70 and z['storage']<350
                assert z['guard_excess']<0 and z['restart']<(3 if G==170 else 7)
                hist.append(z)
        say(len(hist),'in-class trials',*[f+' '+str((min if f=='low' else max)(z[f] for z in hist)) for f in fields[-5:]])
if __name__=='__main__':
    with tempfile.TemporaryDirectory(dir=home) as f:
        tmp=Path(f)
        init(tmp)
        experiments(tmp,home)
