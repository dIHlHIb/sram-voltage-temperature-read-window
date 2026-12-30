import Motion
open Real
namespace Moving
set_option maxHeartbeats 2400000

-- z bounds the ten-ps exponential and p the 28-ps exponential.
def Settles (e l p z n : ℝ) : Prop :=
  0.36 ≤ l ∧ l*(e+56.5) ≤ 60 ∧
  0.1/(1-z) ≤ n ∧
  ∀ u : ℝ, u ≤ 0.00154 ∨ u ≤ 0.0015/(1-z) →
    0.30*166.5*p + 64*0.000035 + n +
    64*1.1*(0.000486+0.000744*z)/l+(e+56.5)*u < 0.003*(e+49.9)

theorem sizes {e : ℝ} (a : 90 ≤ e) (b : e ≤ 110) :
    (e ≤ 93.5 → Settles e 0.4 0.000014 0.019 0.102) ∧
    (93.5 ≤ e → e ≤ 101 → Settles e 0.38 0.000025 0.023 0.1024) ∧
    (101 ≤ e → Settles e 0.36 0.00005 0.028 0.103) := by
  have pos : 0 ≤ e+56.5 := by linarith
  unfold Settles
  refine ⟨fun h => ?_,fun h k => ?_,fun h => ?_⟩
  all_goals refine ⟨by norm_num, by linarith, by norm_num, ?_⟩
  all_goals
    intro u hu
    rcases hu with q|q <;>
      have m := mul_le_mul_of_nonneg_left q pos <;>
      norm_num at m ⊢ <;> linarith

theorem decayBounds {t : ℝ} (dt : 28 ≤ t) :
    (exp (-(0.4*t)) ≤ 0.000014 ∧ exp (-(0.4*10)) ≤ 0.019) ∧
    (exp (-(0.38*t)) ≤ 0.000025 ∧ exp (-(0.38*10)) ≤ 0.023) ∧
    (exp (-(0.36*t)) ≤ 0.00005 ∧ exp (-(0.36*10)) ≤ 0.028) := by
  refine ⟨⟨?_,?_⟩,⟨?_,?_⟩,⟨?_,?_⟩⟩
  · apply Clamp.decay (a:=1.4)
    · linarith
    all_goals norm_num [Finset.sum_range_succ,Nat.factorial]
  · apply Clamp.decay (a:=0.5) <;> norm_num [Finset.sum_range_succ,Nat.factorial]
  · apply Clamp.decay (a:=1.33)
    · linarith
    all_goals norm_num [Finset.sum_range_succ,Nat.factorial]
  · apply Clamp.decay (a:=0.475) <;> norm_num [Finset.sum_range_succ,Nat.factorial]
  · apply Clamp.decay (a:=1.26)
    · linarith
    all_goals norm_num [Finset.sum_range_succ,Nat.factorial]
  · apply Clamp.decay (a:=0.45) <;> norm_num [Finset.sum_range_succ,Nat.factorial]

theorem lagCost {u b s l : ℝ} (hl : 0.36 ≤ l) (hs : 0 ≤ s)
    (fee : b + s / 0.36 ≤ 0.00154) (charge : u ≤ b + s / l) :
    u ≤ 0.00154 := by
  exact charge.trans ((add_le_add le_rfl
    (div_le_div_of_nonneg_left hs (by norm_num) hl)).trans fee)

theorem older {l z : ℝ} (hl : 0.36 ≤ l) (hz : 0.019 ≤ z) :
    0.000486+0.000204*exp (-(l*8))+0.00054*exp (-(l*18)) ≤
    0.000486+0.000744*z := by
  have a : exp (-(l*8)) ≤ 0.057 := by
    apply Clamp.decay (a:=0.36)
    · linarith
    all_goals norm_num [Finset.sum_range_succ,Nat.factorial]
  have b : exp (-(l*18)) ≤ 0.0016 := by
    apply Clamp.decay (a:=0.81)
    · linarith
    all_goals norm_num [Finset.sum_range_succ,Nat.factorial]
  linarith only [a,b,hz]
end Moving
