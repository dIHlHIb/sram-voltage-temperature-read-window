"""Pure falling ramps through the 50 ps precharge, all highs on the pulsed line."""
import os
from probe import test
def search():
    with open('fall.txt','w') as out:
        def run(x,dt):
            line,r=test(1,110,-4,dt,150,-50*x,50,204)
            print('BE' if os.environ.get('BE') else 'TR',x,line,file=out)
            return r['restart']>3
        os.environ.pop('BE',None)
        a,b=.75,1.05
        assert not run(a,.25) and run(b,.25)
        for _ in range(16):
            m=(a+b)/2
            if run(m,.25):b=m
            else:a=m
        for h in [.125,.0625]:
            assert not run(a-.0001,h) and run(b+.0001,h)
        os.environ['BE']='1'
        assert not run(a-.001,.025) and run(b+.001,.025)
        os.environ.pop('BE')
        print('precharge fall',a,b,flush=True)
