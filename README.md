# One read clock for a closed supply and temperature range

**dIHlHIb** · [Paper](paper.pdf) · [TeX](paper.tex) · [Evidence guide](EVIDENCE.md) · [Citation](CITATION.cff)

**One read clock serves a modelled 64-cell column at every fixed supply from 0.950 to 1.050 V and every fixed temperature from 0 to 85 °C.** Observe each line from 150 ps after release, then precharge for at least 50 ps, for any number of reads of any data. Enable 1–4 rows with 5 mA per line or 1–8 rows with 10 mA. A line connected only to selected highs is then above the supply minus 30 mV and a line with any selected low is below the supply minus 70 mV, so a threshold at the supply minus 50 mV has **more than 20 mV to spare on either side**. Every cell keeps its bit. This is proved for continuing solutions of the model. Its assumptions are under [Scope](#prior-work-and-contribution) and [Limits](#limits).

**[Moving supply](moving-supply/README.md)** extends the same 150 ps observation and 50 ps precharge clock to continuous rail motion. Sufficient limits are 0.241 mV/ps up and 0.315 down for locally absolutely continuous traces, or at most 1.50 mV between any two times at most 10 ps apart. With the optional 10% line widening the rise limit is 0.231 mV/ps. The extension has its own storage bound of 345.001 mV and its own replay.

**[Fast supply motion](fast-supply/README.md)** lets the supply move by up to 25.5 mV peak to peak during each read at up to 2 mV/ps in either direction, on the same read and precharge clock. The price is the line error at the next release: 7 mV instead of 3 mV, or a stronger or quieter end of the precharge. The extension is AI-produced and has had no human review.

**[Fixed write clock](write-clock/README.md)** adds a 160 ps single-bit write over the same fixed window. A 204 ps slot permits writes, reads and idle in any order under the stated model assumptions. The extension is AI-produced and has had no human review.

## Prior work and contribution

[Steady-state verification](https://doi.org/10.7873/DATE.2013.294), [SRAM reachability under mismatch](https://mason.gmu.edu/~spudukot/Files/TCAD14.pdf) and [timing yield across voltage and temperature](https://arxiv.org/abs/2202.11941) address related questions. The [earlier column certificate](https://github.com/dIHlHIb/sram-hold-charge-certificate/tree/42059ab5d74a48a472661ff6e4058106f830a51f/capacity) treats the lumped circuit at 1 V and 27 °C. Its [companion paper](https://github.com/dIHlHIb/sram-hold-charge-certificate/tree/42059ab5d74a48a472661ff6e4058106f830a51f/paper) also studies two-tap circuits. At that same operating point the [write-cycle and device-margin study](https://github.com/dIHlHIb/sram-write-cycle-device-margins/tree/f958d9c9097e5856738df799c8d2fe1decbb8ebb) treats writing and the sensitivity of read guarantees to wider line-current intervals. Its revised lumped designs already allow 10% line widening.

This extension gives one sufficient read schedule for a lumped 64-cell column over **every fixed supply from 0.950 to 1.050 V and every fixed temperature from 0 to 85 °C**, including endpoints. We keep the earlier lumped loads of 90–110 fF per line plus drain charges and change the clamp and timing. The original paper covers reads only. The proof uses 170 closed parameter rectangles, two fixed charge references per operating point and a new comparison for restart. We make no priority claim.

**Scope.** Assume a continuing solution of the specified 45 nm charge law. Keep supply, temperature and all gate offsets (within ±30 mV) fixed for the whole trace. Start within 0.25 mV at the storage nodes and 3 mV on the lines, with word lines off. In every sliding 10 ps, including across reads, the integral of disturbance magnitude is at most 0.05 fC per node and 0.10 fC per line. Lean proves conditional contact and clock implications. The contact lemma assumes a 350 mV low edge. Device arithmetic, the sharper storage bound, continuous dynamics and the link from the data to Lean remain external.

| Enabled rows, any data | Evaluation source cap per line | Observe from release | Precharge after deselection |
|---|---:|---:|---:|
| 1–4 | 5 mA | 150 ps | at least 50 ps |
| 1–8 | 10 mA | 150 ps | at least 50 ps |

Under the [paper's hypotheses](paper.pdf), both storage errors stay **below 340.001 mV**. Throughout the observation interval, a line connected only to selected highs exceeds the supply minus 30 mV. Any selected low puts it below the supply minus 70 mV. Precharge returns each line to within 3 mV of supply for another read. The earlier 355 mV tile at 1.049 V and 85 °C was a consequence of the enclosure. It supplied no trajectory reaching that voltage.

Use the specified instantaneous two-branch clamp with 60 µA keeper and sink, a separate precharge conductance of at least 60 mS, 90–110 fF of external capacitance on each line and unloaded observation. Selected word lines must enter the top 20 mV by 10 ps and remain there through the observation interval. Complete deselection within 4 ps of its end. Keep the word lines off and precharge active from full deselection until the next release. The 5 and 10 mA caps apply through deselection. **Precharge may draw more.**

## Replay

From this directory in a clean copy, run

```sh
python3 -B check.py
```

Python 3.10 or newer suffices. Keep assertions enabled. The command has no external dependencies or downloads. It checks the saved enclosures as inputs, checks the rectangle filenames and all 32-direction level formats, replays five old exclusion chains, computes the extrema and 12 comparisons with exact fractions, and tests five changes that must fail. The digest binds filenames to saved bytes. The reduction takes each rectangle from its filename. It assumes the interval generator covered that rectangle, since the contents alone do not identify it. The circuit argument is on paper. The check prints the exact low-node endpoint in volts. For eight rows and the optional 10% line widening, the worst source and restart margins exceed 0.964 mA and 0.040 fC. See [EVIDENCE.md](EVIDENCE.md) for separate full device regeneration with local model parameters and a clean Lean build.

## Limits

* The theorem assumes a continuing solution of the specified charge law. It covers repeated reads with fixed mismatch, fixed rails, fixed temperature and persistent sliding budgets. The [separate extension](moving-supply/README.md) covers specified supply motion. The read paper and moving-supply extension exclude writes. The [write proof](write-clock/PROOF.md) uses fixed rails. These results exclude changing temperature, delay, resistance along the line, a loaded sense amplifier, manufacturing yield and hardware guarantees.
* **This column does not connect to the hold and comparator results into one read chain.** It gives voltages on unloaded lines, the [hold certificate](https://github.com/dIHlHIb/sram-hold-charge-certificate) needs the word line off, and nothing here establishes the held inputs and precharged drains that the [comparator certificate](https://github.com/dIHlHIb/voltage-time-comparator-certificate) assumes, so no path from a stored bit to a latched decision is proved.
* The extra 10% applies to raw and joint current bounds in the line argument only. The storage law, charge, clamp, budgets and shunts remain fixed.
* The rapid check trusts the device exports. The optional C++ calculation performs the storage enumeration. The [evidence guide](EVIDENCE.md) lists the exact Lean premises.

## Authorship and reuse

The proofs, programs and text were produced with heavy use of AI systems. Independent AI reviews re-derived the storage and line arguments and checked the underlying calculations. No human expert or journal has reviewed this work.

[MIT](LICENSE) covers the code and numerical results. [CC BY 4.0](LICENSE-TEXT.md) covers the text. This work adapts the MIT-licensed column programs linked above. No transistor card, parameter table or simulator implementation is supplied.
