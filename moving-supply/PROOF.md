# Read certificate for a moving supply

## Statement

Use the real-valued model and all hypotheses of §§2–4 of the starting
[paper](../paper.tex),
with the following change. The common supply is continuous in [0.950,1.050] V.
Rail references, ideal sources and bodies, the controller and word-line
inequalities use its instantaneous value. Temperature in [0,85] °C, the 384
gate offsets, loads and bits are fixed. Take any continuing solution, with
continuous voltages and locally absolutely continuous terminal-charge sums
as specified there. All intervals below include their endpoints.

In V, ps, mA, fC, fF units put v = 0.000241, or 0.000231 if allowing the
paper's optional 10% outward widening on line-side current supports. In the
latter case use that contract on the raw and joint supports used **here**,
including the new idle compensation. The same charge law and storage flows
must hold. There is no assumption that widening individual device currents
independently would preserve these conditions.

For every pair of times s ≤ t with h = t−s require

    V(t)−V(s) ≤ 0.0015 + 0.985 v h
    V(s)−V(t) ≤ 0.0015 + 0.000315 h.

In the portion of each precharge from its 22nd ps onward require either

1. |ΔV| ≤ b + r h on that portion for some b,r ≥ 0 with b+r/0.36 ≤ 0.00154, or
2. |ΔV| ≤ 0.0015 whenever h ≤ 10 there.

These conditions include the simple asymmetric slope rule −0.315 ≤ V′ ≤
0.241 mV/ps (upper endpoint 0.231 with widening) for locally absolutely
continuous V. For the rise, min(0.1,v h) is below the stated affine function
by splitting at v h = 0.1. They also include a sliding oscillation of 1.5 mV
per 10 ps on the entire trace, since subdivision gives 0.0015 ceil(h/10),
at most 0.0015 + 0.00015 h. This admits arbitrary continuous ripple within
that oscillation. Bounding total variation per 10 ps by the same amount
is sufficient. A derivative bound almost everywhere alone would require
extra regularity.

**Conclusion.** Preserve both schedules (1–4 rows at 5 mA, 1–8 at 10 mA),
all durations D ≥ 150, observation [150,D], fall by D+4, G ≥ 60 and
precharge ≥ 50. Both storage errors have magnitude below 0.345001 V, hence
below 0.35 and below half supply. The original 0.340001 bound is not claimed.
Each line stays within [V−0.30,V+0.10]. Throughout observation the drop
d = V−b_line is <0.030 with all selected highs and >0.070 with any selected
low. At the next release |d| < 0.003. Inputs are the original ±0.25 mV
storage and ±3 mV line initialization, ±30 mV device offsets, continuous
word lines with [V−0.020,V] plateau from 10 to D, and sliding absolute
charge budgets 0.05/0.10 fC per storage node/line in every 10 ps. There
is no bound on the number of cycles. Existence and hardware fidelity are
assumptions, not conclusions.

### Instantaneous model

Take ground as fixed. An inverter p device uses the normalized triple
(V−drain, V−gate−offset, 0) and negated terminal charges and currents.
An inverter n device uses (drain, gate+offset, 0). Its opposite node
drives the gate. Access n devices use (line, WL+offset, storage) relative
to ground. Exchange is internal to the law. Keep the physical junctions
on their respective terminals. Charges use actual voltages. Only currents
admit the specified storage-input perturbations and joint convex choices.

The 0.2 fF storage shunts go to ground. On a line with external load E,
Q = E b_line + Σ Q_D, with all 64 drains at their actual controls.
Use d = V(t)−b_line in **both** terms of
clip(6d,−0.060,0.060) + clip((M−0.060)(d−0.11)/0.04,0,M−0.060)
through fall. Switch to G(t)d at full deselection without injection.
Here M is the evaluation rating and E denotes capacitance throughout
this proof. The parent's time of full deselection is denoted by τ.
G is bounded measurable, each word line stays within [0,V(t)] and the
unselected lines remain off. Offsets are added after choosing the legal
word-line waveform. Neither the moving voltage reference nor the
controller switch changes the charge balance law.

## Moving faces

