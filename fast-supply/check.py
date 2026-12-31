"""Replay of the fast-supply certificate. From the repository root: python3 -B fast-supply/check.py [--card CARD [--full | --simulate]]."""
import argparse,hashlib,re
from compare import verify,UPPER,LOWER,POSITIVE,STRICT,F,reduce_band,failures
from tasks import home,base,src,moving,space,init,os,sp,sys,tempfile,Path,shutil
import tasks,devices,simulate
if not __debug__:raise RuntimeError('enable Python assertions')
tables=home/'tables'
# Temperature bands are closed. With m in thousandths of a fF the cost is
# (5000+2*m) millionths of a mA, including the 0.005 mA disturbance rate.
MAIN=[(t,t+5,3200) for t in range(0,80,5)]+[(80,83,3550),(83,85,3550)]

def manifest():
    paths=[src/s for s in ('interval.h','law.hpp','jet.hpp','device.h','clip.h',
           'ports.hpp','cache.hpp','column.hpp','enclose.hpp')]
    paths.extend(base/s for s in ('series.py','regenerate.py','verify.py'))
    paths.extend(moving/s for s in ('build.py','replay.py','read.py','atlas.cpp','finish.hpp',
                'quiet.cpp','obstruction.cpp'))
    paths.extend(home/s for s in ('devices.py','tasks.py','endpoint.cpp','adverse.cpp',
         'charge.cpp','simulate.py','compare.py','receipts.py','check.py','Supply.lean',
         'trials.csv','crossings.txt'))
    paths.extend(sorted(tables.glob('*.txt')))
    return ''.join(hashlib.sha256(p.read_bytes()).hexdigest()+'  '+p.relative_to(base).as_posix()+'\n' for p in paths)

def export_bounds(d):
    # Send both integer factors, not a rounded decimal printout, to the kernel.
    tests=[]
    def add(k,x,y,strict=False):
        a,b=F(x),F(y)
        assert min(a,b)>=0
        tests.append(f'-- {k}\ntheorem cap{len(tests)} : ({a.numerator}:Nat) * {b.denominator} '
                     +('<' if strict else '≤')+f' {b.numerator} * {a.denominator} := by decide +kernel\n')
    for k,x in UPPER.items():add(k,d[k],x,k in STRICT)
    for k,x in LOWER.items():add(k,x,d[k])
    for k in POSITIVE:add(k,0,d[k],True)
    off,on=failures(tables)
    add('off ll',0,off['I'][0])
    add('off ul',off['I'][1],'.0000003')
    add('off dd min','.791',off['dd'][0])
    add('off dd max',off['dd'][1],'.87')
    add('off ds',max(map(abs,off['ds'])),'1e-12')
    add('on dd min','.87',on['dd'][0])
    add('on dd max',on['dd'][1],'.96')
    add('on ds',max(map(abs,on['ds'])),'.00025')
    add('on dg',max(map(abs,on['dg'])),'.40')
    add('on I',max(0,-on['I'][0]),'1e-7')
    assert MAIN[0][0]==0 and MAIN[-1][1]==85
    assert all(a[1]==b[0] for a,b in zip(MAIN,MAIN[1:]))
    for t,h,m in MAIN:
        value=reduce_band(tables,t)['speed']
        add(f'maximum total slope {t} to {h}',value,F(m,1000))
    return 'namespace Supply\n'+''.join(tests)+'end Supply\n'

def kernel(tmp,d):
    env=dict(os.environ,LEAN_NUM_THREADS='1',LEAN_PATH=str(tmp),TMPDIR=str(tmp))
    def call(args,expect_ok=True):
        r=sp.run([str(tasks.lean),'-j1','-DwarningAsError=true',*args],env=env,cwd=tmp,
                 stdout=sp.PIPE,stderr=sp.STDOUT,text=True,timeout=300)
        if expect_ok and r.returncode:raise RuntimeError(r.stdout[-4000:])
        if not expect_ok:
            assert r.returncode>0 and 'error:' in r.stdout and 'decide' in r.stdout
        return r.stdout
    v=call(['--version'])
    assert 'version 4.19.0' in v
    print(v.strip())
    source=(home/'Supply.lean').read_text()
    assert not re.search(r'\b(sorry|admit|axiom|unsafe|implemented_by|native_decide|extern|macro|elab)\b',source)
    body=source+'\n'+export_bounds(d)
    names=['Supply.'+name for name in re.findall(r'^theorem (\w+)',body,re.M)]
    (tmp/'Proof.lean').write_text(body+'\n'+''.join('#print axioms '+name+'\n' for name in names))
    report=' '.join(call(['Proof.lean']).split())
    for name in names:
        m=re.search("'"+re.escape(name)+r"' (?:depends on axioms: \[([^\]]+)\]|does not depend on any axioms)",report)
        assert m and (not m[1] or set(m[1].split(', '))<={'propext','Quot.sound','Classical.choice'}),name
    print('PASS kernel and axiom audit',len(names),'theorems')
    for old,new in [('swing : Q := 0.0255','swing : Q := 0.027'),
                    ('launch : Q := 0.007','launch : Q := 0.003'),
                    ('0.0338-0.030','0.0332-0.030')]:
        assert source.count(old)==1
        (tmp/'Bad.lean').write_text(source.replace(old,new))
        call(['Bad.lean'],False)
        print('rejected',new)

def regenerate(tmp):
    def same(name):
        assert (tables/name).read_bytes()==(tmp/name).read_bytes(),name
        (tmp/'checkpoint').write_text(name+'\n')
    devices.failure_tables(tmp,tmp)
    for f in ['no.txt','adverse.txt']:same(f)
    devices.build_extras(tmp)
    for t in range(0,85,5):
        devices.extras(tmp,t,tmp)
        for p in ['q','e']:same(f'{p}{t}.txt')
    devices.build_main(tmp,check_only=True)
    for t,h,m in MAIN:
        devices.main_band(tmp,t,h,m,tmp,proposal=tables/f'{t}.txt')
        same(f'{t}.txt')
    print('PASS byte agreement for every interval table')

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--full',action='store_true',help='recompute every device enclosure and the simulations')
    parser.add_argument('--simulate',action='store_true',help='repeat just the numerical experiments in addition to the quick check')
    parser.add_argument('--card',type=Path,help='local PTM 45 nm HP model card for --full and --simulate')
    args=parser.parse_args()
    if (args.full or args.simulate) and not args.card:parser.error('--full and --simulate need --card')
    if args.card:tasks.card=args.card.resolve()
    if os.sep in str(tasks.lean):tasks.lean=str(Path(tasks.lean).resolve())
    os.chdir(home)
    space()
    assert (home/'manifest.sha256').read_text()==manifest(),'source or receipt changed'
    assert len(list(tables.glob('*.txt')))==2*17+len(MAIN)+2
    sp.run([sys.executable,'-B',base/'series.py'],check=True)
    d=verify(tables)
    with tempfile.TemporaryDirectory(dir=home) as folder:
        tmp=Path(folder)
        kernel(tmp,d)
        if args.full or args.simulate:
            init(tmp)
            if args.full:regenerate(tmp)
            simulate.experiments(tmp,tmp)
            for name in ['trials.csv','crossings.txt']:
                assert (tmp/name).read_bytes()==(home/name).read_bytes(),name
            print('PASS numerical comparison')
    print('PASS 25.5 mV, 2 mV/ps, 150 ps / 50 ps', 'full' if args.full else 'saved device intervals')

if __name__=='__main__':main()
