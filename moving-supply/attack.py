"""Second search. A pulse train every ten ps, ending at observation or restart."""
import os
from probe import test
def attack():
    with open('attack.txt','w') as out:
        def record(*args):
            line,r=test(*args)
            print('BE' if os.environ.get('BE') else 'TR',line,file=out)
            return r
        os.environ.pop('BE',None)
        for kind,l,h in [('slope',.32,.36),('rise',2,2.25),('fall',2.2,2.5)]:
            def run(x,dt):
                if kind=='slope':
                    # chosen D is a multiple of ten for pulse alignment
                    return record(1,110,3,dt,420,100,100/x,420)['high']>=30
                return record(1,90,4 if kind=='rise' else -4,dt,150,x if kind=='rise' else -x,.001,204)['restart']>3
            assert not run(l,.5) and run(h,.5)
            for i in range(17):
                m=(l+h)/2
                if run(m,.5): h=m
                else:l=m
            print(kind,l,h,flush=True)
            good={'slope':.00005,'rise':.0005,'fall':.0005}[kind]
            for dt in [.25,.125,.0625]:
                assert not run(l-good,dt) and run(h+good,dt)
            os.environ['BE']='1'
            for dt in [.1,.025]:
                run(l-good*4,dt);run(h+good*4,dt)
            os.environ.pop('BE')
        # Boundary of the nominal class, plus nearly instantaneous changes.
        for T in (0,42,85):
            for k in (1,4,8):
                for cap in (90,110):
                    for z in ((3,100,100/.241,420,0),(-1,-100,100/.315,420,0),
                              (4,.7,.001,474,0),(-4,-1.5,.001,474,0),
                              (1,100,.001,420,1310),(1,1.5,.001,420,9.75)):
                        a=record(k,cap,z[0],.25,420,*z[1:],T)
                        assert a['high']<30 and a['low']>70 and a['restart']<3 and a['storage']<350 and a['guard_excess']<=0
