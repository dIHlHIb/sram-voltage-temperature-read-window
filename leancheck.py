"""Clean Lean build, dependency checks and changes that must be rejected."""
from pathlib import Path
import os, re, subprocess, tempfile, shutil
here = Path(__file__).resolve().parent
source = here/'lean'
if not __debug__:
    raise SystemExit('Run with assertions enabled')
lean = os.environ.get('LEAN','lean')
lib = Path(os.environ['MATHLIB_ROOT']).resolve()/'.lake'
assert __debug__ and (lib/'build/lib/lean/Mathlib').is_dir()
assert shutil.disk_usage(here).free > 550000000
def compile_file(*args,negative=False):
    r=subprocess.run([lean,'-j1','-DwarningAsError=true',*args],env=env,cwd=dest,
                     stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,timeout=500)
    if negative:
        assert r.returncode!=0 and 'error:' in r.stdout and 'unknown' not in r.stdout.lower(),r.stdout
        assert 'linarith failed' in r.stdout or 'unsolved goals' in r.stdout, r.stdout
        print(r.stdout.split('case ')[0][:300],flush=True)
    elif r.returncode:
        raise RuntimeError(r.stdout)
    return r.stdout

with tempfile.TemporaryDirectory(dir=here) as tmp:
    dest=Path(tmp)
    env=dict(os.environ,LEAN_NUM_THREADS='1',LEAN_PATH=os.pathsep.join(map(str,
        [dest,lib/'build/lib/lean',*sorted(lib.glob('packages/*/.lake/build/lib/lean'))])))
    version=compile_file('--version')
    assert 'version 4.19.0' in version
    print(version.strip())
    names=[]
    for mod in ['Margin','Decay','Forced','Invariant','Schedule']:
        file=source/(mod+'.lean')
        text=file.read_text()
        assert not re.search(r'\b(sorry|admit|axiom|unsafe|implemented_by|native_decide|extern|notation|macro|elab)\b',text)
        prefix='Store.' if mod in ('Invariant','Schedule') else 'Clamp.'
        names += [prefix+n for n in re.findall(r'^theorem (\w+)',text,re.M)]
        (dest/file.name).write_text(text)
        compile_file('-o',mod+'.olean',file.name)
        print('built',mod,flush=True)
    intro='import Schedule\n'
    (dest/'Check.lean').write_text(intro+''.join('#print axioms '+n+'\n' for n in names))
    report=compile_file('Check.lean')
    print(report,flush=True)
    for n in names:
        m=re.search("'"+re.escape(n)+"' (?:depends on axioms: \\[([^\\]]+)\\]|does not depend on any axioms)",' '.join(report.split()))
        assert m and (not m[1] or set(m[1].split(', '))<={'propext','Quot.sound','Classical.choice'}),n
    assert sum(s.startswith('Store.') for s in names)==14
    for mod,old,new in [('Invariant','debt n a b ∈ Set.Icc 0 0.05','debt n a b ∈ Set.Icc 0 0.049'),
                        ('Schedule','k ≤ 8 ∧ 10 ≤ cap','k ≤ 8 ∧ 9 ≤ cap')]:
        text=(source/(mod+'.lean')).read_text()
        assert text.count(old)==1
        (dest/'Altered.lean').write_text(text.replace(old,new))
        compile_file('Altered.lean',negative=True)
        print('correctly rejected',new,flush=True)
    print('PASS',len(names),'theorems')
