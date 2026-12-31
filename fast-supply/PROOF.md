# Repeated read with an arbitrary fast excursion

## Claim and quantifiers

Use [§§2–4 of the model](../paper.tex) with the [instantaneous rail convention](../moving-supply/PROOF.md#instantaneous-model). All quantities in calculations use V, ps, mA, fC, fF and mS. Throughout, V is locally absolutely continuous in [0.950,1.050] with |V'| ≤ 0.002 almost everywhere. On **each** evaluation [0,D], measured from its own release, sup V − inf V ≤ 0.0255. The range can be different on every read. The only restrictions in fall and precharge are the global voltage and slew bounds. There is no bound on total variation across the trace.

Take any continuing solution with the specified continuous voltages and locally absolutely continuous total physical charges, with the charge balances holding almost everywhere. The 64 bits, all 384 independent offsets within ±30 mV, temperature in [0,85] °C and two independent external loads in [90,110] are fixed. Keep the joint convex current convention, including the allowed storage input errors of 10⁻¹² V. All disturbances obey the original **sliding** absolute budgets, 0.05 per storage node and 0.10 per line over any 10 ps, carried across all transitions. No optional current widening.

Start with word lines off, storage deviations at most 0.25 mV and line deviations at most **7 mV** (so 3 mV works). Choose any 1–4 rows at rating 5 or 1–8 at 10. Keep continuous selected word lines in [0,V], starting at zero and in [V−0.020,V] from 10 through D, with D ≥ 150. All are off at τ in (D,D+4]. Use the original two clipped terms of the evaluation controller through fall, then switch without injection to G(t)d with bounded measurable G ≥ 60. Precharge lasts at least 50 ps. Here b is line voltage and d = V−b. Each subsequent selection is arbitrary.

* Both storage deviations x = V−H and y = L stay strictly within ±0.350. Thus H > V/2 > L. Each drop stays between −0.10 and 0.30.
* On [150,D] the drop is <0.030 for all selected highs and >0.070 for any selected low on that line.
* Each next release has |d| < 0.007. At a release preceded by G ≥ 170 on just the last 10 ps, or |V'| ≤ 0.00050 on just the last 12 ps, |d| < 0.003.

The claims are uniform over the number of reads. Sense is instantaneous and unloaded. There is no assertion of existence, uniqueness or correspondence with manufactured circuits.

## Rebuilding the storage comparison

[devices.py](devices.py) specializes the pinned interval calculation in [atlas.cpp](../moving-supply/atlas.cpp), [finish.hpp](../moving-supply/finish.hpp), and [quiet.cpp](../moving-supply/quiet.cpp). It uses the same exact device-law interpretation, arithmetic hypotheses, terminal exchange, physical junction assignment and elementary-function enclosures as [EVIDENCE.md](../EVIDENCE.md). The selected 95 parameter pairs pass the supplied binary64 digest. Model card contents are never part of a result table. Access and inverter enclosures use both exchange branches on equality, including both current limits. The two charge formulas coincide there. Bounds on piecewise slopes therefore control charge increments along a line segment. Strict leaf diagonal margins imply in particular that increasing the physical drain voltage at fixed gate and source increases drain charge.

Let X be the physical storage charge pair with high negated and low positive. Write X' = F+u. For each disturbance take the primitive of |u|−0.005 and subtract its running minimum to form A. This maximum integral over suffixes ending now lies in [0,0.05]. Indeed full 10 ps intervals contribute at most zero and one remainder at most 0.05. A is locally absolutely continuous with A' ≥ |u|−0.005 a.e. The line integral bound is similarly 0.10+0.010h for duration h. None of these accounts is reset.

For each of the 32 signed normals p in the paper, maintain

    p·X − |p|·A < p·R(V) + K_p(V,t).

The one-norm of p is one. On the primary chart R is the signed inverter/shunt charge origin at grid indices (16,55) relative to zero, with the original constant translation. The signed high access reference has slope −0.820, the low one slope zero. The off chart uses indices (0,0) with the same access convention. Both use the actual dyadic vertices, actual inverter offsets and the access constants computed at unit supply by the moving-supply build. With nH,pH,nL,pL denoting normalized inverter devices and subscripts giving charge terminal then differentiation variable, the two reference slopes are

    −0.2 − 0.820 − nH_DD + pH_DG − nL_GG + pL_GD
                     nL_DG − pL_DD + nH_GD − pH_GG .

These follow by differentiating at fixed deviations and fixed offsets. A normalized nH or pL changes at D, a pH or nL at G. Devices on the rail and in exchange retain the same global slope bounds.

The primary levels are shared at each supply knot and interpolated between knots. The rail moves through an arbitrary number of slabs. If [l,u] encloses p·R' in one 5 mV slab, require

    −0.005(m+l) ≤ K_right−K_left ≤ 0.005(m−u).

The slope budget thus applies to the sum. For example a negative reference slope lets the right level increase substantially while limiting decreases. The search raises levels until neighboring constraints and contact tests hold. It has no authority to accept a table. The exact check enumerates every face, slab and both extremes of each reference derivative, evaluating |p·R'+200ΔK| with rational endpoints. This gives a continuous, piecewise m-Lipschitz right side as a function of supply. No derivative at a supply knot is needed. The composition costs at most 0.002m in time. The history alone supplies the charge headroom of 0.05. In particular fast changes do not also cost a second allowance proportional to amplitude.

| Chart | Supply slabs | Bound m (fF) | Drift cost (mA) | Application |
|---|---:|---:|---:|---|
| Primary through 80 °C | 20 | 3.20 | 0.0114 | all controls |
| Primary at 80–85 °C | 20 | 3.55 | 0.0121 | all controls |
| Return | 20 | 4.75 | 0.0145 | 22 one-ps steps then stationary |
| Local off | 5 | 4.60 | 0.0142 | 27 further steps then stationary |

On the first 16 closed five-degree bands the primary storage mesh is 5 mV and plateau gate pitch is 10 mV below 75 °C, 5 mV above. The last five degrees are subdivided for the primary and return charts. The local off and separate high endpoint calculations always use the 17 original closed bands. At a shared endpoint use any covering band consistently. Supply slabs, tiles and gate pairs include both ends. The effective gates include offsets, and the test retains both orders with separation up to 60 mV, including equality. Slab-relative plateau lower edges use the lower rail minus 50 mV. Both drive ranges extend through the upper rail plus 30 mV. The existing outward slot test, gate and storage padding and near-rail drain test apply unchanged. In particular tiles at the 350 mV edge retain the adjusted dyadic boundary. That boundary is the binary64 number just 9007/90071992547409920 V below 7/20. It divides two closed tiles, so lowering it enlarges the upper tile, and the 10⁻¹¹ V bin padding covers both. Source and gate bins for currents cover the input errors. See also [the inherited enclosure derivation](../moving-supply/PROOF.md#recomputed-records-and-reference-derivatives).

For an enclosure Z of X−R and a flow box, retain if every lower projection is at most its larger endpoint level plus 0.05. For each retained record whose upper projection reaches the smaller endpoint level, require

    max p·F + drift cost + step decrement < 0.

The step decrement is zero in the primary chart. For the other two charts the endpoints refer to elapsed time and the levels are common across supply. The integer audit of the first two charts rounds coordinates out to multiples of 2⁻²³, projects in 2⁻²⁶ units and rounds costs up. Coordinate magnitude below 15 and sum of absolute integer normal components 8 bound each projection by 15·2²⁶. Even two such magnitudes plus the drift fit signed 32 bits. The prefilter uses only axis bounds checked against the accepted levels. Level monotonicity in off time permits discarding records excluded at an earlier step. The local test uses outward intervals directly.

The initial margin is checked on tiles covering the specified initial errors. At a first equality, all incident records needed to enclose the solution pass the retention test. On a short left interval only records incident at contact can occur, by finiteness, closedness and continuous inputs. Contact records have strictly inward projected flow, also under allowed convex combinations. Integrating the preceding strict inequality with the history and level bounds contradicts arrival from inside. Use the preceding step at a time knot. All retained primary tiles avoid the exterior grid edges. This argument applies up to a common first exit, including simultaneous line and storage contact.

At full deselection the permanent chart still holds. Every retained zero-drive record transfers with strict margin to the return chart at step zero. This chart remains valid while off. At step 22 its retained tiles give |x| < 0.120, |y| < 0.080. The local chart is started above all upper projections in that box and is restricted to the box by the continuing return test. It uses a 2 mV mesh and the actual fixed access gate offset with the drain anchored to V. The reference slope replaces −0.820 by −Q_S,S−Q_S,D on the high side and adds Q_S,D on the low side. The signed access cross derivative times [−0.30,0.10] covers the initial drain change. The storage gradients are integrated in both coordinate orders at fixed drain. After 27 more steps this chart is stationary. Both stationary off charts also contain initialization directly. The primary chart is never retired. After 49 ps off a row is ready for any idle role.

## Whole-line estimates

A selected row contributes 0.820b to the reference, an off row its actual drain charge evaluated at its ideal storage voltage and fixed gate offset. Include the external load times b. Call their sum h(b,V). In precharge all rows are off. On the guard, h_b is between c = 139.9 and C = 166.5. At fixed drop the V derivative is in [0,C], since the off-high contribution uses dd+ds and all other terms use their b slope. Reference comparisons at two drops may change V at fixed drop first, then b at fixed V. A drop increase a costs at least ca less C times the positive supply increase. Use C for unfavorable distances. Reverse signs for a decrease. The assignment is fixed throughout each comparison including both endpoints, even at a switch.

For a selected row the residual drain charge has width ≤0.50 over all controls or 0.24 for two plateau endpoints. Each ready off row costs ≤0.00005 for the two endpoints together, a recovering row ≤0.006. The latter charges follow from twice the maximum storage error times the absolute drain/source derivative over the intervening hull. These are uniform in b and the instantaneous V. Half the pair charge suffices at a single endpoint.

For either storage component, the main axial level span including two history allowances is ≤2.40. Integrating the charge balance gives

    |∫F| ≤ 2.40 + 0.05 + (0.005 + 4.6·0.002)h = 2.45 + 0.0142h .

The current supports from the same records are I−0.5F_L−0.16F_H ≤ 1.05 on a selected low and I−0.5F_L ≥ 0.290 on a plateau low. Channel cancellation is performed inside each joint interval. A selected high draws ≤0.00010. Each selected terminal draws ≥−0.0004 at d ≤ 0.11. Idle and recovering drains are nonnegative, with ceilings 0.002 and 0.035 respectively. These estimates also hold on the required joint convex choices. All numerical caps and the independent corner checks are in [receipts.py](receipts.py) and [compare.py](compare.py).

On the all-high suffix with b ≤ V, the stronger stationary local estimate for each idle low uses its fixed weight a and clip u. Set z = X_L−R_L(V), P = a(min(z,u)+A_L). The negative face implies z+A_L ≥ −K₃ and u ≥ −K₃. The range of P has width at most a(u+K₃+0.05). Below u, z'+A_L' ≥ F_L−0.0142. Above u, A_L' ≥ −0.005. At equality the derivative of z is zero almost everywhere on the level set. The local audit bounds I−aF_L on the first branch and I on the second, including both at equality. Thus ∫I ≤ 0.000284h+0.00043 on the suffix. The same ceiling covers an idle high. This step retains the original per-node disturbance.

### Guards and any-low read

Let B = 0.10+64·0.00005. During evaluation and fall use the last crossing of 0.15 before a putative drop of 0.29. The rate at controller cap exceeds all load and motion rates. The endpoint cost is at most B+8(0.50+0.66·2.45), less than 0.14c. Before a drop of −0.09 use the last −0.01 crossing. Reverse current plus noise rate is below 0.060. Pay B+8·0.50+C(0.0255+4·0.002), less than 0.08c. This includes the entire possible extra fall. In precharge a further excursion of 0.01 to either exterior guard meets at least 60·0.09 inward delivery. Pay C·0.002 in rate, the raw off draws, noise and B+8·0.006 at endpoints. The guard holds jointly with storage.

On the plateau at d ≤ 0.11, credit one selected low. Net discharge after all rate costs is at least

    n = 0.290 − 0.0142/2 − 0.060 − 0.010 − 8·0.0004 .

If a wrong low observation d ≤ 0.070 follows a plateau visit to 0.11, use its last such visit. Require

    B+8·0.24+2.45/2+C min(0.0255,0.002h) < 0.04c+n h .

Check 0 and 12.75 ps, then use n > 0. Otherwise start at release or the last 0.11 before 10 ps. The entire suffix has delivery at most 0.060 and d ≤ 0.11. There are at least 140 ps on plateau and at most 10 ps earlier. The opposing cost is at most

    B+8·0.50+2.45/2+C(0.070+0.007+0.0255)+(0.060+0.010+8·0.0004)10 .

It is less than 140n. This avoids separately charging the same rail excursion before and after the word line reaches plateau.

### All-high read

The old estimate treated the selected residual at two times independently. Here the **same access offset** appears at both endpoints. For a wrong observation with d ≥ 0.030, increase the final b to V−0.030 if necessary, holding other voltages fixed. This gives an upper bound on its physical line charge by drain monotonicity. We compare to a starting endpoint with drop z in [0,0.010]. The actual path on the comparison suffix has d ≥ 0.

On the straight segment between these two endpoint triples (drain, effective gate, source), the drop lies in [0,0.030], the high deviation in [−0.35,0.35] and the gate between −0.030 and V+0.030. All these are convex restrictions when V is interpolated as well. The segment serves only to bound a charge difference. [endpoint.cpp](endpoint.cpp) covers it with closed 10 mV supply slabs and source steps, explicitly covering the whole gate range and both exchange halves. The selected drain charge gradients obey

    0.784 ≤ Q_D,b ≤ 1,   −0.433 ≤ Q_D,g ≤ 0,   |Q_D,H| ≤ 0.002 .

Let v be the supply increase on this suffix. The gate increase is at least v−0.020 because the final observation is on plateau. The high-source change costs ≤0.002(0.70+0.0255) per selected row. The off reference at fixed b changes by at most 10⁻¹²|v| per idle high and zero per idle low. The combined b coefficient is between c and 168. Include the idle endpoint pairs, potential widths, all source terms, and the line burst in

    J = B + 64·0.00043 + 64·10⁻¹²·0.1 + 8·0.002(0.70+0.0255).

With f(x)=max(cx,168x) and r=0.010+64·0.000284, the integrated delivery less rh is at most

    J + f(v+z−0.030) + 8·0.433 max(0,0.020−v).                 (1)

The actual controller must pay the left side of (1). The right side increases in both v and z, since c > 8·0.433. This handles either sign of v, including a low starting word line. All factors are paid in fC.

If a last 0.010 crossing occurs in the final 9 ps before the observation, then v ≤ 0.018 and (1) is strictly negative although delivery is ≥0.060 on that suffix. Hence the entire last 9 ps has d > 0.010. No bound on d during an earlier part of the observation interval is used. The delivery less the rate cost is at least 9(0.060−r) on these 9 ps.

Now use the last crossing of z=0.00525 before observation. The remaining earlier part of the suffix has positive net rate at least 6z−r. Even dropping this credit, (1) at v=0.0255 is below 9(0.060−r). If no such crossing exists, start at release with z ≤ 0.007. Pay the larger right side using the extra credit (150−9)(6·0.00525−r). Both cases contradict (1). This is the step that allows a relatively weak keeper to tolerate a rapid but bounded rise.

## Restart and induction

Write Q for the physical line charge. Use the all-off reference h, pair cost E₀=64·0.00005 and sign σ = ±1. Choose a fixed offset w ≥ 0 into the adverse direction and set

    Y = σ[Q − h(V+σw,V)] − E₀/2 .

On Y > 0, σ(b−V) ≥ w+Y/C. For a controlled slope s, the rate for the moving reference is at most Cs, including changes in off-high storage references. The worsening draw is zero on the excess-voltage side. On the deficit side b < V, so the local raw ceilings apply to an idle low as well as the high bound. At 22 ps into precharge all rows are in their local off boxes. Raw ceilings per row are 0.00164 from that time and 0.00055 from 40 ps. They include rows already stationary. Let g be a lower bound on G and λC ≤ g. Then

    Y' ≤ −λY + Cs + 64·0.00055 − gw + older excess draw + |noise| .

Choose w to make the constant part nonpositive. On the final positive component integrate with exp(−λ age). If the component begins later than the analysis window its initial value is zero, otherwise it starts at most 0.30C. At the endpoint the voltage error on this side is at most w+(max(Y,0)+E₀)/c. The argument is valid with measurable G, at either sign, and even when there is no final positive component.

| Final condition | Window | λ | w (V) | Target (V) |
|---|---:|---:|---:|---:|
| G ≥ 60 | from 22 ps, at least 28 ps | 0.36 | 0.00614 | 0.007 |
| G ≥ 170 in final 10 ps | last 10 ps | 1 | 0.00218 | 0.003 |
| G ≥ 60 and slew ≤ 0.00050 in final 12 ps | from 22 ps | 0.36 | 0.00198 | 0.003 |

Line noise costs ≤0.10/(1−exp(−10λ)) by summing backwards in 10 ps windows. The older excess draw costs ≤64(0.00164−0.00055)exp(−10λ)/λ at λ=0.36 and zero at λ=1. In the last case of the table, pay C·0.002 exp(−12λ)/λ additionally for earlier motion. The initial decayed charge is at most 0.30C·0.00005. Supply.lean checks all three sums. The fixed w lets the controller pay for the ongoing ramp directly. This avoids dividing the rail tracking error by the worst capacitance ratio twice.

At each new release every row has the required off history, every storage node is still in the permanent chart and both lines satisfy the launch bound. The launch bound used by the guard, low and high comparisons above is 0.007 in every case, so no read relies on the tighter 0.003 of the optional precharge conditions. There is no condition on which rows are reused. Induction covers any finite time because successive releases are at least 200 ps apart.

## Necessary failures

These are contradictions under the same continuing-solution assumption, independent of extrapolating the forward enclosure to a larger stress. Suppose all conclusions for the indicated schedule hold through the proposed endpoint. An earlier failure already suffices. Use 85 °C, 110 fF per line, a single selected row at rating 5 and every H on one common line. Start with storage and lines on their rails. Unless specified otherwise all offsets and disturbances are zero. Use word line (V−0.020)min(t/10,1) to D, then (V−0.020)(D+4−t)/4 until τ=D+4. Use 50 ps precharge, with G=60 except for the stated boost. All traces can be continued with a constant rail and legal controls.

[The off calculation](../moving-supply/obstruction.cpp) bounds the H-facing off current at zero gate in [0,0.0000003], its drain derivative in [0.791,0.87] and absolute source derivative below 10⁻¹². It covers the entire line guard and ±0.35 high errors. Thus the all-off line reference at b=V has V slope at least 160.6, its b slope at fixed V is in [160.6,166], and one pair of endpoint errors costs under 0.000001. The single-endpoint allowance is half this. For the selected high with offset −0.030 on plateau, [adverse.cpp](adverse.cpp) gives I ≥ −0.0000001, drain gradient in [0.87,0.96], absolute gate gradient ≤0.40 and source gradient ≤0.00025 whenever −0.10 ≤ d ≤ 0.030. Use the same convex segment argument as before. With 63 off highs the line's b coefficient is again between 160.6 and 166.

### Falling at restart

Use D=150. Keep V=1.05 until the final t ps, then fall linearly at rate a. Inject +0.10 fC on the H line uniformly in the final 0.00001 ps, meeting every absolute sliding budget. For the boosted schedule use G=170 exactly in the last 10 ps. These examples exceed only the proposed rail limits or test the original tighter restart target.

| G at end | a (mV/ps) | t (ps) | Fall (mV) | Incompatible restart (mV) |
|---:|---:|---:|---:|---:|
| 60 | 1 | 7.3 | 7.30 | 3 |
| 60 | 2 | 1.70 | 3.40 | 3 |
| 60 | 2.56 | 9.90 | 25.344 | 7 |
| 170 | 2.66 | 9.50 | 25.27 | 3 |

Put Y=Q−h(V,V)+0.000001/2. If Y < 0 then b < V and the restoring contribution is at least −0.36Y. On the preceding constant rail at least 40 ps of decay therefore gives Y ≥ −0.001. On the ramp, while negative, Y' ≥ f = 160.6a−64·0.0000003, with a in V/ps. It reaches zero within 0.01 ps and cannot cross down again. For Y ≥ 0, b−V ≤ Y/160.6. Thus Y' ≥ f−lY+injection, where l=0.374 at 60 and 1.059 at 170. Integration gives

    Y ≥ (f/l)(1−exp(−l(t−0.01))) + 0.10(1−0.00001l).

This exceeds 166 times the target error plus 0.000001 in each case. Any earlier violation or this final voltage error refutes the corresponding universal claim. The first two cases rule out keeping 3 mV under unrestricted timing with the old minimum G even if the read itself is lengthened.

### A closer 7 mV failure

Use the same all-high setup with G=60, but drop **24.7 mV in 10 ps** ending at restart. Shift the reference from V to V+0.007 on the line. Set

    Z = Q − h(V+0.007,V) + 0.000001/2 .

At ramp start Z ≥ −0.001−166·0.007 = −1.163 by the constant-rail estimate. When Z ≤ 0 the reference comparison gives b−V ≤ 0.007+Z/166. The shifted reference has the same 160.6 lower slope bound on this guard. Hence, up to the final pulse,

    Z' ≥ 160.6·0.00247 − 64·0.0000003 − 60·0.007 − 0.36 Z
       ≥ −0.0234 − 0.36 Z .

Apply this on the last negative interval, starting from zero if it starts after ramp onset. Just before the pulse, Z is at least −1.163·0.028−0.0234/0.36. This bound also holds if Z is then nonnegative. During the pulse the reference decreases and controller magnitude is at most 18. Adding 0.10−0.00001(18+64·0.0000003) puts Z strictly above 0.000001, impossible at b−V ≤ 0.007. This gives an obstruction within 23.5% of the positive slew guarantee at a swing inside the evaluation allowance.

### Rising during observation

Use selected high access offset −0.030, all others zero. Drain 0.010 mA from the H line continuously from release through D. Hold the supply at 1.0162 through time 60150 ps, then rise to 1.050 in 16.9 ps at exactly 2 mV/ps. Let D be the end of this ramp. The long plateau is legal and is used only for the necessary bound. The numerical failures also test D=150.

Throughout observation correct output requires d < 0.030. On the constant portion after 150 ps, if d < 0.00161 throughout, Q decreases by at least (0.010−6·0.00161−0.0000001)60000. This is impossible since the line could drop at most 0.10161 from its initial guard, and the source-only changes cost ≤0.00025·0.7+0.000001. After reaching or starting above 0.00161, the last crossing down to 0.00160 would require a positive charge increment at least 0.00001·160.6 minus those same errors despite strictly negative net flow. Hence d ≥ 0.00160 at ramp start.

Correct high at D would now require a line rise >0.0338−0.030+0.00160. Its charge cost is above

    160.6·0.00540 − 0.40·0.0338 − 0.00025·0.7338 − 0.000001 .

Yet delivery less noise and draws is at most (0.060−0.010+0.0000001)16.9. This is strictly smaller. The example violates only the evaluation range constraint on the inputs. Both necessary arguments use unmodified gate and disturbance budgets.
