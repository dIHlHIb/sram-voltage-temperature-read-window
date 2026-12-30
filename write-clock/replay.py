#!/usr/bin/env python3
"""Rebuild the write enclosures and Lean checks, using the repository's read receipts."""
import argparse
import hashlib
import os
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys
import tempfile
import time
import controls
import driver
import ledger

if not __debug__ or sys.version_info < (3, 10):
    raise SystemExit("Run with Python 3.10+ and assertions enabled")

root = Path(__file__).resolve().parent
read = root.parent
lean = os.environ.get("LEAN", "lean")
vs = [950, 1040, *range(960, 1040, 10)]
ts = list(range(5, 85, 5)) + [0]
rectangles = {(t, v) for t in range(0, 85, 5) for v in range(950, 1050, 10)}
card_sha = "c9ed2e513523c57a76912a35b2860cb85e4aaa3402b69757d84efa9cc2fb8410"


def check(cmd, **opts):
    return subprocess.run(list(map(str, cmd)), check=True, text=True, **opts)


def capacity():
    # Keep a 3 GB reserve and allow for the temporary build.
    if shutil.disk_usage(root).free < 3_050_000_000:
        print("Waiting for 3.05 GB of free space", flush=True)
        while shutil.disk_usage(root).free < 3_050_000_000:
            time.sleep(30)


def compile_cpp(name):
    cmd = [os.environ.get("CXX", "c++"), "-std=c++17", "-O3", "-fno-fast-math",
           "-ffp-contract=off", "-I", local, "-I", read/"src", root/(name+".cpp"),
           "-o", local/name]
    if sys.platform != "darwin":
        check(cmd)
        return
    # Run the Apple clang frontend and linker serially.
    script = check(cmd+["-###"], capture_output=True).stderr
    stages = [shlex.split(line) for line in script.splitlines() if line.lstrip().startswith('"')]
    assert len(stages) == 2 and "-cc1" in stages[0] and "-o" in stages[1], script
    temp = stages[0][stages[0].index("-o")+1]
    for stage in stages:
        check([local/(name+".o") if v == temp else v for v in stage])


