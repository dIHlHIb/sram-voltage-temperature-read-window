import Decay
noncomputable section
namespace Moving
open Real Set
set_option maxHeartbeats 1800000

-- A Lipschitz majorant works even for a rough continuous g.
def roof (g : ℝ → ℝ) (r t : ℝ) := ⨆ s : ℝ, g s - r * |s-t|

theorem track {g : ℝ → ℝ} {r b : ℝ} (hr : 0 ≤ r)
    (hg : ∀ s t, g s - g t ≤ b + r * |s-t|) :
    (∀ t, g t ≤ roof g r t ∧ roof g r t ≤ g t + b) ∧
    (∀ s t, roof g r s - roof g r t ≤ r * |s-t|) := by
  have bound (t : ℝ) : ∀ s, g s - r*|s-t| ≤ g t + b := by
    intro s
    linarith only [hg s t]
  have maj (t u : ℝ) : g u - r * |u-t| ≤ roof g r t := by
    unfold roof
    exact le_ciSup (show BddAbove (range (fun s => g s - r*|s-t|)) from
      ⟨g t+b, by rintro _ ⟨v,rfl⟩; exact bound t v⟩) u
  constructor
  · intro t
    exact ⟨by simpa using maj t t, ciSup_le (bound t)⟩
  · intro s t
    rw [sub_le_iff_le_add]
    unfold roof at *
    apply ciSup_le
    intro u
    have h : |u-t| ≤ |u-s| + |s-t| := by
      simpa [Real.dist_eq] using dist_triangle u s t
    linarith only [maj t u,mul_le_mul_of_nonneg_left h hr]

theorem motionCaps {m q : ℝ} (d : m ≤ 7.3) (e : q ≤ 4.5) :
    0.05 + m*0.00150 ≤ 0.061 ∧ 0.005 + m*0.000315 ≤ 0.008 ∧
    0.05 + q*0.00150 ≤ 0.057 ∧ 0.005 + q*0.000315 ≤ 0.0065 := by
  refine ⟨?_,?_,?_,?_⟩ <;> linarith

-- k is the nominal charge limit, z the translated projection, a the
-- history debit and h the excess of the roof at contact.
theorem screen {z a h k start stop lo hi : ℝ}
    (box : lo ≤ z ∧ z ≤ hi) (pre : z-a ≤ k+h)
    (cost : 0 ≤ a ∧ 0 ≤ h ∧ a+h ≤ 0.061) (time : stop ≤ k ∧ k ≤ start) :
    lo ≤ start + 0.061 ∧ (k+h ≤ z-a → stop ≤ hi) := by
  obtain ⟨_,_⟩ := box
  obtain ⟨_,_,_⟩ := cost
  obtain ⟨_,_⟩ := time
  constructor
  · linarith
  · intro
    linarith

theorem inward {x y f u t drift noise rate speed delta : ℝ}
    (t0 : 0 < t) (pre : x ≤ 0) (balance : y-x = f+u-delta+speed*t)
    (flow : f ≤ drift*t) (inj : u ≤ noise*t) (roofMove : -rate*t ≤ delta)
    (strict : drift + noise + rate + speed < 0) : y < 0 := by
  linarith only [mul_neg_of_neg_of_pos strict t0,pre,balance,flow,inj,roofMove]

theorem storage {e v : ℝ} (a : |e| ≤ 0.345001) (b : 0.95 ≤ v) :
    |e| < 0.35 ∧ e < v/2 ∧ v-e > v/2 := by
  have h := le_abs_self e
  refine ⟨?_,?_,?_⟩ <;> linarith

theorem integrated {t f z u delta : ℝ} (dt : 0 ≤ t) (bal : z = f+u-delta)
    (sz : |z| ≤ 2.084) (inj : |u| ≤ 0.05 + 0.005*t)
    (move : |delta| ≤ 4.51*(0.00150 + 0.000315*t)) :
    |f| ≤ 2.141 + 0.00643*t := by
  rw [show f = z + delta - u by linarith]
  apply (abs_sub _ _).trans
  linarith only [abs_add z delta,sz,inj,move,dt]

theorem potential {z a h k c w : ℝ} (nonneg : 0 ≤ w)
    (lower : -k-0.007 ≤ z+a) (off : 0 ≤ h ∧ h ≤ 0.007)
    (hist : 0 ≤ a ∧ a ≤ 0.05) (clip : -k ≤ c) :
    w*(-k-0.014) ≤ w*(min (z-h) c+a) ∧ w*(min (z-h) c+a) ≤ w*(c+0.05) ∧
    (z-h ≤ c → z ≤ c+0.007) ∧ (c ≤ z-h → c ≤ z) := by
  refine ⟨mul_le_mul_of_nonneg_left ?_ nonneg,mul_le_mul_of_nonneg_left ?_ nonneg,?_,?_⟩
  · rw [← min_add_add_right]
    exact le_min (by linarith [off.2]) (by linarith [hist.1])
  · exact add_le_add (min_le_right _ _) hist.2
  · intro
    linarith [off.2]
  · intro
    linarith [off.1]

-- Endpoint bounds on an integrated signal or load joint support.
theorem signal {t f i : ℝ} (dt : 0 ≤ t) (sz : |f| ≤ 2.141 + 0.00643*t)
    (credit : 0.9*0.3276*t ≤ i - 0.5*f) :
    (0.9*0.3276 - 0.00322)*t - 1.071 ≤ i := by
  linarith only [dt,credit,(abs_le.mp sz).1]

theorem load {t f g i : ℝ} (dt : 0 ≤ t) (sz : |f| ≤ 2.141 + 0.00643*t)
    (sz' : |g| ≤ 2.141 + 0.00643*t) (cap : i-0.5*f-0.16*g ≤ 1.1*1.014*t) :
    i ≤ (1.1*1.014+0.00425)*t + 1.414 := by
  linarith only [dt,cap,(abs_le.mp sz).2,(abs_le.mp sz').2]

end Moving