Write X for the two signed physical storage charges (negative high,
positive low), X′ = F+u. For each component use the starting paper's
history A = max over suffixes of ∫(|u|−0.005). The primitive minus its
running minimum is locally absolutely continuous, with A′ ≥ |u|−0.005
almost everywhere. Splitting at multiples of 10 ps proves 0 ≤ A ≤ 0.05.
It continues across every chart and protocol change. The 32 normals p of
the paper have unit one-norm. For fixed temperature band and offsets each
chart uses z = X−R(V), and level K_p(V) plus a possible contraction offset
linear in elapsed time during a one-ps step. Put g(t) = p·R(V(t))+K_p(V(t))
for the supply-dependent part. If its Lipschitz constant in V is m, use

    W(t) = sup_s [g(s) − 0.000315 m |s−t|].

Extend the rail constantly beyond trace endpoints. Then 0 ≤ W−g ≤
0.0015 m and W has Lipschitz constant 0.000315 m. This follows by taking
the term s=t, applying the two-time bound to every term, and using the
triangle inequality. The auxiliary function need not be implemented by
the controller. This construction avoids differentiating the actual rail.

Maintain p·X − |p|·A ≤ W plus the contraction offset. At or before first
contact on a closed record, min p·z is at most the larger nominal endpoint
level plus H. At contact max p·z reaches the smaller endpoint level.
Here H bounds 0.05 + 0.0015 m. On any such contact require

    max p·F + D0 + (one-ps level decrement) < 0

where D0 bounds 0.005 + 0.000315 m. For the primary chart the decrement
is zero and the two endpoint levels come from supply interpolation. For
the other charts the levels are common across supply and the endpoints
are successive times. Finite closed records and continuity ensure that a
short enough left segment uses only records incident at contact. Their
strict drift bounds apply there, also to convex joint current choices.
Integration against the history and W inequalities contradicts arrival
from inside. At a contraction knot the preceding step includes the endpoint.
Excluding exterior tiles and checking line guards up to a common first
exit handles simultaneous contacts. Screening uses the larger nominal
levels on **all** faces. It never requires the rail to have stayed in one
slab during a read. In particular the cone at each time is indexed by
a fixed face, temperature band and row. Its supremum uses the entire
trace. In a return chart only the time offset changes at a one-ps knot,
so both sides use the same W there. The primary chart persists even
when an auxiliary chart is started or retired.

## Recomputed records and reference derivatives

The main proof uses 17 closed 5 °C intervals crossed with 20 closed 5 mV
slabs. Calculations retain the original device formulas, directed enclosures,
5 mV storage mesh, inward and access signs, two-order path integrals and
gate-pair coverage. The exact device-law interpretation, elementary function
error arguments and arithmetic assumptions are those of the starting
repository's EVIDENCE.md. In particular require IEEE binary64 at nearest,
gradual underflow, no contraction, correct basic operations and square root.
The original interval primitives enlarge nontrivial operations by an ulp.
The replay runs its rational series allowance checks. The selected local
card must pass its 95-pair digest. No card is redistributed.

In the main chart the inverter/shunt reference is its signed value at
the **actual dyadic grid vertex** indexed (16,55) above zero, with the
original constant translation. In the return chart the anchor is (0,0).
At either anchor the signed access reference equals minus a fixed number
minus 0.820(V−1) at H and a fixed number at L. The numbers are computed
once per temperature band at unit supply. They need only be identical
across slabs. Subtracting an interval for this linear reference encloses
the true difference even with dependence on V.

Write nH,pH,nL,pL for normalized inverter devices. D,G in subscripts
denote drain or gate charge followed by the differentiation variable.
At constant deviations and offsets, normalized nH and pL depend on V
at D only, pH and nL at G only. Thus the reference derivatives are

    H: −0.2−0.820−nH_DD+pH_DG−nL_GG+pL_GD
    L:             nL_DG−pL_DD+nH_GD−pH_GG.

Use the device partials on each slab, including both exchange limits.
For terminal 0 the fields d,g in an Entry are D,G partials, while for
terminal 1 they are G,D partials, in that order. For instance the
code term −nl.t[1].d is −nL_GG. At equality the intrinsic drain and
source fractions both equal 1/2, and the physical overlap and junction
terms keep their assignment. Thus charges agree across exchange.
Integrating bounded piecewise slopes controls differences. In finish.hpp these are Hprime,Lprime (primary)
and hprime,lprime (return). Vertex levels are shared at each supply knot
and interpolated linearly. For each face, read.py checks both extremes of

    p·R′ + 200 (K_right−K_left)

by taking every corner of the two derivative intervals. Cancellation
matters. The largest absolute bound is <6.971 fF. The return derivative
is <4.7. Taking m=7.3 pays H=0.061 and D0=0.008 on both. A voltage
difference of 350−340.001 mV would give no such rate by itself.

