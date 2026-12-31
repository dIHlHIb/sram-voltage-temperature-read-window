# Moving supply, same read clock

**Observe from 150 ps and precharge for at least 50 ps even while the
common supply moves anywhere in 0.950–1.050 V.** Either rule suffices
throughout the trace, including across reads.

* A locally absolutely continuous rail may rise at **0.241 mV/ps**
  and fall at **0.315 mV/ps** (bounds almost everywhere). Reduce the
  rise bound to **0.231** for the optional 10% line-current widening.
* A continuous rail may differ by **1.50 mV at most between any two
  times at most 10 ps apart**, with no slope limit. This also works
  with widening.

Under the [column model and protocol](../paper.tex) with instantaneous
rail tracking, assume a continuing solution, fixed 0–85 °C temperature,
fixed offsets, 90–110 fF loads and the original sliding disturbance
budgets. For any number of reads, enable 1–4 rows at 5 mA or 1–8 at
10 mA. Storage errors stay below **345.001 mV**. Each line stays
between supply minus 300 mV and supply plus 100 mV. During observation,
drop is below 30 mV for all selected highs and above 70 mV for any
selected low. Restart error is below 3 mV.

| Stress | Sufficient | Simulated crossing, approximate | Proved obstruction assuming existence |
|---|---:|---:|---:|
| Rise (mV/ps) | 0.241 | 0.337 | 100/228 |
| Fall (mV/ps) | 0.315 | 0.878 | 0.940 |
| Fast rise / fall (mV) | 1.50 | 2.122 / 2.284 | 2.32 / 2.32 |

These limits need not be sharp. The obstruction traces force at least
one required condition to fail. The simulations use different traces.
**Correction, 31 December 2026:** the first version of [sim.cpp](sim.cpp)
overwrote, at each low storage node, the gate charge of the opposite
inverter; with that charge restored all searches were repeated, every
crossing in this table is unchanged at the printed precision, and no
proved statement used the simulator.
See the [proof](PROOF.md) for the more general mixed rule, all hypotheses
and the scope of the checks. No solution existence or chip guarantee is claimed.

## Replay from the repository root

With Python 3.10+ and Lean 4.19.0 on PATH (or set LEAN to its executable), run

```sh
python3 -B moving-supply/replay.py
```

This checks the saved tables, exact comparisons, Lean kernel proofs
in Clock.lean and negative tests. For full device regeneration append
`--card /path/to/45nm_HP.pm` (C++17, tested with Apple clang on arm64).
Obtain the [PTM 45 nm bulk HP card](https://mec.umn.edu/ptm) separately.
The [parent parser](../regenerate.py) checks SHA-256
`0724eba9bb125061eeddb3f6b26936503b414cfd3d398d5330e643decc3d0f8b`
of the 95 selected parameter pairs in field order, independent of file
formatting. See [encoding and arithmetic](../EVIDENCE.md). No download
is automatic. Regeneration requires byte agreement, which can depend
on the compiler and floating-point environment.

Append `--simulate` with the card to repeat the numerical searches.
Append `--mathlib /path/to/mathlib4` with a prebuilt matching Mathlib
tree to check the additional real-variable lemmas. The replay uses
a temporary directory and requires no changes to the parent sources.
