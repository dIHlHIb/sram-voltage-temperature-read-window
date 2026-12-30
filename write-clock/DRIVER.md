# Line proof for the instantaneous driver

Use clip(100(target−b),−3.3,3.3) mA into each line of voltage b. During a write, one target in the addressed column is 0.050 V and all others equal V. Select no row for 51 ps, provide the actual 30 ps plateau after up to 10 ps of rise and keep the drivers on through deselection. Switch all targets to V at complete deselection, within 4 ps of plateau end. Wait 65 ps with all rows off. Switching itself transfers no charge. The read clamp and precharge are separate. All times below for recharge start at complete deselection.

The constants below can be checked with driver.py, Drive.lean and the port rows of the receipts. The inequalities use independent worst caps. A continuous crossing argument uses closed prefixes, so every assumption about a line can be made up to its first violation. No estimate requires a voltage derivative.

**Integrated inequality.** On a segment separate the increment of each of 63 off drain charges into a line secant at fixed storage voltage and the remaining storage variation at fixed line. Their secants together with the external capacitance give a coefficient greater than 137 fF since each off slope is at least 0.76 fF. Pay for each storage variation by a bound on the absolute cross derivative times the entire intervening source span, separately in stored orientations. This costs at most 0.000450 fC per off device. For the remaining drain take the span of its charge, including the change of gate and the union with the off port. The whole cost is at most 1.75+63×0.000450+0.10 fC including line noise. The load rate costs at most 2.60+63×0.007+0.010 mA, strictly below saturation. Here the 63 remain in idle and after 30 ps of setup also in rest. For the one addressed row use the stationary outer hull, which contains the stored set and remains valid through recharge. The worst signs of segment endpoints can be used in either order.

**Guard.** Each high target starts within 3 mV. From a last crossing of 33 mV error to 50 mV the restoring current is saturated, and the 17 mV displacement costs more than the full endpoint budget above. On the low side the same test prohibits a rise above V+50 mV during preparation, including if starting the segment at V+33 mV. It prohibits a drop to zero from 17 mV, and a return to 100 mV after first reaching 83 mV. After the target changes back the line can start below 17 mV. To exclude a drop to zero then, start at the last 17 mV before the alleged zero, even if it was during setup. In this band both targets give saturated upward restoration. Use the union of the relevant selected drain enclosures through a command change. On any other column use one selected read drain with its 0.820 fF reference and its residual span ≤0.55 fC, 63 ready costs each ≤0.00005 fC and absolute draws ≤1.7 mA and ≤0.0015 mA respectively. This gives the same 17 mV guard, including while off.

**Setup.** The plateau calculation needs 80 mV even though the edges and outer test allow 100 mV. Here is why the same driver already supplies that tighter band. For each rectangle take the off reverse current bound R, charge maximum U at the initial line box, charge minimum B at b≥83 mV in rest, upper idle and rest drain slope D and per-device cross cost P. These are the fields offRev, top, minus bottom, dd and pay divided by one million. The first crossing of 83 mV cannot occur in the first 30 ps. It would require at least 137×0.864 fC versus at most 30×(3.31+64×0.007)+0.10+64×0.000450 fC.

Suppose 73 mV has not been reached at 51 ps. After first reaching 83 mV the sink is at least 2.3 mA, even if the line recrosses 83 mV. The time remaining is strictly below 0.88 ps by the first test below, since the net fall would be at most 10 mV. Without a crossing that time is zero. Thus relative to 3.3 mA the integrated loss is at most 0.88 fC. At 51 ps the terminal charge is at least B−0.010D by a line secant at the actual final storage voltage. Integrate from the initial line box. The second test precludes the miss.

    0.010(110+64D) + 0.10 + 64P < 0.88(2.30−0.01−64R)
    0.980×110 + 64(U−B+0.010D) + 0.10 + 0.88 < 51(3.30−0.01−64R)

