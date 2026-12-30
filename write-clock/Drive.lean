import Init

/- All rate constants below in nA, times ps, charges in millionths of fC.
The caps apply to every rectangle. The device-to-cap step is external. -/
namespace Drive

def caps (offRev idle rest act recoil q pay near : Nat) :=
  offRev ≤ 350 ∧ idle ≤ 7000 ∧ rest ≤ 1900 ∧ act ≤ 2600000 ∧
  recoil ≤ 206000 ∧ q ≤ 1750000 ∧ pay ≤ 450 ∧ near ≤ 70

/-- A saturated suffix cannot reach an exterior edge, including across a row change
of drive state. The selected drain has a full span and the idle drains pay secants. -/
theorem bands {rev i r j c q p w : Nat} (a : caps rev i r j c q p w) :
    10000 + 63*i+j < 3300000 ∧ 10000 + 64*i < 3300000 ∧
    100000 + q + 63*p < 17*137000 ∧
    100000 + 64*p < 17*137000 ∧
    100000 + 63*50 + 550000 < 17*137000 ∧
    10000 + 63*1500 + 1700000 < 3300000 := by
  unfold caps at a
  omega

/-- Setup. Sixty-four drain charges can go from at most .960 to at least .054.
Recharge. Until 30 ps use a separate charge and current account for one row.
From then on all rows use the smaller current bound. -/
theorem deadlines {rev i r j c q p w : Nat} (a : caps rev i r j c q p w) :
    110000*970 + 64*(960000-54000) + 100000 + 51*(10000 + 64*rev) < 51*3300000 ∧
    110000*760 + 64*(720000+36000) + 100000 + 48*(10000 + 63*r) +
      30*c + 18*r < 48*3300000 ∧
    110000*1017 + 64*(930000+36000) + 100000 + 57*(10000 + 63*r) +
      30*c + 27*r < 57*3300000 ∧
    100000 + q + 63*p + 2*(10000 + c + 63*r) < 2*3300000 ∧
    100000 + q + 63*p + 170000*17 + 2*(10000 + 64*r) < 2*3300000 ∧
    100000 + 64*w < 137000 ∧ 34*95 ≤ 3300 := by
  unfold caps at a
  omega

/-- Taylor sum of exp(76/17) exceeds 80, via exact scaled Horner evaluation. -/
def poly (x y k : Nat) : Nat → Nat × Nat
  | 0 => (1,1)
  | n+1 =>
    let e := poly x y (k+1) n
    (e.1*x + e.2*y*k, e.2*y*k)

set_option maxRecDepth 4096 in
theorem decay : 80 * (poly 76 17 1 10).2 < (poly 76 17 1 10).1 := by decide

theorem restart {rev i r j c q p w : Nat} (a : caps rev i r j c q p w) :
    170000*34*95 + 80*95*(100000+64*w) + 80*170*64*r <
    80*95*3*137000 := by
  unfold caps at a
  omega

/-- Extra clearance from 83 to 73 mV, then the barrier at 80 mV.
    All 64 terminals are off while approaching 73. The small excursion
    may include activation of the selected row. -/
theorem lowBand {rev i r j c q p w span draw dd : Nat}
    (a : caps rev i r j c q p w)
    (e : span ≤ 820000 ∧ draw ≤ 1900000 ∧ dd ≤ 1200000) :
    100*(1100000 + 100000 + 64*p + 2*(10000 + 64*i)) + 64*dd <
      100*2*2300000 ∧
    10000+63*r+draw < 2300000 ∧
    30*(3310000+64*i)+100000+64*p < 864*137000 ∧
    span+100000+63*p < 7*137000 := by
  unfold caps at a
  omega

#print axioms lowBand

/-- Direct 51 ps test from the slope cap on the last 10 mV.
    The dwell budget below uses 0.88 ps. -/
def quickSetup (rev top floorCharge dd p : Nat) :=
  100*1100000 + 64*dd + 100*(100000+64*p) + 88*(10000+64*rev) < 88*2300000 ∧
  100*(110000*980 + 64*top + 100000 + 51*(10000+64*rev)) + 64*dd + 88*1000000 <
    100*(51*3300000 + 64*floorCharge)

theorem firstClock {rev top lo dd p : Nat} (h : quickSetup rev top lo dd p)
    {elapsed : Nat} (dwell : elapsed ≤ 88) :
    100*(110000*980 + 64*top + 100000 + 51*(10000+64*rev)) + 64*dd + elapsed*1000000 <
      100*(51*3300000 + 64*lo) := by
  unfold quickSetup at h
  omega
#print axioms firstClock

#print axioms bands
#print axioms deadlines
#print axioms decay
#print axioms restart
end Drive
