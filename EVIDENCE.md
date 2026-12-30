# Evidence and replay boundary

## One offline command

Run `python3 -B check.py` here with Python 3.10 or newer. The numerical inputs are the files under `data/` and `chains/`. The check converts exact hexadecimal binary64 endpoints to integer fractions. Floating-point formatting is for display. The two SHA-256 values pin the sorted input filenames and contents, with a null byte after each name and each body. Editing a digest cannot establish an enclosure.

* `mesh.py` checks both endpoints of the gate ranges and adjacent padded bin unions. A shift of 1 mV changes the old cache branch for 270 of the 540 gate ranges on the expanded chart. The old point test had a smaller storage chart. Its retained records use the same edges there. In the two-dimensional cover, membership can change only on an endpoint. Checking all 735 products of endpoints and intervening open intervals covers all closed edges and corners.
* The five chain files contain separate lower and upper charge and flow endpoints with tile and gate indices. They check the logical obstruction for those enclosures. The original three partitions had access drain, access gate and plateau gate steps in mV of (40,10,20), (20,5,20), (20,5,10). The last two chains change only one rail-dependent gate family in the finest partition. No old device reconstruction is needed for that implication. No chain is a reachable path.
* `verify.py` checks the file grid, both signs of both storage errors against the strict 0.340001 V threshold, positive scalar margins, level dimensions, ordering, charge spans, compensation width and line arithmetic. It combines worst values field by field. The permanent source, sink, keeper, surplus and off-rate margins are in mA. All other line margins are in fC. The restart bound uses degree 31 globally and a separate degree 18 test in each rectangle.
* The quick tests reject a 341 mV low edge, a weaker signal floor, a 9 mA eight-row rating, observation at 100 ps and precharge of 30 ps under the widened comparisons. Rejection of a sufficient test does not imply a physical failure.

## Device receipts

Every filename gives lower and upper temperature in °C followed by lower and upper supply in mV. Each file has 18 rows of 32 levels. The first row describes the permanent chart. The next 17 describe the rail chart at times 0 through 16 ps after full deselection. The axes come first in the order +H, +L, −H, −L in signed error coordinates. The other normals have magnitudes j/8 and (8−j)/8 for j from 1 to 7, with signs ++, +−, −+, −− in that order.

| Fields | Meaning |
|---|---|
| x, y | Hull of every retained primary voltage tile in V |
| drift, inverse, start, dc | Minimum inward slack in mA, diagonal slack in fF, initial charge margin in fC and inward DC sign margin in mA |
| HI, LI, HPI, LPI | Raw access-drain currents, with P denoting plateau |
| HQ, LQ, HP, LP | Drain charge minus 0.820 times line voltage, over all controls or plateau |
| Hnear, Lnear | Lower currents covering the line above supply minus 110 mV |
| HZ, LZ | Signed charge bounds including history allowances |
| signal, load | Joint current lower and upper supports in the paper |
| idle or rec, followed by H or L | Ready or recovering bounds on voltage error V, current I and drain-charge slopes dd and ds |
| weight, clip, burst, comp | Divide the first two by 10000 and 1000 for the coefficient and clip. The next two are the potential width and stored ceiling. Add 0.005 times the coefficient to the ceiling before use. |

The full test uses levels only as proposed witnesses. `src/column.hpp` tests contacts and every retained voltage tile after checking that the proposal fits the larger prefilter. Exclusion at the prefilter therefore implies exclusion at the accepted levels. The two zero-drive tables have corresponding voltage indices. The secondary table is restricted by the permanent zero-drive test and starts above all transferred charge projections. Neither histories nor physical charges restart at the transfer.

## Optional device regeneration

