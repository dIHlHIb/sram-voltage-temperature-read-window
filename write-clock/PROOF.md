# From one command to the next

## The induction statement

Fix one closed rectangle containing the actual supply and temperature and
keep it throughout the trace. Take the circuit, initial conditions, units,
device law and continuing-solution hypotheses of [§§2–5 of the read
paper](../paper.tex), with zero optional widening. Use one or more independent
64-cell columns sharing continuous word lines in [0,V]. Store arbitrary
bits. Each cell has its own six independent fixed gate offsets. Switch
controllers without adding charge. In particular no line or storage voltage
jumps at a change of chart, data label or command.

The assertion at each release is the conjunction of

* both line errors at most 3 mV in every column and all word lines off,
* the strict permanent charge inequalities in the read paper's primary
  chart for the current bits,
* the strict ready inequalities in its secondary chart (the final level
  row of the same read file), and
* the actual disturbance histories from power-up and the unchanged fixed
  parameters.

The histories and the sliding-window assumption concern physical terminals.
The signed high-node convention changes no disturbance magnitude. The
absolute budget runs unbroken even when roles change. At power-up the errors
are at most 0.25 mV at storage nodes and 3 mV on lines. The read certificate's
two start tests imply the two charge assertions there. The much smaller
power-up voltage box is unnecessary at later releases.

For reads follow §4 of the paper. Within a 204 ps slot take D=150 and
E=154 ps, then precharge for 50 ps. The observation test distinguishes a
line connected only to selected highs from one with at least one selected
low. All columns use the same set of selected rows. The read proof needs
the power-up box only to start its two charge comparisons. Its evaluation,
fall, 16 ps return and precharge comparisons then use exactly the release
assertion above. They also allow longer reads and precharge per §4.

For an idle slot keep every row off and use the read precharge law
G(t)(V−b), bounded measurable G≥60 mS, for 204 ps. The permanent and ready
comparisons persist while lines are guarded. To close the guard from a
3 mV start, use the off reference of §8. A last 10 mV excursion from
90 to 100 mV above V or 290 to 300 mV below V costs at least
138×0.010 fC. Endpoint costs including line noise are at most
0.10+64×0.00005 fC. Restoration supplies at least 5.4 mA in the inward
direction against 0.010+64×0.0015 mA. Thus the guard persists. The
precharge restart estimate of §10 applies with all rows already ready
and gives the 3 mV bound at the end. This also works for any idle of at
least 50 ps. Shorter padding after a write simply extends its recharge.

Write any datum to one bit. Use the [line controller](DRIVER.md).
All rows are off for 51 ps. The selected row enters [V−0.020,V] within
the next 10 ps, stays there for 30 ps, then returns to zero within 4 ps.
It may enter the band earlier and stay there through the scheduled
plateau. For a fixed clock use plateau [61,91] and finish deselection at
95 ps. Use the write targets through deselection and recharge for at
least 65 ps. Other rows remain off. The argument allows any continuous
edge in [0,V] of the stated duration and any longer plateau. An extra
2 ps of setup also works. We prove closure for this command below.

## Closed parameter cover

Use [v,v+10] mV for v=950,960,…,1040 and [t,t+5] °C for t=0,5,…,80.
Every adjacent pair shares its endpoint. Their products therefore cover
all 170 interiors, the seams and the four outside corners. The replay
requires exactly these keys in the read and write comparisons. It runs
a fresh executable for each temperature band, with both endpoints fed
to the device coefficients at initialization. A rail appears as an
interval or is canceled symbolically. A filename's lower endpoint
alone is never used as an approximation to V.

## Coordinates

Use physical node labels H,L in the desired orientation for the outer and plateau calculations. Put Q equal to the sum of device terminal charges and the 0.2 fF shunt contribution on each node. Use the negative sum of terminal currents as F. The gate of an inverter belongs to its input node. A p transistor uses normalized voltages V minus physical voltages, and negated terminal charges and currents. Include both closed exchange branches and the current tolerance from the read law. Use the [read arithmetic and Taylor assumptions](../EVIDENCE.md), with its unchanged temperature jets, device formulas and branch checks. Each receipt uses closed endpoints. All uses of units below are exact decimal rationals.