atlas.cpp rounds each enclosure outward to multiples of 2⁻²³ (floor lower,
ceil upper). Integer projection with numerators of the 32 normals gives
units 2⁻²⁶. Multiplication by powers of two is exact. Coordinates <15
in magnitude and absolute numerator sum 8 bound a projection by
15·2²⁶. Even the sum with one such nonnegative decrement and the rate
fits signed 32 bits. The head and drift constants are rounded up. The
prefilter excludes only by the four axes using larger levels verified at
audit. Saturating the neighboring-level constraints is a proposal method.
On five bands (lower °C 5,15,30,60,75) the proposal additionally limits
downward change of the first face to about 0.012 fC per slab. The final
test uses the actual vertices and exact interval speed check regardless
of how they were found. Offsets of a row differ by at most 60 mV, so
the closed gate-pair filter keeps equality. At plateau choose gate bins
in the plateau subset, also at a shared endpoint. The padded 5 mV bins
cover current input uncertainty. The outer bin edges are checked by
slots; the 10⁻¹¹ V padding exceeds the 10⁻¹² V input error and dyadic
tile deviations, including the adjusted 350 mV edge. For a 2 mV edge
off that lattice the nearest nonzero separation is 1 mV. The direct
inverter and independent access tests use explicit 2·10⁻¹² V extensions.

At zero word-line drive reuse every retained j=k=0 primary tile in the
return chart. It starts strictly above their upper projections and
contracts for 22 steps before its stationary test. Both charts also
contain initialization strictly. A ready row remains in the return chart
while off. Its retained voltages satisfy |x| < 0.100 and |y| < 0.070,
where x=V−H and y=L. This box remains available as a restriction on the
following calculation.

quiet.cpp independently encloses that box in 2 mV tiles, with 20 mV
supply slabs and the same temperature bands. Use the actual fixed
access gate offset at the zero-error anchor and reference drain V.
First move its drain from V to the line at fixed ideal storage. The
extra charge is bounded by the signed source/drain cross partial at
the anchor times [−0.30,0.10]. Then integrate the storage gradients
including the access self slope at fixed line in both coordinate orders.
The H derivative replaces −0.820 above by −Q_S,S−Q_S,D of the access
device. L adds Q_S,D. This gives m ≤ 4.5, H=0.057, D0=0.0065.
Start strictly above every tile in the restricted box, contract for
27 steps and remain stationary. The final chart also contains the original
initial box directly. A previously selected row therefore needs 49 ps
off before serving as an idle row. At τ a selected row belongs to a retained primary tile with both
effective gates in [−30,30] mV. The corresponding return tile is
checked with its own reference. The new starting levels strictly
dominate its projections even before subtracting the nonnegative
history and adding the roof allowance. At τ+22 the entire return
box transfers by the same argument to the local chart, with the
stationary return test still in force. At τ+49 both stationary tests
hold. An idle row starts in those final charts or has already completed
this transfer. Keep them until the row is selected again. This covers
any new subset at the next release, even if a previously selected
row becomes idle. Accumulated disturbances are never reset.

## From terminal supports to a clock

For external capacitance E use the reference h(b,V) equal to E b plus
0.820 b per selected row, plus each idle drain charge at the stored
rail with that row's fixed gate offset. Use all-off references in
precharge. Let c=E+49.9 and C=E+56.5. Throughout the guard the b slope
is in [c,C]. At fixed d, the V slope is positive and ≤C, including
the high source cross term. This follows from the dd and ds bounds
(the latter also bounded by the strict leaf diagonal test). Compare
endpoints in (d,V), changing one variable at a time. In particular changing V at fixed d also moves the line itself.
The derivative includes E, 0.820 per selected row, dd+ds for an
off high and dd for an off low. The lower bound c refers to the
b derivative at fixed V. A crossing
requiring a drop increase of a costs at least c a, less C times any
upward supply change. Reverse the direction for an increase in line
voltage relative to supply. The same upper slope pays for distance in
the unfavorable direction. This comparison uses only endpoints.

All widths take extrema across the entire supply interval for the
fixed temperature band. The selected residual Q_D−0.820 b costs at
most 0.492 per row, 0.224 for two plateau endpoints, or 0.148 for
plateau high maximum minus full high minimum. The idle endpoint pair
cost is at most 0.000035 per row, twice the maximum storage error times
the maximum absolute cross derivative on the intervening hull. For a
recovering row it is 0.0038. These bounds include both endpoints, so
for a single endpoint take half of the corresponding off cost.

