"""Recheck the moving-supply result. See README.md for the trust boundary."""
import argparse
import hashlib
import os
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory

if not __debug__:
    raise SystemExit('Enable Python assertions')
here = Path(__file__).resolve().parent
base = here.parent


def run(cmd, **kwargs):
    r = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                       text=True, timeout=3300, **kwargs)
    if r.returncode:
        raise RuntimeError(f'{cmd[0]} exited with {r.returncode}\n{r.stdout[-3000:]}')
    return r.stdout


def digest(files):
    h = hashlib.sha256()
    for f in files:
        h.update(f.name.encode() + b'\0' + f.read_bytes() + b'\0')
    return h.hexdigest()


def pins():
    names = ['interval.h', 'law.hpp', 'jet.hpp', 'device.h', 'clip.h',
             'ports.hpp', 'cache.hpp', 'column.hpp', 'enclose.hpp']
    files = [base / 'src' / x for x in names]
    files += [base / x for x in ['series.py', 'regenerate.py', 'verify.py',
                                 'lean/Margin.lean', 'lean/Decay.lean']]
    receipts = sorted(Path('data').glob('*.txt'))
    assert len(receipts) == 35
    assert Path('pins.txt').read_text().splitlines() == [digest(files), digest(receipts)]
    print('PASS source and 35 receipt digests')


def lean(tmp, mathlib):
    compiler = os.environ.get('LEAN', 'lean')
    search = [tmp]
    if mathlib:
        lib = mathlib / '.lake'
        assert (lib / 'build/lib/lean/Mathlib').is_dir(), 'prebuilt Mathlib 4.19.0 required'
        search += [lib / 'build/lib/lean', *sorted(lib.glob('packages/*/.lake/build/lib/lean'))]
    env = dict(os.environ, LEAN_NUM_THREADS='1', LEAN_PATH=os.pathsep.join(map(str, search)))
    v = run([compiler, '--version'], env=env)
    assert 'version 4.19.0' in v
    print(v.strip())
    cmd = [compiler, '-j1', '-DwarningAsError=true']

    def check(module):
        return run(cmd + ['-o', module+'.olean', module+'.lean'], cwd=tmp, env=env)

    names = []
    modules = ['Clock']
    imports = 'import Clock\n'
    if mathlib:
        modules += ['Margin', 'Decay', 'Motion', 'Lines', 'Restart']
        imports += 'import Lines\nimport Restart\n'
    for mod in modules:
        src = (base/'lean' if mod in ('Margin','Decay') else here) / (mod+'.lean')
        code = src.read_text()
        assert not re.search(r'\b(sorry|admit|axiom|unsafe|implemented_by|native_decide|extern|macro|elab)\b', code)
        ns = 'Clock' if mod == 'Clock' else 'Clamp' if mod in ('Margin','Decay') else 'Moving'
        names.extend(ns+'.'+n for n in re.findall(r'^theorem (\w+)', code, re.M))
        shutil.copyfile(src, tmp/src.name)
        check(mod)
        print('checked', mod)
    (tmp/'Audit.lean').write_text(imports + ''.join('#print axioms '+n+'\n' for n in names))
    report = ' '.join(check('Audit').split())
    for n in names:
        m = re.search("'"+re.escape(n)+r"' (?:depends on axioms: \[([^\]]+)\]|does not depend on any axioms)", report)
        assert m and (not m[1] or set(m[1].split(', ')) <= {'propext','Quot.sound','Classical.choice'}), n
    print('PASS dependencies', len(names))
    for mod in (['Clock','Lines'] if mathlib else ['Clock']):
        for old, new in [('0.000241','0.000248'), ('0.073*160.6','0.072*160.6')]:
            src = (tmp/(mod+'.lean')).read_text()
            assert src.count(old) == 1
            (tmp/'Altered.lean').write_text(src.replace(old, new))
            r = subprocess.run(cmd+['Altered.lean'], env=env, cwd=tmp,
                               stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                               text=True, timeout=500)
            assert r.returncode > 0 and 'error:' in r.stdout and 'unknown' not in r.stdout.lower(), r.stdout
            assert any(s in r.stdout for s in ('linarith failed', 'unsolved goals', 'evaluat', 'decide')), r.stdout
            print(mod, 'rejected', new)
    if not mathlib:
        print('Mathlib proofs not requested (use --mathlib PATH)')