The minimum slacks are 0.03380928 and 0.06217856 fC respectively. The tests are local to each rectangle. Combining all worst endpoints globally would waste margin. From 73 mV to 80 mV the sink is at least 2.3 mA. The selected drain on that suffix uses only its low band, including zero drive. This suffix starts after 30 ps since it must follow a visit to 83 mV. Its charge span is ≤0.820 fC and current magnitude ≤1.900 mA. Thus 0.820+0.10+63×0.000450 < 0.007×137 and 1.900+0.010+63×0.0019 < 2.3. This proves the upper barrier until deselection, including at 51 ps and at 53 ps. The zero barrier already follows from the 17 mV comparison. Only the other columns use two high guards. Off rows in this column share the discharged line and use the full off range.

**Recharge.** On the discharged line a never-visited lower threshold V−d implies saturated restoration throughout. Until 30 ps of recharge pay 0.206 mA for one recovering cell and 0.0019 mA per other cell. Then use the latter rate on all 64. Each initial drain charge is at least −0.036 fC. If d=0.290 is missed at 48 ps, each terminal ends at most at 0.720 fC. If d=0.033 is missed at 57 ps, the bound is 0.930 fC. In either case the net restored charge exceeds the possible change, including the 110 fF external load.

After a visit prior to 30 ps the full suffix cost allows a retreat. For the early-visit case avoid assuming a 170 fF slope at low voltage. If the line is below the threshold at 30 ps and fails to reach it again by 32 ps, take the last visit before 30 ps. On the suffix to 32 ps the controller supplies 3.3 mA. The net line increment would be negative. Even using the broad 1.75+63×0.000450+0.10 fC cost the rate for two ps already rules that out, since 2(3.29−0.206−63×0.0019) exceeds that cost. Otherwise a point at or above the threshold exists between 30 ps and its deadline. After 30 ps, the all-off secants cost only 0.10+64×0.000070 fC, buying less than 1 mV of retreat.

For either high excursion or any high-target line the prior 50 mV guard holds. From 30 ps on, within that band the slope including all drains is at most 170 fF. A persistent error beyond 33 mV would cost at most 0.017×170 fC in displacement and the all-off endpoint costs, insufficient for 2 ps of saturated restoration. This argument also handles the upper side of the previously discharged line if already above V+33 mV. Subsequent outward excursions from 33 mV cost less than 1 mV. Thus all lines satisfy the read guard from 48 ps and are within 34 mV from 57 ps.

**Restart.** From 57 ps use reference charge h(b) with every off source fixed at the midpoint of its own voltage hull. Its slope lies between 137 and 170 fF on this final band. The total residual at either endpoint has magnitude at most W/2, W=64×0.000070 fC. For either sign subtract W/2 from signed total charge relative to h(V). Its positive part is at most 170 times the voltage error of that sign. The effective restoring gain is at least 95 mS up to 34 mV. Integrate the scalar inequality with decay rate λ=95/170 over the last 8 ps, or from the last zero if later. The initial positive part is bounded by 170×0.034 fC. The line budget over this interval costs only 0.10 fC. Recovering the reference distance costs W. The result is

    170×0.034/80 + W + 0.10 + 64×0.0019/λ < 137×0.003.

Here exp(8λ)>80 follows from ten positive Taylor terms after the constant. The same argument applies to every later endpoint. The read release line box is therefore restored for arbitrarily long waits under the recharge law.

## High targets on other columns

The guard comparison above uses the original read line reference with
one potentially activated row throughout. Its 0.820 fF slope plus the
other 63 and the external load exceeds 137 fF. A drain's residual span
uses its own stored side, since its datum does not change. Both signs
of the exported selected current are checked. The read permanent
argument uses only the guard, which contains this 50 mV band. It also
covers a row at zero drive. This keeps the one selected comparison
valid even if a last crossing preceded activation.

By 16 ps after deselection every row in such a column is read ready.
For all arguments starting at 30 ps of recharge and later, use the
read ready bounds 0.0015 mA, 0.00005 fC and [0.76,0.93] fF. They fit
the restart comparisons above, including W/2 by fixing the source at
its stored rail. In the written column use the union of the rest and
return hulls with fixed source midpoints. The bound 0.000070 fC comes
from the whole hull and the full off drain domain, even when the
line has only just reached the first recovery threshold. The upper
slope of 170 fF is used only near supply. The post-57 ps estimate at
a later time uses its own last 8 ps. No new line noise budget is
granted at that time.