Each of the guard, high and low comparisons uses one fixed assignment of
selected and off rows along its suffix. Compare endpoints with this same
assignment, including the instant of switching. The full physical Q is
continuous through the switch. No selected residual is silently carried
over to an off reference.

On a duration h, signed physical charge balance, the main axial level
spans including two history/roof allowances and the motion of R give

    |∫F| ≤ 2.084 + 0.05 + 0.005 h + 4.51(0.0015 + 0.000315 h)
         ≤ 2.141 + 0.00643 h.

For selected low drain current I use I−0.5 F_L−0.16 F_H ≤ 1.014
and on plateau I−0.5 F_L ≥ 0.3276. The checker cancels the channel
by adding the same access drain and source currents before enclosure.
Allowing 10% widening of the supports gives an integrated load at most
(1.1·1.014+0.00425)h+1.414, and signal at least
(0.9·0.3276−0.00322)h−1.071. A selected high draws at most 0.000027
before widening. Each selected current is ≥−0.00029 when d ≤ 0.11.
All off current floors are nonnegative.

For a final quiet low at b ≤ V form a separate roof W for its
low reference R_L with m=4.5. Set J=X_L−W and
P=w(min(J,u)+A_L), using quiet.cpp's fixed weight and clip per band.
Then z_L−0.007 ≤ J ≤ z_L. The negative face gives
z_L+A_L ≥ −K₃−0.007. With u ≥ −K₃ this bounds the width of P by
w(u+0.064+K₃) ≤ 0.000375. On J ≤ u check I−w F_L wherever
z_L ≤ u+0.007. On J ≥ u check I wherever z_L ≥ u. At equality
both tests apply and the derivative of an absolutely continuous
function vanishes almost everywhere on a level set. On the linear
part J′+A′ ≥ F_L−0.0065, and above the clip A′ ≥ −0.005.
Thus I−P′ ≤ 0.0002533 before widening. The same ceiling covers an
idle high by its raw bound. Widening multiplies this ceiling by at most
1.1 because the added rate is nonnegative. Pay the potential width once.

Here are the last-crossing tests in Lines.lean and Clock.lean. Every suffix
pays 0.10 + 0.01 h for line noise. Each suffix starts in a single
protocol phase, with evaluation and fall using the same controller.

* From d=0.15 to 0.29 the source is at cap. From −0.01 to −0.09
  the sink draws 0.060. Over the first 10 ps even −0.05 is excluded.
  The sink test uses min(0.1,0.0015+0.000315 h) for the adverse change.
  In precharge, either further 0.01 excursion to an outer guard would
  require overcoming 60·0.09. Charge the recovering rows at 0.026 and
  the other rows at 0.0015 before widening. The phase starts inside
  these inner guards. This proves the guard jointly with storage.
* Before any wrong high observation use the last d=0.01 crossing.
  The delivery is ≥0.060. With k selected, g=1 or 1.1, the opposing
  charge would have to cover 0.02 c. Its ceiling is

      B + C min(0.1,0.0015+0.985 v h) − r h
      B = 0.10+(64−k)0.000410+k·0.148
      r = 0.050−g((64−k)0.0002533+k·0.000027).

  Check at h=0 and h=0.1/v. Affinity between those points and
  decrease thereafter suffice. The finite rail span is essential to
  the resulting rate. The exact receipt test puts the limiting v for
  this particular comparison near 0.24143 mV/ps without widening and
  0.23167 with widening. It does not establish a circuit optimum.
* For a wrong low observation d ≤ 0.070 after a plateau visit to
  0.11, use the last such visit. Otherwise start at 10 ps with
  d > −0.05. Delivery ≤ 0.060 on either segment. Credit one low
  and overpay reverse on all selected terminals. In the first case
  compare against 0.04 c. In the second case the segment lasts ≥140
  and must overcome at most 0.12 C plus the endpoint and motion costs.
  The slope of the remaining inequality is favorable for longer reads.

## Restart for a continuous rail

At 22 ps into precharge use the all-off reference and write Q for physical
line charge. For either sign put Y=±Q−B/2, R=±h(V,V), with
B=64·0.000035. On the final positive segment Y>R the signed voltage
error is positive and at least (Y−R)/C. Therefore

    Y′ ≤ −λ(Y−R) + adverse draw + |noise|.

