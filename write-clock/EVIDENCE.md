# Verification and scope

The [main command](README.md#replay) is offline. Use `CXX` or `LEAN`
to select executables if needed. Use Python with assertions enabled
and a writable checkout. Testing used Apple clang on arm64 and Lean
4.19.0 with Init. Byte equality can depend on platform arithmetic.
The working directory for generated files is temporary. The replay
keeps a 3 GB free-space reserve. It waits for 3.05 GB before each
band and retries an interrupted band if free space falls below 3.01 GB.

## Inputs and computation

The [read evidence](../EVIDENCE.md) defines the interpretation of the
card, including the 95 binary64 parameter pairs with digest
`0724eba9bb125061eeddb3f6b26936503b414cfd3d398d5330e643decc3d0f8b`.
The replay verifies both raw card bytes and the parsed digest. It uses
the same real law, branch conventions, temperature intervals, current
tolerance, outward binary64 arithmetic and Taylor allowances. Assume
the platform conditions and derivative identities documented there.
Use closed joint terminal-current tuples as in §3 of the read paper.

* `read.sha256` pins read sources and manifests. The repository's
  `check.py` audits the existing read exports. The read theorem and its
  device enumeration remain premises. This replay rebuilds the primary
  inverter chart for the transition, without regenerating all reads.
* `boxes.hpp` constructs the write enclosures. `contract.hpp` proposes
  levels. `proof.hpp` retests every record with 64-bit projections on
  the same enclosures. `main.cpp` checks the phase connections.
  `handoff.hpp` switches to physical access charge and compares against
  the exact read reference. `drive.hpp` supplies the line bounds.
* `receipts.sha256` identifies 170 regenerated storage tables and 170
  port tables. The tables are built from scratch. The digests detect
  changes and do not prove an enclosure. `ledger.py` checks the level
  chains, relabeling, timing, contact maxima, voltage hulls and exact
  primary levels. `driver.py` uses fractions. `controls.py` changes
  seven inequalities or inputs in memory and requires rejection without
  relying on hashes.

Storage rows hold 32 integer levels in millionths of a fC. Initial
projections have denominator eight in those units. A test row lists
the retained count, contact count, H and L endpoints in mV, reciprocal
step length and 32 flow maxima with that same denominator in millionths of a mA.
A direction without a possible contact uses −1000000000. Port rows
give four lower/upper pairs in millionths of the indicated units for
drain current, drain charge, drain slope and cross cost. The last pair
is zero where unused. The rest hull includes both settled and returned
states. The two 51 ps setup slacks are at least 0.03380928 and
0.06217856 fC. The smallest margin to the primary read levels is
0.002928 fC at 35–40 °C and 1.020–1.030 V.

## Lean and the remaining assumptions

`Barrier.lean` proves conditional contact, relabeling and composition.
Instantiate its level with eight times each saved integer, its flow with
the saved numerator, cap with 400000 and rate with 40000. The physical
unit per integer is one eighth of a micro-fC or millionth of a mA. `Schedule.lean`
proves the maximum implication, origin and sign lemmas, and induction
given closure for read, write and idle. `Drive.lean` checks scalar
comparisons and the exponential estimate. Generated `Facts.lean` checks
the critical contact witness, minimum handoff comparison, voltage
bounds and local setup inequalities for each rectangle, plus port caps.
It uses kernel reduction.

Constructing the device intervals, enumerating records, computing extrema
and identifying them with Lean inputs are external. So are the continuous
hypotheses in `Segment.first` and `Segment.before`, the history construction,
line integrations, command closure for the actual circuit and solution
existence. The programs and analytic proof together give a conditional
model result.

## Why the power-up box is stronger

At 1 V, 27 °C and zero offsets, consider two continuing extensions of
one noiseless prefix. During the last 0.0001 ps of recharge inject
+0.05 fC or −0.05 fC uniformly on a low storage node, then use zero
disturbance. Both meet every window budget. The two component cutoffs
in `boxes.hpp` bound the absolute device flow there by 100 mA. Thus
the terminal low charges separate by at least
0.10−2×100×0.0001 = 0.080 fC. If both ended in the 0.25 mV power-up
box with line errors within 3 mV, `tiny.cpp` would put both unshifted
charges in one interval narrower than 0.010 fC. This contradiction
requires the two continuing extensions. It is no assertion that the
model always admits such extensions.

## Optional point experiment

```sh
python3 -B write-clock/simulate.py /path/to/45nm_HP.pm
```

This uses the same device formulas specialized to scalar arithmetic
with the smooth core at the optional cutoff. Both methods balance
charge at each step by a Jacobian solve. They share the device code.
The runs prescribe line voltages, omitting the finite controller and
the coupled column dynamics.

Use five supplies spaced by 25 mV and temperatures 0, 27, 45, 65 and
85 °C. Each of 64 sign masks chooses ±30 mV shifts on H n, H p, H access,
L n, L p and L access in increasing bit order. H names the desired high.
Start opposite for a write and aligned for a same-row half select.
During 1 ps with the row off, ramp the lines to V−50 mV and either
100 mV or V+50 mV. Rise in 0.01 or 10 ps, hold at V−20 mV (V for half
selection) for 30 ps and fall in 4 ps. Use constant adverse node
disturbances of 0.005 mA. For masks 3 and 35 respectively also test
1 ps bursts at 0.050 mA every 10 ps at four phases on the plateau
and zero outside. Trapezoidal current uses 0.1 ps steps. These masks
also use 0.025 ps trapezoidal and explicit steps. The quick rise takes
one step.

The 7,800 runs gave no sampled deadline or half-select sign miss.
The latest sampled 680/180 mV crossing estimate was 20.9 ps and the
highest sampled half-select low was about 267.5 mV. Crossing estimates
round to an integration step. Neither a worst continuous trajectory
nor a required clock follows from this experiment.
