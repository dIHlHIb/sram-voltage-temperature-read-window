# What is checked, and where

`python3 -B fast-supply/check.py` from the repository root does the following.

* It compares every source, table and result with `manifest.sha256`. Hashes catch accidental changes only.
* [receipts.py](receipts.py) reads the 54 device tables as exact fractions and checks the storage tests, the slope of every storage face together with its moving reference, and all current and charge caps. [compare.py](compare.py) repeats the line and restart comparisons for each row count from 1 to 8 and both extreme loads, and requires that a 27 mV swing, a 3 mV release and a 2.5 mV/ps slope fail.
* [Supply.lean](Supply.lean) checks the same comparisons from rounded caps in the Lean 4.19.0 kernel. The caps themselves are added as integer comparisons against the tables, 76 theorems in all. Only `propext`, `Quot.sound` and `Classical.choice` are allowed. Three false variants must be rejected.

A table value that is changed but still satisfies every cap passes the short command if its hash is changed too. Only `--full` detects that, by recomputing the tables from the card.

Outside Lean are the interval device calculation, the completeness of its enumeration, the reduction from traces to endpoint inequalities, the noise and first-contact arguments, and the existence of a solution. The arithmetic assumptions are those of the [parent guide](../EVIDENCE.md).

## Tables

| Files | Content |
|---|---|
| `tables/0.txt` … `83.txt` | Storage chart by lower temperature in °C. First 21 rows of levels at 950, 955, …, 1050 mV, then 23 rows for 0–22 ps after deselection (divide by 2²⁶), then bounds per 5 mV of supply |
| `tables/q*.txt` | Local chart of an unselected row, its leakage bounds by time and the compensation potential |
| `tables/e*.txt` | Drain-charge gradients of a selected high near the supply |
| `tables/no.txt`, `adverse.txt` | Hot off and selected devices, for the failures only |

Other endpoints are exact hexadecimal binary64 numbers. Face order is that of [read.py](../moving-supply/read.py).

The highest low-node endpoint is `0x1.6666666665f5dp-2` V at 75–80 °C. As an exact fraction it is below 7/20 by 9007/90071992547409920. The grid edge there was moved down by 10⁻¹³ V. The tile above it grew by the same amount, and device bins overlap by 10⁻¹¹ V, so no voltage is left uncovered.

## Simulations

[simulate.py](simulate.py) writes [trials.csv](trials.csv) and [crossings.txt](crossings.txt) with two solvers, the corrected [implicit one](../moving-supply/sim.cpp) and a [charge-space Runge–Kutta one](charge.cpp). Mode 3 stresses a high observation, 1 a low observation, ±4 a release. A supply ramp ends at the observation or the release. A nonzero period replaces it by a sinusoid. Voltages are in mV. Negative guard excess means inside the guard. These numbers are not part of the proof.