For the positive excess-voltage sign there is no adverse draw. On the
deficit sign b < V, so the quiet stage bounds for the low side apply
alongside the raw high bound. Choose λ=0.40 for E≤93.5, 0.38 up to
101 and 0.36 above. Then λ C ≤60. Use the integrating factor directly
on Y. This step never differentiates R. A segment starting after 22 ps
has zero initial excess, otherwise initial excess ≤0.30 C has at least
28 ps to decay. If Y≤R at the endpoint the endpoint cost alone suffices. The comparison is valid for continuous
R even when the positive set has infinitely many components. If the
endpoint is positive, take the connected component containing it in
the closed time interval starting at τ+22. Integrate only on that
component, using continuity at its left end. No derivative of Y−R is
needed.

For final time t and segment length L, the reference contribution after
subtracting R(t) is a weighted average of R(t−a)−R(t) for an exponential
age of rate λ stopped at L. Indeed the kernel is λ exp(−λa) and the
initial weight exp(−λL) sits at L. It costs ≤C(b+r/λ) under the affine
condition. Under the 10 ps condition it costs ≤C·0.0015/(1−exp(−10λ)),
by summing the age tails at 0,10,20,… . This is why a rapid oscillation
need not pay for its entire traveled distance. Sliding absolute input
charge costs at most 0.10/(1−exp(−10λ)) by summing windows backwards.

Per idle cell the positive draw bound before widening is 0.00123 from
time 22, 0.000690 from time 32 and 0.000486 from time 42, all relative
to precharge start. The latter two transitions precede restart by at
least 18 and 8 ps. A bound for the exponentially weighted integral is

    64·1.1 (0.000486 + 0.000204 exp(−8λ) + 0.00054 exp(−18λ))/λ.

Restart.lean bounds the numerator in parentheses by 0.000486+0.000744 z,
where z bounds exp(−10λ) for that load class. It checks each decay by
a positive Taylor lower sum for the reciprocal exponential. After paying
back B these terms sum to strictly less than 0.003 c, including both
forms of rail motion. The conservative remaining slack is >0.00010 fC
at the worst window budget. The fixed-rail study's 0.040 fC restart
slack is not reused. The voltage, history and ready conditions now
propagate to the next release. Indeed ±(Q−h(V,V)) equals Y−R+B/2,
and comparison with h(b,V) costs another B/2 at the final time.
The b slope then converts the charge bound into the claimed voltage
bound. The next evaluation starts with these actual line voltages,
the persistent primary chart and the appropriate off charts. Each
cycle takes at least 200 ps, so induction covers every finite time.

## Conditional impossibility results

These use a separate outward calculation, obstruction.cpp. They concern
the joint requested postconditions (including the 350 mV bound) and do
not assume the moving invariant outside its certified domain. Assume a
continuing solution as in the forward theorem. Suppose all conditions
hold up to the proposed endpoint. At 85 °C put every H on the same
line, select one row at M=5, start storage at its rails, and set
all unspecified offsets and disturbances to zero. Use the stated E
on both lines and start the other line at its rail. In all three
constructions use D=150 unless specified otherwise. Use the word
line (V−0.020) min(t/10,1) through D, then (V−0.020)(D+4−t)/4
through τ=D+4, then zero. Take G=60 and precharge for 50 ps unless
specified otherwise. Each isolated disturbance pulse has total
absolute charge 0.10 fC. The constant draw in the first construction
is stopped at D. These choices meet the original disturbance and
protocol requirements, but exceed the sufficient rail bounds. Any earlier violation already suffices.
Each H lies in [V−0.35,V+0.35]. On the full line guard an off access
at zero gate has 0 ≤ I ≤ 0.0000003, 0.791 ≤ Q_D,b ≤ 0.87 and
|Q_D,H| < 10⁻¹². On this rectangle b∈[0.65,1.15], H∈[0.6,1.4]
need only be used at consistent rail values. Integrate along a straight
segment between the two (V,b,H) endpoint triples, which preserves those
linear restrictions. All source-motion charges together cost <0.000001.

