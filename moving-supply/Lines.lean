import Motion
noncomputable section
namespace Moving
open Real
set_option maxHeartbeats 2400000

def hQ (k : ℝ) := 0.10+(64-k)*(0.000035+0.000375)+k*0.148
def keep (k g : ℝ) := 0.050-g*((64-k)*0.0002533+k*0.000027)

-- Interpolate the cost at time zero and at exhaustion of the rail range.
theorem capTime {c q r t x v b : ℝ}
    (pos : 0 < v) (cp : 0 ≤ c) (rp : 0 < r) (dt : 0 ≤ t)
    (full : x ≤ 0.1) (growth : x ≤ 0.0015 + 0.985*v*t)
    (start : q+c*0.0015 < b) (stop : v*(q+c*0.1-b) < r*0.1) :
    q+c*x-r*t < b := by
  by_cases ht : v*t ≥ 0.1
  · have u := mul_le_mul_of_nonneg_left ht rp.le
    have w : q+c*0.1-b < r*t := by
      apply lt_of_mul_lt_mul_left _ pos.le
      linarith only [u,stop]
    linarith only [w,mul_le_mul_of_nonneg_left full cp]
  · have a := mul_neg_of_neg_of_pos (sub_neg.mpr start) (sub_pos.mpr (lt_of_not_ge ht))
    linarith only [a,mul_le_mul_of_nonneg_right stop.le dt,mul_le_mul_of_nonneg_left growth cp]

theorem high {E k t x v g : ℝ} (e : 90 ≤ E) (f : E ≤ 110)
    (l : 1 ≤ k) (h : k ≤ 8)
    (mode : (g=1 ∧ v=0.000241) ∨ (g=1.1 ∧ v=0.000231))
    (dt : 0 ≤ t) (cap : x ≤ 0.1) (ramp : x ≤ 0.0015 + 0.985*v*t) :
    hQ k + (E+56.5)*x - keep k g*t < 0.02*(E+49.9) := by
  apply capTime _ (by linarith) _ dt cap ramp
  all_goals try unfold hQ
  all_goals try unfold keep
  all_goals rcases mode with ⟨rfl,rfl⟩|⟨rfl,rfl⟩ <;> linarith only [l,h,e,f]

def top (k : ℝ) := 0.01+64*1.1*0.0015+k*(1.1*1.014+0.00425)
def base := (0.1:ℝ)+64*0.000035
def rev := (0.01:ℝ)+8*1.1*0.00029
def net := (0.9:ℝ)*0.3276-0.00322-0.060-rev
def charge := base+8*0.224+1.071
def recover := (0.01:ℝ)+1.1*(64*0.0015+8*0.026)

theorem guard {k M t x : ℝ}
    (rating : (k ≤ 4 ∧ 5 ≤ M) ∨ (k ≤ 8 ∧ 10 ≤ M))
    (dt : 0 ≤ t) (cap : x ≤ 0.1) (ramp : x ≤ 0.0015+0.000315*t) :
    0.353 < M-top k-166.5*0.000315 ∧
    base+8*(0.492+1.414)+166.5*x+(top k-M)*t < 0.14*139.9 ∧
    base+8*0.492+166.5*x+(rev-0.060)*t < 0.08*139.9 ∧
    (t ≤ 10 → base+8*0.492+166.5*x+(rev-0.060)*t < 0.04*139.9) ∧
    base+8*0.0038+166.5*x+(recover-60*0.09)*t < 0.01*139.9 := by
  have s : 0.353 < M-top k-166.5*0.000315 := by
    unfold top
    rcases rating with ⟨a,b⟩|⟨a,b⟩ <;> linarith only [a,b]
  refine ⟨s,?_,?_,?_,?_⟩
  · unfold base
    linarith only [mul_le_mul_of_nonneg_right s.le dt,ramp,dt]
  · unfold base rev
    linarith only [cap,ramp,dt]
  · intro ht
    unfold base rev
    linarith only [ht,ramp,dt]
  · unfold base recover
    linarith only [dt,ramp]

theorem readLow {t x : ℝ} (dt : 0 ≤ t) (ramp : x ≤ 0.0015+0.000315*t) :
    charge+166.5*x-net*t < 0.04*139.9 ∧
    (140 ≤ t → charge+166.5*x+0.12*166.5 < net*t) := by
  unfold charge base net rev
  constructor
  · linarith only [dt,ramp]
  · intro a
    linarith only [a,ramp]

theorem rampFailure :
    (0.060-0.010+0.000001:ℝ)*228 < 0.073*160.6-0.3174 ∧
    0 < (0.060-0.01-0.000714-63*0.0000003:ℝ) ∧
    (0.1:ℝ)/228*150 < 0.066 ∧ 0.3174 < (0.10-0.066:ℝ)*160.6 := by
  norm_num

theorem stepFailure :
    0.30*146*exp (-(0.4*49)) + 64*0.0000003/0.4 + 0.000001 +
    0.00001*(18+64*0.0000003) + 0.00068*146 < 0.10 := by
  have a : exp (-(0.4*49)) ≤ 0.0000001 := by
    apply Clamp.decay (a:=2.4) <;> norm_num [Finset.sum_range_succ,Nat.factorial]
  linarith only [a]

-- A falling supply during a long precharge, on a 110 fF external line.
theorem fallFailure :
    60 / (160.6 : ℝ) < 0.374 ∧ 0.36 * (166 : ℝ) < 60 ∧
    0.30 * 166 * exp (-(0.36*50)) + 64*0.0000003/0.36 < 0.001 ∧
    (0.001:ℝ) < 0.00094*160.6 - 64*0.0000003 ∧
    0.003*166+0.000001 <
      (0.00094*160.6-64*0.0000003)/0.374*(1-exp (-(0.374*49))) +
      0.10*(1-0.374*0.00001) := by
  have h : exp (-(0.36*50)) ≤ 0.000001 := by
    apply Clamp.decay (a:=2) <;> norm_num [Finset.sum_range_succ,Nat.factorial]
  have g : exp (-(0.374*49)) ≤ 0.000001 := by
    apply Clamp.decay (a:=2) <;> norm_num [Finset.sum_range_succ,Nat.factorial]
  refine ⟨by norm_num,by norm_num,?_,by norm_num,?_⟩
  · linarith only [h]
  · norm_num
    linarith only [g]

end Moving
