"""Offline replay of the public data and adversarial controls."""
import hashlib
from pathlib import Path
from verify import F, audit, limits, reduce_box, slacks, table
from mesh import geometry, chains
import series

root=Path(__file__).resolve().parent

def reject(f,*args):
    try:
        f(*args)
    except AssertionError:
        return
    raise AssertionError('accepted a negative control')

def main():
    geometry()
    chains()
    rows,d=audit(root/'data')
    print(len(rows),'closed rectangles')
    for key in sorted(d):
        witness=min(i for i,r in rows.items() if r[key]==d[key])
        print(f'{key:12s} {float(d[key]):.12g}  {witness}')
    print('Maximum low endpoint in volts, exact:',d['y'])
    assert F('.34') < d['y'] < F('.340001')
    table(d)
    assert slacks(d,8,10,F('.1'))['source'] > F('.964')
    assert slacks(d,8,10,F('.1'))['restart'] > F('.040')
    assert slacks(d,4,5,F('.1'))['source'] > F('.427')
    for r in rows.values():
        for cap in (5,10):
            for w in (F(0),F('.1')):
                for k in range(1,4*cap//5+1):
                    assert min(slacks(r,k,cap,w,degree=18).values())>0
    # Move just the upper low-node endpoint past the strict bound.
    text=(root/'data'/'80_85_1040_1050.txt').read_text()
    line=next(s for s in text.splitlines() if s.startswith('y '))
    reject(reduce_box,text.replace(line,'y '+line.split()[1]+' '+float('.341').hex()))
    reject(limits,dict(d,signal=F('.33')))
    assert slacks(d,8,9,F('.1'))['source'] < 0
    assert slacks(d,8,10,F('.1'),sense=100)['early'] < 0
    assert slacks(d,8,10,F('.1'),precharge=30)['restart'] < 0
    # Pin the raw inputs also, including fields outside the inequalities.
    for name in ['data','chains']:
        folder=root/name
        digest=hashlib.sha256()
        for path in sorted(folder.iterdir()):
            digest.update(path.name.encode()+b'\0'+path.read_bytes()+b'\0')
        assert digest.hexdigest()==(root/(name+'.sha256')).read_text().strip(),name
    print('PASS 4080 local and 24 global cases, 5 rejected controls, both input digests')
if __name__=='__main__':
    main()