**Slew.** Use E=110, V rising linearly from 0.95 to 1.05 in 228 ps
starting at release, D=228 and initial d=0.003. Drain 0.010 mA as
line disturbance. Use a selected high access gate offset −0.030
and word line (V−0.020) min(t/10,1) up to D. If d≤0.11 the selected
current is in [−0.000001,0.000714] and the width of Q_D−0.820 b is
<0.317399. Together the increasing line terms have slope ≥160.6.
Before 150 ps the first hit of d=0.11 would require a line fall
of at least 0.10−0.066 V after the last 0.01 crossing. The charge
would strictly decrease, yet the delivery less noise and all draws
is positive on that segment. Afterwards d < 0.03 is required at
every time. Hence delivery is ≤0.060 throughout. At D the high
condition requires a line rise >0.073 V and a charge increase above
160.6·0.073−0.3174, larger than 228·0.050001. This contradiction
rules out a universal symmetric slope bound of 100/228 mV/ps.

**Swing.** Use E=90, D=150, fall by 154, all offsets zero and 50 ps
of precharge with G=60. Start both lines at the rail. Hold V constant
until the final 0.00001 ps. Then move it linearly by ±2.32 mV (e.g.
from 1 V), injecting ∓0.10 fC uniformly on the high line during that
last segment. There are no other disturbances. Before the pulse use
the off reference at b=V with H=V. Its slope in b is <146. For either
sign, subtract half of the 0.000001 pair cost as in restart and decay
at 0.4 for at least 49 ps with draw ≤64·0.0000003. During the pulse
the absolute controller current is ≤18 by the line guard. Correct
restart would put the final line no further than 0.00068 V from the
old rail in the direction of the pulse current. More precisely, with
σ the sign of injected charge, σ(b_final−V_old) ≤ 0.003−0.00232.
Integrate the off drain gradients from the old ideal triple to the
final triple. Monotonicity bounds the signed charge displacement by
146·0.00068 plus the source residual even if that displacement is
negative. The old endpoint decay and final source residual together
use at most one pair allowance. Moving.stepFailure in Lines.lean
checks that even adding the initial tail, draw, controller and residual costs cannot accommodate 0.10 fC.
Thus either sign breaks a required conclusion.

**Downward slew in precharge.** Now take E=110, all offsets zero,
G=60, 100 ps of precharge, both lines initially at their rail and initial V=1.05. Keep V constant except
for a 47 mV linear fall on the last 50 ps. Put +0.10 fC on the line
during the last 0.00001 ps. With A=h(V,V) the all-off reference and
Y=Q−A+0.000001/2, the first 50 ps give Y≥−0.001 by the same fixed
reference decay at 0.36. On the fall, −A′ ≥ 160.6·0.00094 including
the high-terminal cross partial. If Y<0 then b<V. Hence Y reaches
zero within one ps if initially negative. At Y≥0 we have b−V ≤ Y/160.6
even if b<V. Consequently

    Y′ ≥ 160.6·0.00094 − 64·0.0000003 − 0.374 Y + injection.

The right side points inward at zero, leaving at least 49 ps of positive
comparison. Integrate with the exponential factor. For the pulse use
exp(−x) ≥ 1−x. Moving.fallFailure gives Y > 166·0.003 + 0.000001,
incompatible with restart. The constructions
can be continued by holding the rail and following the protocol.
They prove a disjunction of failures under existence. The simulations
below locate specific failing outputs on different traces.

## Search, checks and limitations

sim.cpp uses two exchangeable row groups with exactly k and 64−k
copies. Each has its own H,L pair and shares both lumped lines. The
line of interest sees selected highs and idle lows except the negative
pulse case N=−4, where it sees only highs. Selected device offsets are
zero and idle offsets +30 mV. The word line ramps as a fraction of the
instantaneous supply in 10 ps, tracks supply, and falls in 4 ps.
N=3 additionally reduces its value by 20 mV in the last 0.001 ps
before D. Initial storage errors are zero and line drops 3 and 0 mV.
G=60. The coupled implicit solve updates total physical charges, using
charge and channel partials in the iteration with full current residuals.
build.py specializes the same formulas to scalar floating point.
Neither convergence nor scalar approximation is used as proof.

The three temperature sweeps cover 408 cases, temperatures 0,27,85 °C,
loads 90,110, k=1,8, both signs, ramps and continuous step surrogates
and sinusoidal forcing of 10–600 ps period. A separate period search
near a failing response gives a 100 mV peak-to-peak sinusoid of
period about 766 ps failing high around 0.410 mV/ps peak slew.
The law has no package inductance. These are forced ripple responses,
with no assertion of a physical resonance frequency.
The initial search in probe.py includes a downward
step of about 44.52 mV failing a low observation. N=0 has no injection.
Otherwise the idle L nodes receive −0.005 mA each. N=±1 adds ∓0.010 mA
on the high line. N=±2 spends just a single ∓0.10 fC at restart.

