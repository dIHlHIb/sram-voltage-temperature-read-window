import Mathlib.Tactic.Linarith
import Mathlib.Tactic.NormNum
import Mathlib.Analysis.SpecialFunctions.Exp

noncomputable section
namespace Clamp
set_option maxHeartbeats 1000000

/-- Outward change, using the magnitude at each end separately. -/
def InBand (w l u x : ℝ) : Prop := l - w*|l| ≤ x ∧ x ≤ u + w*|u|

theorem widen {v w l u x : ℝ} (h : v ≤ w) (a : InBand v l u x) :
    InBand w l u x :=
  ⟨(sub_le_sub_left (mul_le_mul_of_nonneg_right h (abs_nonneg l)) _).trans a.1,
    a.2.trans (add_le_add_left (mul_le_mul_of_nonneg_right h (abs_nonneg u)) _)⟩

theorem gain {w l u x g : ℝ} (gx : 0 ≤ g)
    (lo : 1-w ≤ g) (hi : g ≤ 1+w) (a : l ≤ x) (b : x ≤ u) :
    InBand w l u (g*x) := by
  constructor
  · apply le_trans _ (mul_le_mul_of_nonneg_left a gx)
    rcases le_total 0 l with h|h
    · rw [abs_of_nonneg h]
      linarith only [mul_le_mul_of_nonneg_right lo h]
    · rw [abs_of_nonpos h]
      linarith only [mul_le_mul_of_nonpos_right hi h]
  · apply le_trans (mul_le_mul_of_nonneg_left b gx)
    rcases le_total 0 u with h|h
    · rw [abs_of_nonneg h]
      linarith only [mul_le_mul_of_nonneg_right hi h]
    · rw [abs_of_nonpos h]
      linarith only [mul_le_mul_of_nonpos_right lo h]

/-- Integrated signed storage change z(t)-z(s)=flow+injection. -/
theorem history {flow inj dz span t : ℝ}
    (bal : dz = flow + inj) (charge : |dz| ≤ span)
    (noise : |inj| ≤ 0.005*t + 0.05) :
    |flow| ≤ span + 0.005*t + 0.05 := by
  rw [show flow = dz - inj by linarith]
  exact (abs_sub _ _).trans ((add_le_add charge noise).trans (by linarith))

end Clamp
