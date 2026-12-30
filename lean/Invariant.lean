import Decay
import Forced

noncomputable section
namespace Store
open Clamp
set_option maxHeartbeats 1200000

/-- All constants are in V, ps, fC and mA. -/
structure Face where
  x : ℝ
  y : ℝ
  unit : |x| + |y| = 1

def dot (n : Face) (a b : ℝ) := n.x*a + n.y*b
def debt (n : Face) (a b : ℝ) := |n.x| * a + |n.y| * b

theorem budget (n : Face) {a b : ℝ} (ha : a ∈ Set.Icc 0 0.05)
    (hb : b ∈ Set.Icc 0 0.05) : debt n a b ∈ Set.Icc 0 0.05 := by
  unfold debt
  constructor
  · exact add_nonneg (mul_nonneg (abs_nonneg _) ha.1) (mul_nonneg (abs_nonneg _) hb.1)
  · linarith only [mul_le_mul_of_nonneg_left ha.2 (abs_nonneg n.x),
      mul_le_mul_of_nonneg_left hb.2 (abs_nonneg n.y), n.unit]

/-- Signed injections on a whole segment can be charged to the increase
of the two absolute histories plus the common persistent rate. -/
theorem noise (n : Face) {a b h g t : ℝ}
    (ha : |a| ≤ h + 0.005*t) (hb : |b| ≤ g + 0.005*t) :
    dot n a b - debt n h g ≤ 0.005*t := by
  have one (x u v : ℝ) (hu : |u| ≤ v + 0.005*t) :
      x*u ≤ |x| * (v+0.005*t) := by
    apply (le_abs_self _).trans
    rw [abs_mul]
    exact mul_le_mul_of_nonneg_left hu (abs_nonneg x)
  unfold dot debt
  linarith only [one n.x a h ha, one n.y b g hb, congrArg (fun z : ℝ => z*t) n.unit]

/-- Fixed offsets allow a change of reference without a current term. -/
theorem translate (n : Face) (a b c d r s : ℝ) :
    dot n (c-r) (d-s) - dot n (a-r) (b-s) = dot n (c-a) (d-b) := by
  unfold dot
  ring

structure Step (table : Set Record) (start stop : Level) : Prop where
  order : ∀ i, stop i ≤ start i
  inward : ∀ r ∈ table, kept start r → ∀ i, stop i ≤ r.upper i →
    r.drift i + 0.005 + (start i-stop i) < 0
  safe : ∀ r ∈ table, kept start r → r.lowEdge ≤ 0.35

theorem screen {r : Record} {z h k now : Level}
    (lo : ∀ i, r.lower i ≤ z i) (cost : ∀ i, h i ≤ 0.05)
    (pre : ∀ i, z i-h i ≤ now i) (ord : ∀ i, now i ≤ k i) :
    kept k r := by
  intro i
  linarith only [lo i,cost i,pre i,ord i]

theorem contact {table : Set Record} {r : Record} {a b z h now : Level}
    (valid : Step table a b) (mem : r ∈ table)
    (lo : ∀ i, r.lower i ≤ z i) (hi : ∀ i, z i ≤ r.upper i)
    (cost : ∀ i, h i ∈ Set.Icc 0 0.05) (pre : ∀ i, z i-h i ≤ now i)
    (ord : ∀ i, now i ∈ Set.Icc (b i) (a i)) (i : Fin 32)
    (hit : now i ≤ z i-h i) :
    r.lowEdge ≤ 0.35 ∧ r.drift i + 0.005 + (a i-b i) < 0 := by
  have keep := screen lo (fun j => (cost j).2) pre (fun j => (ord j).2)
  refine ⟨valid.safe r mem keep, valid.inward r mem keep i ?_⟩
  linarith only [hi i,hit,(cost i).1,(ord i).1]

/-- A left segment with the checked ceiling cannot end on or over
the moving face. Finding such a neighborhood is an analytic premise. -/
theorem leftSegment (n : Face) {f a b h g t speed u x y : ℝ}
    (dt : 0 < t) (slack : u + 0.005 + speed < 0)
    (ha : |a| ≤ h + 0.005*t) (hb : |b| ≤ g + 0.005*t)
    (bound : f ≤ u*t)
    (balance : y-x = f + dot n a b - debt n h g + speed*t)
    (start : x ≤ 0) : y < 0 := by
  linarith only [mul_neg_of_neg_of_pos slack dt,noise n ha hb,bound,balance,start]

/-- The second atlas needs only the zero-word-line subset of the first. -/
theorem handoff {r : Record} {z h k : Level}
    (bound : ∀ i, z i ≤ r.upper i) (cap : ∀ i, r.upper i < k i)
    (cost : ∀ i, 0 ≤ h i) : ∀ i, z i - h i < k i := by
  intro i
  linarith only [bound i,cap i,cost i]

theorem support {flow inj dz span t i : ℝ}
    (bal : dz = flow + inj) (charge : |dz| ≤ span)
    (noiseBound : |inj| ≤ 0.005*t + 0.05)
    (sig : 0.29*t ≤ i - 0.5*flow) :
    0.2875*t - 0.5*(span + 0.05) ≤ i := by
  linarith only [sig,(abs_le.mp (Clamp.history bal charge noiseBound)).1]

end Store