attack.py repeats the search with 0.001 ps pulses of 0.10 fC every
10 ps on the high line, negative for positive N, positive for negative N.
They end at D for N=3 or restart for |N|=4. These trains obey all
sliding budgets. The hot N=3 case has k=1, E=110 and a 100 mV rise
ending at D=420. The ±4 cases have k=1, E=90, D=150 and rail changes
in the last 0.001 ps of precharge. Positive changes end at 1.05 V and
negative changes start there. Trapezoidal integration at successively
smaller maximum steps through 0.0625 ps and backward Euler through
0.025 ps agree on failures on the high side of the brackets. The extra
drop.py search uses N=−4, E=110, 50 ps ramps ending at restart and
finds a crossing near 0.8776 mV/ps. Reported
crossings are search estimates. probe.py and attack.py also preserve
the actual timings and sampling rules. The last 108 tests in attack.py include
asymmetric limiting ramps, fast changes, and repeated ripple. No
finite sweep can establish safety. The quantifiers in
the positive result come from the contact and line comparisons.

### Verification boundary

The default replay uses [Clock.lean](Clock.lean) with Lean 4.19 alone.
It proves the envelope and integrated contact implications under the
listed order, cone and balance hypotheses. It checks the numerical
bounds by kernel reduction on rational constants. The degree-six
positive Taylor lower sum at x/8 raised to the eighth power bounds
exp(x) from below for x≥0. The application to exponentials and the
affine interpolation between checked corners are mathematical steps
in this mode. For each widening endpoint the high tests are affine
in load and row count. The sink comparison peaks at zero or the
rail-span breakpoint, with an extra cut at 10 ps for the short test.
The source and precharge slopes point inward. The low comparison is
worst at zero or at 140 ps on the corresponding domain. At fixed
decay constants and motion allowance each restart test is affine in
load.

With Mathlib, [Motion](Motion.lean), [Lines](Lines.lean) and
[Restart](Restart.lean) also check the real roof, motion and contact
inequalities, the storage implication, joint integral and potential bounds, capped
keeper interpolation, guard, low, restart and obstruction arithmetic.
Outside Lean are the device equations and interval engine, elementary
error estimates, bin and contact enumeration, the assignment of receipts
to inequalities, noise history and integration arguments, first-contact
and phase induction, solution existence and all simulations. The exact
reduction separately checks every integer row count, the load extrema,
both widening endpoints, affine breakpoints and stronger decay sums.
An unsuccessful sufficient test by itself is never a physical failure.


### Reproduction details

The saved inputs are 17 main files named by lower temperature in °C,
17 matching q files and no.txt for the obstructions. The first 21
rows of a main file are primary levels at 950,955,…,1050 mV and
the next 23 are off levels at elapsed times 0,…,22 ps. Divide by
2²⁶. Axes +H,+L,−H,−L precede the remaining normals in order of
increasing H magnitude, with signs ++,+−,−+,−−. Other endpoints
are hexadecimal binary64 values. The q files use the same face order
with binary64 levels, one raw current ceiling per stage, a weight
divided by 10000 and a clip divided by 1000. read.py takes exact
extrema and verify_bounds.py tests the suffix and restart arithmetic.
The digests in pins.txt hash each ordered basename and file body,
each followed by a zero byte, for parent inputs and for sorted tables.

Device regeneration derives temporary headers from the pinned parent
files. In the primary and return charts it changes the access reference
and refines near-zero gate bins. In the smaller local chart it also
caches small inverter drain ranges at the exact padded endpoints.
atlas.cpp and finish.hpp check the main and return records,
quiet.cpp checks the local chart, and obstruction.cpp encloses the
separate failure inputs. A checksum alone cannot validate a table.

The optional numerical search writes six temporary outputs and prints
its search brackets. The combined SHA-256 on the reference arm64 build
in order of the 0, 27 and 85 °C sweeps, initial search, pulse search
and precharge fall is
`2a12b7386afaa7f53111228754b522bb24d013dbe1b58b8b69403e42dee1d3ca`
using the same basename and body convention. Platform differences in
these floating-point searches have no role in the certificate.
