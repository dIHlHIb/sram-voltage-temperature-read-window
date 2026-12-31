# A second simulator, written to break the claim

These programs share no code with the rest of the repository. The device law was transcribed again from the published formulas. It agrees with the other transcription to 10⁻¹⁵ fC and mA. Every group of rows has its own data, six offsets, word line and disturbances.

```sh
c++ -std=c++17 -O2 -ffp-contract=off fast-supply/second/attack.cpp -o attack
./attack CARD known
./attack CARD search 20261231 1415 0 random.csv
./attack CARD climb 20261231 GOAL 160 random.csv SEED climb.csv
./attack CARD full 777 24 full64.csv
```

`known` repeats the counterexamples. `search` draws random legal traces of two or three reads. `climb` mutates the worst of them toward one limit (goal 0 high, 1 low, 2 the 7 mV release, 3 the 3 mV release, 4 storage, with seeds 11, 14, 12, 13, 15 and 170 steps for goal 0). `full` gives all 64 rows different settings. Every trace is first checked against the hypotheses by a separate function.

| Quantity | Worst of 2,248 traces | Limit |
|---|---:|---:|
| High drop | 25.95 mV | below 30 mV |
| Low drop | 110.08 mV | above 70 mV |
| Release error, G ≥ 60 mS | 6.15 mV | below 7 mV |
| Release error, 3 mV options | 2.56 mV | below 3 mV |
| Storage error | 259.2 mV | below 350 mV |

Of the 1,415 random traces, 285 have a supply edge running across a release, 516 across 150 ps and 430 across the last observation. The counterexamples hold: a fall of 3.40 mV in 1.70 ps leaves 3.140 mV at release, and 7.30 mV in 7.30 ps leaves 3.132 mV.

`faces.cpp` samples the storage chart with the same device law, using the exact slope of the moving reference. In four temperature bands no sampled contact drifted outward. Sampling proves nothing by itself.
