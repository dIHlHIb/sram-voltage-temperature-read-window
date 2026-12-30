import Barrier
open Write

/- These are integer envelope checks. Projections have denominator eight
   and are stored with that denominator cleared. -/
def SafePeak (peak : Int) := peak + 40000 ≤ -1
def Dominated (p : Int) (c : Layer) :=
  ∀ i, c.h i ≤ c.k i ∧ c.peak i + c.speed * (c.k i - c.h i) ≤ p

theorem layer_of_maximum {p : Int} {c : Layer} (ok : SafePeak p)
    (bound : Dominated p c) : c.Pass 40000 := by
  intro i
  obtain ⟨le, h⟩ := bound i
  unfold SafePeak at ok
  exact ⟨le, by omega⟩

theorem contacts {p : Int} {c : Layer} (ok : SafePeak p)
    (bound : Dominated p c) {R : Type} [LE R] [Add R] {a : Axis R}
    (s : Segment a c 400000 40000) (audit : s.Audit)
    (init : Inside a c.k (s.x s.start)) : Inside a c.h (s.x s.stop) :=
  s.transfer (layer_of_maximum ok bound) audit init

/-- Contact bound, history and levels before and after changing origins. -/
theorem shift_origin {R : Type} [LE R] [Add R] {a : Axis R}
    {k h : Level} {x y : State R} (p : Face → Face)
    (extra : Level) (levels : ∀ i, k (p i) + extra i ≤ h i)
    (translate : ∀ i, y.q i ≤ x.q (p i) + a.z (extra i))
    (hist : ∀ i, y.mem i = x.mem (p i))
    (old : Inside a k x) : Inside a h y := by
  intro i hit
  rw [hist] at hit
  have w := a.trans (a.add (a.mono (levels i)) (a.refl _)) (a.trans hit (translate i))
  rw [← a.plus, a.swap] at w
  exact old (p i) (a.cancel w)

def Logic (h l : Int) := 525 < h ∧ l < 475
theorem signs {h l v : Int} (b : Logic h l) (box : 950 ≤ v ∧ v ≤ 1050) :
    v < 2*h ∧ 2*l < v := by
  unfold Logic at b
  omega

/-- Trace includes the state carrying both charge and history.
    The read and write closure hypotheses can use different internal charts. -/
inductive Op | read | write | idle
inductive Trace {S : Type} (exec : Op → S → S → Prop) : S → List Op → S → Prop
  | nil (x) : Trace exec x [] x
  | more {x y z o ops} : exec o x y → Trace exec y ops z → Trace exec x (o :: ops) z

theorem mix {S : Type} {exec : Op → S → S → Prop} {ready : S → Prop}
    (rd : ∀ x y, ready x → exec .read x y → ready y)
    (wr : ∀ x y, ready x → exec .write x y → ready y)
    (waitSlot : ∀ x y, ready x → exec .idle x y → ready y)
    {x y : S} {ops : List Op} (path : Trace exec x ops y) (init : ready x) : ready y := by
  induction path with
  | nil => exact init
  | @more a b c op ops head _ tail =>
    apply tail
    cases op with
    | read => exact rd a b init head
    | write => exact wr a b init head
    | idle => exact waitSlot a b init head

#print axioms contacts
#print axioms shift_origin
#print axioms signs
#print axioms mix

theorem tinyBox {qp qm : Int} (separated : 80000 ≤ qp-qm)
    (width : qp-qm < 10000) : False := by omega

def witness (p m k h worst enter limit : Int) :=
  h ≤ k ∧ p + 8*m*(k-h) = worst ∧ p + 40000 + 8*m*(k-h) < 0 ∧ enter ≤ limit

#print axioms tinyBox
