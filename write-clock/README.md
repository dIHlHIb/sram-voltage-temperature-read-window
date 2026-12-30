# A fixed write clock for mixed SRAM operations

**Write one bit in 160 ps. Use a 204 ps slot for any sequence of writes,
reads and idle slots.** This holds at every **fixed** 0.950–1.050 V and
0–85 °C, including the endpoints, for continuing solutions of the
[read model](../paper.tex), a 45 nm transistor model and not silicon.
No reset is needed between commands. See the [limits](#limits).

| Operation | Timing in ps |
|---|---|
| Write | 51 setup, 10 rise, 30 at the top, 4 fall, at least 65 recharge |
| Read | Observe at 150, 4 fall, at least 50 precharge |
| Idle | All rows off, read precharge for 204 |

Keep recharging for the extra 44 ps of a padded write. The instantaneous
write driver delivers 100 mS times target error, clipped at ±3.3 mA.
One line targets 50 mV, the others target supply. At deselection every
target becomes supply. Reads use the [original clamp](../paper.tex)
for 1–4 rows at 5 mA or 1–8 at 10 mA.

**Certified under the model.** By 91 ps the addressed high is at least
680 mV and the low at most 140 mV. Through fall and recharge the bounds
are 555 and 265 mV. Other rows of that column keep their bits. Other
columns, including the selected row, keep both storage errors below
340.001 mV. At the next release both read charge conditions hold, and
every line is within 3 mV of supply. The [proof](PROOF.md) and
[line comparisons](DRIVER.md) specify the exact protocol.

Use 64 cells per lumped column, 90–110 fF plus drains per line, 0.2 fF
per node, fixed independent gate offsets within ±30 mV and unloaded
sensing. Start in the read paper's power-up box. Disturbance magnitudes
integrate to at most 0.05 fC per node and 0.10 fC per line in every
sliding 10 ps, including across commands.

## Replay

From the repository root with Python 3.10+, a C++17 compiler and Lean
4.19.0 on PATH, run

```sh
python3 -B write-clock/replay.py /path/to/45nm_HP.pm
```

Supply the local [PTM 45 nm HP card](https://mec.umn.edu/ptm/) with SHA-256
`c9ed2e513523c57a76912a35b2860cb85e4aaa3402b69757d84efa9cc2fb8410`.
The card is not distributed. The replay waits until 3.05 GB of disk
space is free. The [evidence guide](EVIDENCE.md) explains
what the offline replay regenerates, the read inputs it trusts and the
limits of the Lean proofs.

## Limits

* **A model, not silicon.** The result concerns one specified 45 nm
  compact-model law with lumped lines and ideal instantaneous drivers.
  Nothing here was measured, and it is no guarantee for a chip.
* **Simulation only: a prescribed 100 mV low line.** Holding the low line
  at 100 mV gave no sampled miss of 680/180 mV at 30 ps. That is a point
  experiment and no proof. The proof relies on an 80 mV bound derived for this driver and
  does not establish the wider prescribed-line contract.
* **Not covered:** driver lag, resistance along a line, moving rails,
  changing temperature, a loaded sense amplifier, the optional read
  current widening, yield or optimal timing. The
  [moving-supply result](../moving-supply/README.md) covers reads only
  and cannot be combined with this one.
* **Assumed:** continuing solutions exist, and the read theorem with its
  device enclosures holds. Lean checks conditional contact, timing and
  composition statements. Device arithmetic, record enumeration and the
  continuous argument remain outside Lean.

## Prior work and review

[SRAM reachability under variation](https://mason.gmu.edu/~spudukot/Files/TCAD14.pdf)
and the [earlier 1 V, 27 °C write study](https://github.com/dIHlHIb/sram-write-cycle-device-margins/tree/f958d9c9097e5856738df799c8d2fe1decbb8ebb)
precede this extension. We use the earlier instantaneous driver and
adapt its MIT-licensed contact and sequence arguments. The contribution
is the fixed write timing over the full [read window](../README.md)
and the transition back to repeated reads. No priority claim.

AI-produced proof, code and text. No human review.
[MIT](../LICENSE) covers programs and numerical results.
[CC BY 4.0](../LICENSE-TEXT.md) covers text.