The write chart uses a *fixed* translation of Q. For inverter drain (respectively gate) use coefficients (a,b) = (−0.350,0.900) (respectively (1.400,−0.350)) in fF. In the normalized device enclosure first subtract aG+bD where G is the effective gate and D the drain. Do this **before** enclosing the centered form so that the derivative of the difference is used. Add back aG₀+bD₀ where G₀ has no offset and both nominal normalized voltages use the lower endpoint V₀ of the supply interval. Convert the result to physical sign. Compared to physical charge this adds −a times the physical gate offset and, only on p devices, (a+b)(V−V₀). For each access source add 0.460 times its physical gate offset. This offset is in the intersection of its fixed range and the effective gate bin minus the whole allowed physical command interval. All these shifts are constant, including across the falling edge. Call the result Z. Thus Z′=F+u. No derivative of a line, rail command or current injection is used. Exchanging the labels exchanges the entire coordinates.

The absolute chart uses 5 mV tiles in [−300,1370] mV on both nodes. For a normalized n voltage use the tile directly. For p the lower normalized endpoint is V₀ minus the top of the tile and the width increases by the width of the supply bin. Expand inverter gates for offsets in either polarity. Enumerate all consecutive pairs of normalized drain and gate bins, padding storage arguments by 2×10⁻¹² V. Cached inverter keys are injective and refer only to whole absolute bins, polarity and one temperature band. Port keys include source tile and both gate and drain endpoints. The WL-off drain domain [0,1.100] covers all phases of the written column while off. Active drives sweep common word-line intervals of up to 40 mV across [0,V], expanded by 30 mV on both ends for access gates. On the plateau the effective gate range starts at V₀−50 mV. Both drain bands are actual voltages. The gate bins and drain bins used in each hull are consecutive. No device is assumed monotone. Check finite ranges before integer conversion.

## Contact calculation

For each storage injection put A(t) equal to the maximum suffix integral up to t of |u|−0.005, allowing an empty suffix. Each complete 10 ps window contributes at most zero and a remainder costs at most 0.05. Subtract the running minimum of the primitive. Its variation on an interval is bounded by the primitive's variation there. Thus A is absolutely continuous locally, A′≥|u|−0.005 almost everywhere and 0≤A≤0.05. Never reset this history. For a line on any subinterval of length τ the bound is 0.10+0.010τ fC. These are inequalities on the same disturbances, including on overlapping intervals. No new disturbance is introduced by a second comparison.

Let d range over the 32 integer pairs of one-norm 8. Divide by 8 for the actual normals. With units of one millionth of a fC or mA, require d·Z−|d|·A < 8k. A step interpolates k to h≤k over 1/m ps. Stationary steps may have arbitrary duration. A rectangle can be relevant only if min d·Z ≤ 8(k+50000) for **all** directions. Extremize linearly over the outward integer intervals. Exclude any chart edge from retained tiles. On every retained record and direction with max d·Z ≥ 8h require

    max d·F + 40000 + 8m(k−h) < 0.

Indeed a first equality has a short left neighbourhood in which only closed records incident at that time can occur. This uses finiteness of the cover, continuity and inclusion of all branch limits. The derivative of the difference is strictly negative uniformly almost everywhere on that neighbourhood. Integrate to contradict arrival at equality. Stop at the first possible storage or line violation to justify simultaneous assumptions. The argument applies at a phase endpoint by finishing the earlier interval first. All voltage outputs are hulls of whole retained tiles.

`contract.hpp` proposes stationary levels and changes by comparing the charge ceiling with an inward rate. `proof.hpp` rechecks every table entry independently in 64-bit integer arithmetic and records the per-direction maxima. If no record reaches a face, its maximum can use a negative sentinel that passes the arithmetic test. In proposals, component bounds after each device and shunt grouping are at most 50 million in magnitude after rounding. Adding the port gives at most 100 million, a normalized numerator at most 800 million, within signed 32-bit range. Accepted levels have magnitude at most 50 million. Proposals have no authority over the tests.

## Write phases and both half selects

The read ready hulls exported as `idleHV` and `idleLV` fit [−71,101] mV
in V−H and [−56,56] mV in L. At entry the word lines are zero. Test
every off tile meeting this voltage box in its old orientation against
`idle`, using the entire drain range [0,1.100] V. The initial projections
are strictly inside even at zero history. The off stationary test preserves
`idle`. The off `settle` path contracts it into `rest` in 30 ps and the
off stationary test preserves `rest`. Thus all 64 rows are settled before
the earliest activation. No off-row proof requires a particular datum.

