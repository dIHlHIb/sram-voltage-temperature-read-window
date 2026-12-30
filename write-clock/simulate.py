"""Optional point experiments with prescribed bit lines. No certificate inputs."""
import argparse
import os
from pathlib import Path
import sys
import tempfile

import measure
import replay

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("card", type=Path)
    card = parser.parse_args().card.resolve()
    root = replay.root
    os.chdir(root)
    sys.path.insert(0, str(replay.read))
    import regenerate
    assert replay.digest(card) == replay.card_sha
    replay.capacity()
    with tempfile.TemporaryDirectory(dir=root) as tmp:
        folder = Path(tmp)
        replay.local = folder
        os.environ.update(TMPDIR=tmp, CLANG_MODULE_CACHE_PATH=str(folder/"modules"))
        (folder/"params.inc").write_text(regenerate.parameters(card))
        replay.check([sys.executable, "-B", root/"scalar.py", replay.read, folder])
        replay.compile_cpp("sim")
        data = folder/"sim.csv"
        with data.open("w") as out:
            for t in [0, 27, 45, 65, 85]:
                for n, implicit, full in [(10,1,1), (40,1,0), (40,0,0)]:
                    replay.check([folder/"sim", n, implicit, full],
                                 env=dict(os.environ, TL=str(t), TH=str(t)), stdout=out)
        measure.report(data)

if __name__ == "__main__":
    main()
