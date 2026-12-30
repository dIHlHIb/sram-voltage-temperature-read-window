import Invariant
noncomputable section
namespace Store
open Clamp Real
set_option maxHeartbeats 1500000

/-- One conservative contract for 64 cells, at most eight enabled.
Inputs below are already aggregated, with head noise and any burst
allowances. Values of the widths are in fC. -/
structure Cost where
  source : ℝ
  dropQ : ℝ
  reverse : ℝ
  riseQ : ℝ
  high : ℝ
  highQ : ℝ
  netLow : ℝ
  lowQ : ℝ
  off : ℝ
  offQ : ℝ
  quiet : ℝ
  quietQ : ℝ

structure Caps (d : Cost) (k : ℝ) : Prop where
  load : d.source ≤ 0.01 + k*(1.10*1.10+0.0033) + 64*1.10*0.0015
  drop : d.dropQ ≤ 0.1 + 64*0.00005 + 8*(0.55+1.50)
  rev : d.reverse ≤ 0.01 + 8*1.10*0.0005
  rise : d.riseQ ≤ 0.1 + 64*0.00005 + 8*0.55
  high : d.high ≤ 0.01 + 64*1.10*0.00069 + 8*1.10*0.0001
  highQ : d.highQ ≤ 0.1 + 64*(0.00005+0.0012) + 8*0.16
  low : 0.90*0.34 - 0.0025 - 0.07 - 8*1.10*0.0005 ≤ d.netLow
  lowQ : d.lowQ ≤ 0.1 + 64*0.00005 + 8*0.23 + 1.10
  off : d.off ≤ 0.01 + 1.10*(64*0.0015+8*0.05)
  offQ : d.offQ ≤ 0.1 + 64*0.00005 + 8*0.01
  quiet : d.quiet ≤ 64*1.10*0.0015
  quietQ : d.quietQ ≤ 64*0.00005

def Below (r q b : ℝ) := ∀ t : ℝ, 0 ≤ t → q+r*t < b

def back (d : Cost) (p : ℝ) :=
  0.30*170*exp (-(0.35*(p-16))) + d.quietQ + d.quiet/0.35 +
    0.10/(1-exp (-(0.35*10)))

structure Pass (d : Cost) (cap : ℝ) : Prop where
  source : d.source < cap
  down : Below (d.source-cap) d.dropQ (0.14*138)
  up : Below (d.reverse-0.060) d.riseQ (0.08*138)
  h : Below (d.high-0.060) d.highQ (0.020*138)
  late : Below (-d.netLow) d.lowQ (0.04*138)
  early : ∀ t : ℝ, 150 ≤ t → 0.16*170 + d.lowQ < d.netLow*(t-10)
  guard : Below (d.off-60*0.09) d.offQ (0.01*138)
  restart : ∀ p : ℝ, 50 ≤ p → back d p < 0.003*138

theorem suffix {r q b : ℝ} (a : r ≤ 0) (c : q < b) : Below r q b := by
  intro t ht
  linarith only [c,mul_nonpos_of_nonpos_of_nonneg a ht]

theorem quietTail {p : ℝ} (h : 50 ≤ p) :
    exp (-(0.35*(p-16))) ≤ 0.00001 ∧ 0.10/(1-exp (-(0.35*10))) ≤ 0.104 := by
  have a : exp (-(0.35*10)) ≤ 0.035 := by
    apply decay (a:=0.43) <;> norm_num [Finset.sum_range_succ,Nat.factorial]
  constructor
  · apply decay (a:=1.47)
    · linarith
    all_goals norm_num [Finset.sum_range_succ,Nat.factorial]
  · rw [div_le_iff₀ (by linarith : 0 < 1-exp (-(0.35*10)))]
    linarith

theorem schedule {k cap : ℝ} {d : Cost} (v : Caps d k)
    (rating : (k ≤ 4 ∧ 5 ≤ cap) ∨ (k ≤ 8 ∧ 10 ≤ cap)) : Pass d cap := by
  have src : d.source < cap := by
    rcases rating with ⟨h,t⟩|⟨h,t⟩ <;> linarith only [h,t,v.load]
  have n : 0 < d.netLow := by linarith only [v.low]
  refine ⟨src,suffix (by linarith only [src]) (by linarith only [v.drop]),
    suffix (by linarith only [v.rev]) (by linarith only [v.rise]),
    suffix (by linarith only [v.high]) (by linarith only [v.highQ]),
    suffix (by linarith only [n]) (by linarith only [v.lowQ]), ?_,
    suffix (by linarith only [v.off]) (by linarith only [v.offQ]), ?_⟩
  · intro t ht
    linarith only [v.lowQ,v.low,mul_nonneg n.le (sub_nonneg.mpr ht)]
  · intro p hp
    unfold back
    have e : d.quiet / 0.35 ≤ 0.302 := by
      rw [div_le_iff₀ (by norm_num : (0:ℝ) < 0.35)]
      linarith only [v.quiet]
    linarith only [e,v.quietQ,(quietTail hp).1,(quietTail hp).2]

theorem lowIntegral {i f a z d t : ℝ}
    (bal : z = f + a) (span : |z| ≤ d) (inj : |a| ≤ 0.005*t + 0.05)
    (sig : 0.9*0.34*t ≤ i-0.5*f) :
    (0.9*0.34-0.0025)*t - 0.5*(d+0.05) ≤ i := by
  linarith only [sig,(abs_le.mp (history bal span inj)).1]

theorem loadIntegral {i f g x y t : ℝ}
    (z : i-0.5*f-0.16*g ≤ 1.1*1.10*t)
    (l : |f| ≤ x + 0.005*t + 0.05) (h : |g| ≤ y + 0.005*t + 0.05) :
    i ≤ (1.1*1.10+0.0033)*t + 0.5*(x+0.05) + 0.16*(y+0.05) := by
  linarith only [z,(abs_le.mp l).2,(abs_le.mp h).2]

theorem idleWidth {a z k h c : ℝ} (w : 0 ≤ a) (zh : -k ≤ z + h)
    (hh : h ∈ Set.Icc 0 0.05) (cl : -k ≤ c) :
    -a*k ≤ a*(min z c + h) ∧ a*(min z c + h) ≤ a*(c + 0.05) := by
  constructor
  · rw [neg_mul,← mul_neg]
    apply mul_le_mul_of_nonneg_left _ w
    rw [← min_add_add_right]
    exact le_min zh (by linarith only [hh.1,cl])
  · exact mul_le_mul_of_nonneg_left (add_le_add (min_le_right _ _) hh.2) w
end Store