In the written column keep the other 63 rows in `rest`. For the addressed
row the stationary `outer` set contains `idle` both directly and after
interchanging the two node labels. Relabel all directions, charges and
histories together. The physical devices and their offsets stay attached
to their nodes. This covers either old bit, including a write of equal
data. The set covers the off preparation and both edges with the high
drain in [V−0.050,V+0.050] and the low drain in [0,0.100] when active.
The [driver comparisons](DRIVER.md) sharpen the latter to [0,0.080].
On the plateau apply `write` for exactly 30 ps at the recorded subdivision.
Then `end` holds even for a longer plateau. The high is at least
max(0.680,V−0.320) V and the low at most 0.140 V.

The stationary `stored` set contains `end`, `idle` and `rest`, and lies in
`outer`. It proves H≥0.555 V and L≤0.265 V throughout fall and recharge.
The other 63 rows meet these bounds also during setup and activation
by their own idle and rest tests. Opposite bit orientations on the two
lines can be mixed in any proportions. Bounds for an off drain include
both source hulls and the full line range, with each cross cost computed
within its own orientation. Thus there is no assumption that all
unselected bits match the addressed bit or each other.

### Matching the read coordinates

Set time zero here at complete deselection. All rows of this column
are in `stored` in their correct orientations. Run `recover` for 30 ps
and keep the stationary `return` set thereafter. The hull at 24 ps
is computed from all off records retained at the level reached then.
It remains valid by nesting, including after the last step. This hull
fits strictly within the read mesh. The original off path continues
to prove the spatial restriction independently of the next computation.

On this hull run an overlapping 24 ps comparison in read coordinates.
For node index i=0,1 let sᵢ=−1,+1 respectively, Cᵢ the signed inverter
and shunt charge from `Core(5,true)` including its translation, and
Rᵢ the exact binary64 access reference of `Cell` in
[the read source](../src/column.hpp). Let qᵢ be the **physical**
access-source charge. The primary read coordinate is

    zᵢ = Cᵢ + sᵢ (qᵢ − Rᵢ).

The new comparison uses sᵢ zᵢ and the corresponding signed flow.
`handoff.hpp` calls `grid.port(..., false)` to union the raw access
leaves before any write translation. In particular **no** term
0.460 times gate offset survives in qᵢ. For each read source tile
include every intersecting absolute source bin and both drains anywhere
in [0,1.100] V. The read reference is recomputed by the same midpoint
expression on the same rectangle. It stays fixed for every command.

Choose initial levels strictly above every projected charge on this
hull. No history credit is needed for entry. The auxiliary table's
dummy spatial indices supply no voltage test. At 48 ps the final levels
are below the primary levels by at least 0.002928 fC. For each read
normal (a,b) compare the auxiliary normal (−a,b) with the first
`levels` row in the matching read file, rounded down in micro-fC and
cross-checked against its exact dyadic value. The absolute normal
and the histories are identical. This gives strict primary membership.

By 48 ps both drains are in the read guard [V−0.300,V+0.100] and
remain there. Now the permanent test applies. At zero word-line drive
the read proof transfers **every** retained primary tile to its
secondary chart and contracts for 16 ps. Thus by 64 ps ready also
holds. The line restart test gives 3 mV by 65 ps and at any later
release. None of these inferences assumes a return to the physical
power-up box.

### Other columns and iteration

Every other column keeps both high targets. The read permanent test is
local to the voltages and word lines in its guard. It permits this row
selection with any offsets and data, independent of how the drain
voltages are produced. The line proof keeps both drains inside that
guard. Hence rail errors stay below 340.001 mV, including in the
activated row. Unselected rows remain ready. The one selected row is
ready within 16 ps after deselection. The off restart comparison applies
there too, using the **read ready** port costs, as detailed in DRIVER.md.

Each conclusion is obtained on closed prefixes up to the first possible
failure of a line or storage assumption. Strict exclusion of contact
precludes simultaneous exits. Updating just the addressed bit yields
the entire release assertion again. Induction covers every finite
command list, with arbitrary choices of data and addresses. Positive
minimum slot lengths exclude finite accumulation. Every finite time of
an infinite schedule belongs to such a prefix.