def digest(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()


def pins(name):
    entries = {}
    for line in (root/name).read_text().splitlines():
        h, key = line.split()
        assert key not in entries
        entries[key] = h
    return entries


def reads():
    for name, h in pins("read.sha256").items():
        assert digest(read/name) == h, name
    check([sys.executable, "-B", read/"check.py"])
    import verify
    for t, v in sorted(rectangles):
        p = read/"data"/f"{t}_{t+5}_{v}_{v+10}.txt"
        r, _ = verify.unpack(p.read_text())
        assert r["idleHV"][0] >= verify.F("-.071") and r["idleHV"][1] <= verify.F(".101")
        assert r["idleLV"][0] >= verify.F("-.056") and r["idleLV"][1] <= verify.F(".056")
        assert max(map(abs, r["LI"]+r["HI"])) <= verify.F("1.7")


def generate(card):
    import regenerate
    assert digest(card) == card_sha, "Unexpected card bytes"
    (local/"params.inc").write_text(regenerate.parameters(card))
    print("Verified card and parameter pairs", regenerate.PIN, flush=True)
    compile_cpp("main")
    compile_cpp("tiny")
    check([local/"tiny"], env=dict(os.environ, TL="27", TH="27"))
    hashes = pins("receipts.sha256")
    assert set(hashes) == {f"{t}_{v}.{ext}" for t,v in rectangles for ext in ("txt","ports")}
    assert len(ts)*len(vs) == 170 and {(t,v) for t in ts for v in vs} == rectangles
    for t in ts:
        capacity()
        env = dict(os.environ, READ=str(read), OUT=str(local), TL=str(t), TH=str(t+5))
        # Each band is independent. Retry only if disk space forced an
        # interruption. Propagate a failed numerical test immediately.
        while True:
            with subprocess.Popen([local/"main", *map(str, vs)], env=env,
                                  stdout=subprocess.DEVNULL) as proc:
                start = time.monotonic()
                while proc.poll() is None:
                    if shutil.disk_usage(root).free < 3_010_000_000:
                        proc.terminate()
                        proc.wait()
                        break
                    if time.monotonic() - start > 3000:
                        proc.terminate()
                        raise TimeoutError(f"Temperature band {t}")
                    time.sleep(1)
                else:
                    if proc.returncode:
                        raise subprocess.CalledProcessError(proc.returncode, proc.args)
                    break
            capacity()
        for v in vs:
            for ext in ("txt", "ports"):
                key = f"{t}_{v}.{ext}"
                assert digest(local/key) == hashes[key], key
        print(f"Verified {t} to {t+5} C, all ten supply intervals", flush=True)
    print("All 340 numerical files matched", flush=True)


def facts():
    data=local
    rows={}
    for t in ts:
        for v in vs:
            p=data/f'{t}_{v}.txt'
            rows[t,v]=ledger.one(p,read)
    assert set(rows)=={(t,v) for t in range(0,85,5) for v in range(950,1050,10)}
    caps=driver.collect([data/f'{t}_{v}.ports' for t,v in rows])
    driver.verify(driver.limits)
    driver.verify(caps)
    margins=[driver.short(driver.caps(driver.inputs(data/f'{t}_{v}.ports'))) for t,v in rows]
    print('51 ps slack fC',*map(min,zip(*margins)))
    lows=('H','reserve','stored','bridge')
    summary={}
    for k in next(iter(rows.values())):
        bound=(sum if k in ('kept','contacts') else min if k in lows else max)
        summary[k]=bound(r[k] for r in rows.values())
        print(k,summary[k],next((p for p in rows if rows[p][k]==summary[k]),''))
    assert summary['stored']>=555 and summary['low']<=265
    assert summary['H']>=680 and summary['L']<=140 and summary['reserve']>=-320
    assert summary['bridge']>=2928
    return rows,caps

def formal(rows,caps):

    assert 'version 4.19.0' in check([lean,'--version'],capture_output=True).stdout
    prefix='import Schedule\nimport Drive\n'
    code=prefix
    proof='''def checks (p h l u v gap x : Int) : Prop :=
  SafePeak p ∧ h ≥ 680 ∧ l ≤ 140 ∧ u ≥ 555 ∧ v ≤ 265 ∧ gap ≥ 2928 ∧ x ≥ -320
instance (p h l u v gap x : Int) : Decidable (checks p h l u v gap x) := by
  unfold checks SafePeak
  infer_instance
'''
    code+=proof
    for (t,v),r in rows.items():
        code+=f"theorem box_{t}_{v} : checks ({r['peak']}) {r['H']} {r['L']} {r['stored']} {r['low']} {r['bridge']} ({r['reserve']}) := by decide\n"
        proof={}
        assert ledger.one(local/f'{t}_{v}.txt',read,proof)==r
        p,m,k,h=proof['peak_data']
        enter,limit=proof['primary']
        code+=f"theorem row_{t}_{v} : witness ({p}) {m} ({k}) ({h}) ({r['peak']}) ({enter}) ({limit}) := by unfold witness; decide\n"
        c=driver.caps(driver.inputs(local/f'{t}_{v}.ports'))
        code+=f"theorem clear_{t}_{v} : Drive.quickSetup {c['offRev']} {c['top']} {-c['bottom']} {c['dd']} {c['pay']} := by unfold Drive.quickSetup; decide\n"
    vals=' '.join(str(caps[k]) for k in 'offRev idle rest act recoil q pay near'.split())
    code+=f'theorem actualCaps : Drive.caps {vals} := by unfold Drive.caps; decide\n'
    code+='theorem portData : '
    code+=' ∧ '.join(f"({x} : Int) ≤ ({driver.limits[k]})" for k,x in caps.items())
    code+=' := by decide\n#print axioms actualCaps\n#print axioms portData\n'
    (local/'Facts.lean').write_text(code)
    os.environ['LEAN_PATH']=str(local)
    for src in ['Barrier','Schedule','Drive',str(local.relative_to(root)/'Facts')]:
        path=Path(src+'.lean')
        assert not re.search(r'\b(sorry|admit|native_decide|axiom)\b',path.read_text())
        check([lean,'-j1','-o',local/(path.stem+'.olean'),path])


def run():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("card", type=Path, help="local 45 nm HP model card")
    args = ap.parse_args()
    card = args.card.resolve()
    os.chdir(root)
    capacity()
    sys.path.insert(0, str(read))
    reads()
    global local
    with tempfile.TemporaryDirectory(dir=root) as tmp:
        local = Path(tmp)
        os.environ.update(TMPDIR=tmp, CLANG_MODULE_CACHE_PATH=str(local/"modules"))
        generate(card)
        capacity()
        controls.run(local, read)
        formal(*facts())
    print("PASS 170 closed rectangles, mixed schedule under the stated hypotheses")


if __name__ == "__main__":
    run()
