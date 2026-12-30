import Std.Internal.Rat

/- Self-contained numerical part of the proof for Lean 4.19.
   Decimal literals here are fractions. All denominators used are positive.
   Closed tests are reduced by the kernel. No data are compiled to native code.
   PROOF.md explains the continuous arguments and the endpoint reductions. -/
namespace Clock
open Std.Internal
abbrev Q := Rat
local instance : OfScientific Q where
  ofScientific m neg e :=
    if neg then mkRat m (10^e) else mkRat (m*10^e) 1

set_option maxHeartbeats 4000000
set_option maxRecDepth 8192

-- T indexes times. Write f u t = g(u) - r|u-t|, upper t = g(t)+b,
-- shift s t x = x + r|s-t|. Supply the two defining properties of
-- a supremum and the triangle inequality on each individual cone.
theorem envelope {T B : Type} [LE B]
    (trans : ∀ {x y z : B}, x ≤ y → y ≤ z → x ≤ z)
    (g upper w : T → B) (f : T → T → B) (shift : T → T → B → B)
    (self : ∀ t, f t t = g t)
    (covers : ∀ t u, f u t ≤ w t)
    (least : ∀ t z, (∀ u, f u t ≤ z) → w t ≤ z)
    (growth : ∀ u t, f u t ≤ upper t)
    (triangle : ∀ u s t, f u s ≤ shift s t (f u t))
    (mono : ∀ s t x y, x ≤ y → shift s t x ≤ shift s t y) :
    (∀ t, g t ≤ w t ∧ w t ≤ upper t) ∧
    (∀ s t, w s ≤ shift s t (w t)) := by
  constructor
  · intro t
    exact ⟨self t ▸ covers t t, least t _ (fun u => growth u t)⟩
  · intro s t
    exact least s _ (fun u => trans (triangle u s t) (mono s t _ _ (covers t u)))

-- Integrated face contributions on a left interval. Include the signed
-- change of the roof and the full contraction decrement in the last term.
theorem contact {B : Type} [LE B] [LT B] [Add B]
    (plus : ∀ {a b c d : B}, a ≤ b → c ≤ d → a+c ≤ b+d)
    (strict : ∀ {a b c : B}, a ≤ b → b < c → a < c)
    {x y zero f n m F N M : B} (pre : x ≤ zero)
    (balance : y = x+f+n+m) (drift : f ≤ F) (noise : n ≤ N) (motion : m ≤ M)
    (slack : zero+F+N+M < zero) : y < zero := by
  rw [balance]
  exact strict (plus (plus (plus pre drift) noise) motion) slack

theorem motion :
    (0.05:Q) + 7.3*0.0015 ≤ 0.061 ∧ (0.005:Q) + 7.3*0.000315 ≤ 0.008 ∧
    (0.05:Q) + 4.5*0.0015 ≤ 0.057 ∧ (0.005:Q) + 4.5*0.000315 ≤ 0.0065 ∧
    (0.345001:Q) < 0.350 ∧ (0.350:Q) < 0.950/2 := by decide +kernel

theorem flow :
    (2.084:Q)+0.05+4.51*0.0015 ≤ 2.141 ∧ (0.005:Q)+4.51*0.000315 ≤ 0.00643 ∧
    (0.5:Q)*2.141 ≤ 1.071 ∧ (0.5:Q)*0.00643 ≤ 0.00322 ∧
    (0.66:Q)*2.141 ≤ 1.414 ∧ (0.66:Q)*0.00643 ≤ 0.00425 := by decide +kernel

-- For each widening, the start and cap-time tests are affine in k and E.
def keeper (k E g v : Q) : Bool :=
  let q := 0.10 + (64-k)*0.000410 + k*0.148
  let r := 0.050 - g*((64-k)*0.0002533 + k*0.000027)
  let b := 0.02*(E+49.9)
  decide (0 < r ∧ q+(E+56.5)*0.0015 < b ∧ v*(q+(E+56.5)*0.1-b) < 0.1*r)

def corners (g v : Q) : Bool :=
  keeper 1 90 g v && keeper 8 90 g v && keeper 1 110 g v && keeper 8 110 g v