The C++ evaluation adapts the [MIT-licensed reference column programs](https://github.com/dIHlHIb/sram-hold-charge-certificate/tree/42059ab5d74a48a472661ff6e4058106f830a51f/capacity/src). The device law draws on [BSIM4 4.8 equations](https://bsim.berkeley.edu/models/bsim4/). This extension adds temperature dependence, a four-coordinate enclosure, bin unions, charge charts and a controller comparison. It contains no simulator code or third-party parameter values from a card.

Supply your own authorized [PTM 45 nm HP bulk v4.0](https://mec.umn.edu/ptm) parameter file. The input format is two `.model` sections with types `nmos` and `pmos`, with decimal SI assignments including scientific notation. The parser accepts continued lines and the names in `FIELDS` in `regenerate.py`. Absent kt1l and prt default to zero. The digest must match all 95 pairs. It hashes each name, one space and the two big-endian binary64 values, in field order. The law fixes unselected parameters by its formulas. A parameter is the real value represented by the selected binary64 number, enclosed with one adjacent value on either side. Ordinary decimal constants of the law are interpreted as real decimals. The 27 °C reference is used for nominal material quantities. The effective overdrive uses smooth exponentials throughout, while explicit leakage cutoffs retain their stated branches.

For the scalar interpretation use ordinary real functions (including arctangent for `atanSmall`). Rounding, Taylor allowances, derivative enclosures and range intersections belong to the calculation. For n-type devices use terminal voltages relative to bulk. For p-type devices negate those differences and negate the resulting charges and currents when converting back. The gate offset enters before normalization. Terminal exchange changes the intrinsic assignment. Keep the physical drain and source junctions in place.

In `law.hpp`, the small-current correction is enclosed even on boxes straddling its cutoff. With real `diff` above 10⁻¹⁰ use `cl` as written. Below the cutoff the calculation also covers replacing `cl` by `ln(1+large/va)/large` in the channel factor. The interval `clfix` contains the difference as well as zero. At current branch ties allow either limiting tuple and take the joint convex hull as in the paper. The raw and joint line bounds refer to the same device choices.

```sh
python3 -B regenerate.py 45nm_HP.pm
```

This slower test requires a C++17 compiler, a writable copy of the directory and sufficient memory for one band. Set `CXX` to select the compiler. Add `--band 80` to test just 80–85 °C. The test generates a temporary header, compiles, repeats the entire storage, return and port calculation and compares every output byte with the corresponding receipt. It fails on differences, including a different proposal due to platform rounding. Testing used Apple clang on arm64 with a two-section input regenerated from the selected parameter pairs. Raw vendor-file syntax beyond that input was not tested.

## Arithmetic

Assume IEEE binary64, round to nearest with ties to even, gradual underflow, correctly rounded basic operations and square root, no contraction, no fast math and ordinary exact power-of-two scaling in range. After each basic interval operation enlarge each computed endpoint by one representable value. Exact-zero cases preserve exact identities. The driver checks the rounding environment. The selected gate offsets and coverage comparisons use enclosing arithmetic. Rounding a candidate bin index never authorizes omission of an uncovered endpoint.

For exp, the integer reduction uses fewer than 600 multiples of the nearest binary64 log 2. The log 2 error is at most half a unit in its last place, the product is below 512 in magnitude and the computed remainder below 0.35. The total reduction error is below 2 times 10⁻¹³. On the enlarged radius 0.351 the exponential and the Horner intermediates are below 2. Each stage uses at most three rounded operations with absolute error below 4 times 10⁻¹⁵ per stage, propagated by factors below one. Add the degree-16 Taylor remainder, bounded by twice the 17th power of the radius divided by 17 factorial. The total is below the 2 times 10⁻¹² allowance before scaling.

For log, exact binary decomposition gives a mantissa near one. The rounded transform (m−1)/(m+1) has error below 10⁻¹⁵ and magnitude below 0.18. Twice the odd series has derivative below 3 on the enlarged radius 0.181. The squared argument error is below 10⁻¹⁶. The degree-25 odd polynomial with rounded reciprocal coefficients stays below 2 in Horner form before multiplication by twice the argument. Allow 4 times 10⁻¹⁵ per stage and the geometric tail. This costs less than 10⁻¹³, with the exponent times log 2 enclosed separately. The small arctangent uses the alternating expansion through degree 15 at magnitude below 0.051 with remainder below 10⁻²². `series.py` checks numerical allowances. Derivatives and formula identities are mathematical inputs to the checker.

## Lean 4.19.0

With a matching prebuilt Mathlib tree set `MATHLIB_ROOT` to that tree and optionally `LEAN` to the Lean executable. Run `python3 -B leancheck.py`. This clean build prints dependencies and rejects two deliberately false strengthenings. Only propext, Classical.choice and Quot.sound are allowed. No proof uses native_decide.

* `Margin` supplies widening, gain and integrated history lemmas. `Decay` supplies the exponential bound. `Forced` proves the induction over a given atlas.
* `Invariant` checks the normal budget, signed segment noise, translation, screening, contact implication, left-segment contradiction, handoff and a weaker auxiliary support with floor 0.29. The index type is 32 faces. The record table can have any size. The low edge bound of 0.35 V is assumed in Step.
* `Schedule` checks the suffix and tail bounds, clock from Caps, the actual 0.90 times 0.34 signal support, load support and idle potential width. The schedule implication uses real count upper bounds. The external checker supplies the allowed positive integer counts and maps the receipts to the caps. For a nonempty numerical instance take count 8 and the 12 Cost fields in order as (9.80, 16, 0.014, 4.5, 0.059, 1.4, 0.230, 3, 0.54, 0.18, 0.10, 0.003). Each Caps inequality follows by substitution.

There is no Lean theorem constructing device records, validating their enumeration, proving the 340.001 mV bound or deriving continuous circuit behavior from a netlist. Those parts use the numerical and paper arguments above.