def compile_cpp(tmp, name):
    cmd = [os.environ.get('CXX','clang++' if sys.platform=='darwin' else 'c++'),
           '-std=c++17', '-O3', '-fno-fast-math', '-ffp-contract=off',
           '-I', str(tmp), '-I', str(base/'src'), name+'.cpp', '-o', str(tmp/name)]
    if sys.platform == 'darwin' and 'clang' in Path(cmd[0]).name:
        # Run each Apple clang phase separately, with one child at a time.
        plan = run(cmd+['-###'])
        calls = [shlex.split(line) for line in plan.splitlines() if line.startswith(' "')]
        assert len(calls) == 2 and calls[0][1] == '-cc1' and Path(calls[1][0]).name == 'ld'
        for call in calls:
            run(call)
    else:
        run(cmd)
    print('compiled', name, flush=True)


def regenerate(tmp, card, simulate):
    from build import prepare, scalar
    prepare(card)
    if simulate:
        from probe import scan
        from attack import attack
        from drop import search
        scalar()
        compile_cpp(tmp, 'sim')
        os.chdir(tmp)
        try:
            scan()
            attack()
            search()
        finally:
            os.chdir(here)
        files = [tmp/x for x in ['sweep0.txt','sweep27.txt','sweep85.txt',
                                 'failure.txt','attack.txt','fall.txt']]
        print('Simulation digest (platform dependent)', digest(files))
    for name, prefix, args in [('obstruction','no',[]), ('quiet','q',[20,100,70,27]),
                               ('atlas','',[5,61000,8000,7])]:
        compile_cpp(tmp, name)
        for t in ([85] if name=='obstruction' else range(0,85,5)):
            if shutil.disk_usage(tmp).free < 2**30:
                raise RuntimeError('less than 1 GiB free')
            env = dict(os.environ, TL=str(t), TH=str(min(85,t+5)))
            if name=='atlas' and t in (5,15,30,60,75):
                env['SMOOTH'] = '1'
            f = prefix+('' if t==85 else str(t))+'.txt'
            run([tmp/name, *map(str,args), tmp/f], env=env)
            assert (tmp/f).read_bytes() == (here/'data'/f).read_bytes(), 'different receipt '+f
            print('regenerated', f, flush=True)
            (tmp/'progress').write_text(f+'\n')


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--card', type=Path, help='also regenerate all 35 device tables')
    ap.add_argument('--simulate', action='store_true', help='also run the numerical searches')
    ap.add_argument('--mathlib', type=Path, help='also check real-variable proofs against this built tree')
    args = ap.parse_args()
    if args.simulate and not args.card:
        ap.error('--simulate needs --card')
    if args.card:
        args.card = args.card.resolve()
    if args.mathlib:
        args.mathlib = args.mathlib.resolve()
    if os.environ.get('LEAN'):
        os.environ['LEAN'] = shutil.which(os.environ['LEAN']) or os.environ['LEAN']
        if os.sep in os.environ['LEAN']:
            os.environ['LEAN'] = str(Path(os.environ['LEAN']).resolve())
    os.chdir(here)
    pins()
    print(run([sys.executable, '-B', base/'series.py']).strip())
    from verify_bounds import verify
    verify()
    with TemporaryDirectory(dir=here) as folder:
        tmp = Path(folder)
        for key in ('BE','SMOOTH'):
            os.environ.pop(key, None)
        os.environ.update(TMPDIR=folder, CLANG_MODULE_CACHE_PATH=str(tmp/'modules'),
                          PYTHONDONTWRITEBYTECODE='1')
        lean(tmp, args.mathlib)
        if args.card:
            regenerate(tmp, args.card, args.simulate)
        else:
            print('Using saved device tables (use --card PATH to regenerate)')
    print('PASS moving-supply replay')


if __name__ == '__main__':
    main()
