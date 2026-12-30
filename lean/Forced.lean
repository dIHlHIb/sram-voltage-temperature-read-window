import Margin
noncomputable section
namespace Clamp

/-- Each entry uses both projections of the charge rectangle and the
upper projection of the flow rectangle on the same 32 normals. -/
abbrev Level := Fin 32 → ℝ
structure Record where
  lower : Level
  upper : Level
  drift : Level
  lowEdge : ℝ

def kept (b : Level) (r : Record) := ∀ p, r.lower p ≤ b p + 0.05

structure Accepted (atlas : Set Record) (k : Level) : Prop where
  seed : ∀ p, 0 ≤ k p
  contact : ∀ r ∈ atlas, kept k r → ∀ p, k p ≤ r.upper p → r.drift p + 0.005 < 0
  chart : ∀ r ∈ atlas, kept k r → r.lowEdge ≤ 0.35

/-- A sparse witness may skip any number of rows and revisit a row. -/
inductive Forced (atlas : Set Record) : Level → Prop
  | zero : Forced atlas (fun _ => 0)
  | step {b : Level} (r : Record) (p : Fin 32)
      (prev : Forced atlas b) (mem : r ∈ atlas) (inside : kept b r)
      (outward : 0 ≤ r.drift p + 0.005) :
      Forced atlas (fun j => if j = p then max (b j) (r.upper j) else b j)

theorem keptMono {b k : Level} {r : Record} (h : ∀ p, b p ≤ k p) (a : kept b r) :
    kept k r := fun p => (a p).trans (add_le_add_right (h p) _)

theorem forcedBound {atlas : Set Record} {b k : Level}
    (c : Accepted atlas k) (proof : Forced atlas b) : ∀ p, b p ≤ k p := by
  induction proof with
  | zero => exact c.seed
  | step r p _ mem inside outward ih =>
    have h := c.contact r mem (keptMono ih inside) p
    have g : r.upper p < k p := lt_of_not_ge (fun ge => not_lt_of_ge outward (h ge))
    intro j
    by_cases e : j = p
    · subst j
      simp only [if_pos rfl]; exact max_le (ih p) g.le
    · simp only [if_neg e]; exact ih j

theorem impossible {atlas : Set Record} {b : Level} {r : Record}
    (proof : Forced atlas b) (mem : r ∈ atlas) (inside : kept b r)
    (outside : 0.35 < r.lowEdge) : ¬ ∃ k, Accepted atlas k := by
  rintro ⟨k,c⟩
  exact not_lt_of_ge (c.chart r mem (keptMono (forcedBound c proof) inside)) outside
end Clamp