theorem high : corners 1 0.000241 && corners 1.1 0.000231 := by decide +kernel

def base : Q := 0.1+64*0.000035
def reverse : Q := 0.01+8*1.1*0.00029
def net : Q := 0.9*0.3276-0.00322-0.060-reverse
def charge : Q := base+8*0.224+1.071
def drag : Q := 166.5*0.000315
def head : Q := 166.5*0.0015
def rating (k M : Q) : Q := M-0.01-64*1.1*0.0015-k*(1.1*1.014+0.00425)-drag

theorem guards :
    0.353 < rating 4 5 ∧ 0.353 < rating 8 10 ∧
    base+8*(0.492+1.414)+head < 0.14*139.9 ∧
    base+8*0.0038+head < 0.01*139.9 ∧
    0.01+1.1*(64*0.0015+8*0.026)+drag < 60*0.09 := by decide +kernel

def sink (t x : Q) := base+8*0.492+166.5*x+(reverse-0.060)*t
theorem reverseGuard :
    reverse < 0.060 ∧ sink 0 0.0015 < 0.04*139.9 ∧
    sink 10 (0.0015+0.000315*10) < 0.04*139.9 ∧
    sink ((0.1-0.0015)/0.000315) 0.1 < 0.08*139.9 := by decide +kernel

theorem low : drag < net ∧ charge+head < 0.04*139.9 ∧
    charge+head+0.12*166.5 < (net-drag)*140 := by decide +kernel

-- Positive Taylor sum through degree six, raised to the eighth power.
-- For x≥0 the reciprocal is an upper bound on exp(-x).
def sq (a : Q) := a*a
def decay (x : Q) :=
  let a := x/8
  let p := 1+a*(1+a/2*(1+a/3*(1+a/4*(1+a/5*(1+a/6)))))
  1/sq (sq (sq p))

def settle (a b l p z n : Q) : Bool :=
  let pay (e u : Q) := decide (0.30*166.5*p+64*0.000035+n+
    64*1.1*(0.000486+0.000744*z)/l+(e+56.5)*u+0.00010 < 0.003*(e+49.9))
  decide (0.36 ≤ l ∧ l*(b+56.5) ≤ 60 ∧ decay (28*l) ≤ p ∧
    decay (10*l) ≤ z ∧ 0.019 ≤ z ∧ z < 1 ∧ 0.1/(1-z) ≤ n) &&
  pay a 0.00154 && pay a (0.0015/(1-z)) && pay b 0.00154 && pay b (0.0015/(1-z))

theorem older :
    decay (0.36*8) ≤ 0.057 ∧ decay (0.36*18) ≤ 0.0016 ∧
    (0.000204:Q)*0.057 + 0.00054*0.0016 ≤ 0.000744*0.019 := by decide +kernel

theorem restart :
    settle 90 93.5 0.40 0.000014 0.019 0.102 &&
    settle 93.5 101 0.38 0.000025 0.023 0.1024 &&
    settle 101 110 0.36 0.00005 0.028 0.103 := by decide +kernel

theorem riseFailure :
    (0.060-0.010+0.000001:Q)*228 < 0.073*160.6-0.3174 ∧
    0 < (0.060-0.01-0.000714-63*0.0000003:Q) ∧
    (0.1:Q)/228*150 < 0.066 ∧ 0.3174 < (0.10-0.066:Q)*160.6 := by decide +kernel

theorem stepFailure :
    0.30*146*decay (0.4*49) + 64*0.0000003/0.4 + 0.000001 +
    0.00001*(18+64*0.0000003) + 0.00068*146 < 0.10 := by decide +kernel

theorem fallFailure :
    60 / (160.6 : Q) < 0.374 ∧ 0.36 * (166 : Q) < 60 ∧
    0.30 * 166 * decay (0.36*50) + 64*0.0000003/0.36 < 0.001 ∧
    (0.001:Q) < 0.00094*160.6 - 64*0.0000003 ∧
    0.003*166+0.000001 <
      (0.00094*160.6-64*0.0000003)/0.374*(1-decay (0.374*49)) +
      0.10*(1-0.374*0.00001) := by decide +kernel

end Clock
