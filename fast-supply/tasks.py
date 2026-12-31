from pathlib import Path
import sys, os, subprocess as sp, shutil, tempfile, time
home=Path(__file__).resolve().parent
base=home.parent
moving=base/'moving-supply'
src=base/'src'
card=None # set by check.py --card, a local PTM 45 nm HP file, never distributed
lean=os.environ.get('LEAN') or shutil.which('lean') or 'lean'
sys.path.insert(0,str(moving))
def space():
    if shutil.disk_usage(home).free<2**30: raise RuntimeError('disk space')
def init(tmp):
    space()
    os.environ.update(TMPDIR=str(tmp),CLANG_MODULE_CACHE_PATH=str(tmp/'mods'),PYTHONDONTWRITEBYTECODE='1',LEAN_NUM_THREADS='1')
    for k in ('BE','SMOOTH'): os.environ.pop(k,None)
    if card is None: raise SystemExit('needs --card PATH')
    import build
    build.prepare(card)
    build.scalar()
def compile_at(tmp,name,folder=moving):
    import replay
    old=Path.cwd()
    try:
        os.chdir(folder)
        replay.compile_cpp(tmp,name)
    finally: os.chdir(old)
def run(tmp,name,args,t=85,be=False,th=None,**kw):
    space()
    env=dict(os.environ,TL=str(t),TH=str(th if th is not None else min(t+5,85)))
    if be: env['BE']='1'
    return sp.check_output([tmp/name,*map(str,args)],env=env,text=True,timeout=3000,**kw)
def sim(tmp,args,t=85,be=False):
    s=run(tmp,'sim',args,t,be).strip()
    l=s.split()
    return s,{k:float(l[l.index(k)+1]) for k in ('high','low','restart','guard_excess','storage')}
