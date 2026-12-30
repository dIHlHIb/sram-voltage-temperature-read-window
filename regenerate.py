"""Optional full interval calculation. Supply the model parameters locally."""
from pathlib import Path
from tempfile import TemporaryDirectory
import argparse, hashlib, math, os, re, shutil, struct, subprocess
from verify import audit, table

ROOT = Path(__file__).resolve().parent
FIELDS = """toxe toxp epsrox wint lint xl vth0 k1 k2 dvt1 dvt2 dsub minv dvtp0 dvtp1
xj ngate ndep nsd voff nfactor eta0 vfb u0 ua ub vsat ags keta pclm pdiblc1
pdiblc2 pdiblcb drout pvag delta pscbe1 pscbe2 fprout pdits pditsd pditsl
rdsw alpha0 alpha1 beta0 agidl bgidl egidl aigc bigc cigc aigsd bigsd cigsd
cgdo cgdl ckappad moin voffcv jsd jswd jswgd cjd cjswd cjswgd mjswd acde
cgbo aigbacc bigbacc cigbacc aigbinv bigbinv cigbinv nigbacc nigbinv eigbinv
cjs cjsws cjswgs kt1 kt1l kt2 ute ua1 ub1 uc1 at prt tpb tcj tpbsw tcjsw xtid""".split()
PIN = '0724eba9bb125061eeddb3f6b26936503b414cfd3d398d5330e643decc3d0f8b'

def parameters(path):
    models = {}
    active = None
    for raw in path.read_text(encoding='latin1').splitlines():
        line = raw.strip().lower()
        if line.startswith('*'):
            continue
        if line.startswith('.model'):
            active = line.split()[2].rstrip('(')
            if active in models:
                raise ValueError('ambiguous model')
            models[active] = {}
        if active in ('nmos','pmos'):
            models[active].update(re.findall(r'(\w+)\s*=\s*([^\s(),]+)',line))
    rows = []
    for name in FIELDS:
        pair = []
        for polarity in ('nmos','pmos'):
            model = models[polarity]
            if name not in model and name in ('kt1l','prt'):
                model[name] = '0'
            pair.append(float(model[name]))
        if not all(map(math.isfinite,pair)):
            raise ValueError(name)
        rows.append((name,*pair))
    digest = hashlib.sha256(b''.join(k.encode()+b' '+struct.pack('>dd',a,b)
                                     for k,a,b in rows)).hexdigest()
    if digest != PIN:
        raise ValueError('different model parameters or number format')
    return ''.join(f'B {k}=dec(nmos?{a.hex()}:{b.hex()});\n' for k,a,b in rows)

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('card',type=Path)
    ap.add_argument('--band',type=int,choices=range(0,85,5))
    args = ap.parse_args()
    with TemporaryDirectory(dir=ROOT) as folder:
        tmp = Path(folder)
        assert shutil.disk_usage(tmp).free > 550000000
        (tmp/'params.inc').write_text(parameters(args.card))
        binary = tmp/'certify'
        env = dict(os.environ, TMPDIR=folder, CLANG_MODULE_CACHE_PATH=str(tmp/'modules'))
        subprocess.run([os.environ.get('CXX','c++'),'-std=c++17','-O3','-fno-fast-math',
                        '-ffp-contract=off','-I',folder,ROOT/'src/certify.cpp','-o',binary],
                        check=True,env=env)
        for t in ([args.band] if args.band is not None else range(0,85,5)):
            assert shutil.disk_usage(tmp).free > 550000000
            subprocess.run([binary,tmp],env=dict(env,TL=str(t),TH=str(t+5)),check=True,
                           timeout=3300)
            for v in range(950,1050,10):
                name = f'{t}_{t+5}_{v}_{v+10}.txt'
                if (tmp/name).read_bytes() != (ROOT/'data'/name).read_bytes():
                    raise ValueError(f'nonidentical receipt {name}')
            print(f'confirmed {t} to {t+5} C',flush=True)
        if args.band is None:
            table(audit(tmp)[1])
if __name__ == '__main__':
    main()
