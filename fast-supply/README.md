# Fast supply motion during a read

**The same 150 ps read and 50 ps precharge stand a supply that moves by up to 25.5 mV peak to peak during each read, at up to 2 mV/ps in either direction, and across the whole 0.950–1.050 V range during precharge.** The motion may droop, recover and repeat, and an edge may fall anywhere, also across the start of a read or the observation.

**The price is the release error.** This is how far a bit line may still be from the supply when the next read starts.

| Precharge | Release error | What it costs |
|---|---:|---|
| G ≥ 60 mS, as before | below **7 mV** | The next read must accept 7 mV where the [earlier interface](../moving-supply/README.md) promised 3 mV. |
| G ≥ 60 mS, then ≥ 170 mS in the last 10 ps | below 3 mV | 17/6 times the minimum conductance for 10 ps. |
| G ≥ 60 mS, supply slope ≤ 0.50 mV/ps in the last 12 ps | below 3 mV | Fast edges must be kept out of those 12 ps. |

Every read may start from a line error of 7 mV, the first as well as all later ones.

## Compared with the earlier result

| Claim | Earlier | Here | With the release error |
|---|---:|---:|---|
| Slope up, swing ≤ 25.5 mV per read | 0.241 mV/ps | 2 mV/ps (≥ 8.29×) | 7 mV instead of 3 mV, or one of the other two prices |
| Slope down, swing ≤ 25.5 mV per read | 0.315 mV/ps | 2 mV/ps (≥ 6.3×) | the same |
| Slope up / down, swing ≤ 25.5 mV per read | 0.241 / 0.315 mV/ps | 0.50 mV/ps (≥ 2.07× / ≥ 1.58×) | **3 mV kept**, G ≥ 60 mS, edges anywhere |
| Motion in any 10 ps | 1.50 mV | 20 mV (13×) | 7 mV instead of 3 mV, or one of the other two prices |

With the earlier interface unchanged (3 mV, G = 60 mS, edges anywhere) large fast steps are not merely unproved but impossible in this model: a fall of 3.40 mV in 1.70 ps, or of 7.30 mV in 7.30 ps, just before release already leaves more than 3 mV.

This result adds to the earlier one and does not replace it. The earlier rules also allow tiny ripple of any steepness and slow drifts beyond 25.5 mV within a long read, keep storage errors below 345.001 mV, and offer a 10% widening of the line currents. None of these is claimed here.

## What is guaranteed

For any number of reads, with 1–4 rows at 5 mA or 1–8 rows at 10 mA:

* Observed from 150 ps on, the drop below the supply is under 30 mV on a line with only selected highs, and over 70 mV on a line with any selected low.
* Storage errors stay below 350 mV, hence on the right side of half the supply.
* Each line stays between supply minus 300 mV and supply plus 100 mV.

How far this is from the true limit is open. For a rise at 2 mV/ps ending at the observation, simulation finds failure near 30.0 mV and the proof excludes 33.8 mV. For the 7 mV release at 25.5 mV swing, simulated failure begins near 2.35 mV/ps up and 2.41 mV/ps down, and the proof excludes 2.47 mV/ps down.

## Assumptions

The [column model and protocol](../paper.tex) with the [instantaneous supply convention](../moving-supply/PROOF.md#instantaneous-model): 64 cells, one lumped 90–110 fF load per line, fixed temperature in 0–85 °C, fixed gate offsets within ±30 mV, and disturbances of at most 0.05 fC per storage node and 0.10 fC per line in any 10 ps. The supply is locally absolutely continuous. Its maximum minus minimum is counted on each read from release to the last observation, and may lie in a different part of the range on each read. A continuing solution is assumed to exist.

## Replay

With Python 3.9 or newer and Lean 4.19.0 on PATH (or its path in `LEAN`), from the repository root:

```sh
python3 -B fast-supply/check.py
```

This takes seconds. It checks the saved device bounds, the exact comparisons, the Lean proofs and deliberately false variants. With your own [PTM 45 nm bulk HP card](https://mec.umn.edu/ptm), `--card PATH --full` also recomputes all 54 device tables and 360 simulations and requires byte agreement (about 15 minutes, one process, tested with Apple clang on arm64). The short command trusts the saved tables. Only `--full` ties them to the device model.

* [PROOF.md](PROOF.md) is the argument, [EVIDENCE.md](EVIDENCE.md) says what is checked where.
* [Supply.lean](Supply.lean) holds the numerical inequalities. Device enclosures and the continuous argument are outside Lean.
* [second/](second/README.md) is a separately written simulator used to attack the claim. It broke no limit on 2,248 legal supply traces.

## Authorship

The proof, programs and text were produced with heavy use of AI systems. A second AI session, which had not written them, re-derived the proof by hand, repeated the full replay and wrote the second simulator. **No human expert or journal has reviewed this work.** Code and numerical results are under the repository's [MIT licence](../LICENSE), text under [CC BY 4.0](../LICENSE-TEXT.md). No transistor card is supplied.

## Limits

* It is a statement about a stated 45 nm charge model, not about silicon. Sensing is ideal and unloaded, the clamp follows the supply instantly, and wires have no resistance or delay.
* The area, peak current and switching injection of a precharge boost are not modelled.
* The largest storage bound ends less than 10⁻¹³ V below 350 mV, on an edge of the calculation grid. The strict inequality holds, but there is no spare margin in it.
* Simulations are evidence only. No search here shows that a worst case was found.
