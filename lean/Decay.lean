import Margin
noncomputable section
namespace Clamp
open Real
set_option maxHeartbeats 2000000

theorem decay {x a u : ℝ} (t : 8*a ≤ x) (ha : 0 ≤ a) (hu : 0 < u)
    (p : 1 ≤ u * (∑ i ∈ Finset.range 7, a^i / (Nat.factorial i : ℝ))^8) :
    exp (-x) ≤ u := by
  have b := Real.sum_le_exp_of_nonneg ha 7
  have c := pow_le_pow_left₀ (Finset.sum_nonneg (fun i _ => div_nonneg (pow_nonneg ha i) (Nat.cast_nonneg _))) b 8
  rw [← Real.exp_nat_mul] at c
  norm_num only [Nat.cast_ofNat] at c
  rw [Real.exp_neg,inv_le_iff_one_le_mul₀ (exp_pos _)]
  exact p.trans (mul_le_mul_of_nonneg_left (c.trans (Real.exp_le_exp.mpr t)) hu.le)

end Clamp
