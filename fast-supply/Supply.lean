import Std.Internal.Rat

/- Closed inequalities for the 45 nm moving rail proof. The report supplies the
   reductions from trajectories to these endpoints and the interval premises.
   All decimals below are exact rationals. -/
namespace Supply
open Std.Internal
abbrev Q := Rat
local instance : OfScientific Q where
  ofScientific m neg e :=
    if neg then mkRat m (10^e) else mkRat (m*10^e) 1
set_option maxHeartbeats 4000000
set_option maxRecDepth 8192

def slew : Q := 0.002
def swing : Q := 0.0255
def launch : Q := 0.007
def c : Q := 139.9
def cap : Q := 166.5
def err : Q := 64*0.00005
def base : Q := 0.1+err
def head : Q := 2.40+0.05
def rate : Q := 0.005+4.6*slew
def reverse : Q := 0.010+8*0.0004
def load (k m : Q) := m-0.010-64*0.002-k*(1.05+0.66*rate)

theorem chart :
    0.005+3.2*slew ≤ 0.0114 ∧ 0.005+3.55*slew ≤ 0.0121 ∧ 0.005+4.75*slew ≤ 0.0145 ∧
    0.005+4.6*slew ≤ 0.0142 ∧ (0.35:Q) < 0.95/2 ∧
    90+64*0.78 ≥ c ∧ 110+64*0.882 ≤ cap ∧
    0.00005*64 ≤ err ∧ 0.00005*64+0.1 ≤ base ∧
    0.66*head ≤ 1.617 ∧ 0.5*head ≤ 1.225 := by decide +kernel

theorem guards :
    launch < 0.01 ∧ load 4 5 > cap*slew ∧ load 8 10 > cap*slew ∧
    base+8*(0.50+0.66*head) < 0.14*c ∧
    reverse < 0.060 ∧ base+8*0.50+cap*(swing+4*slew) < 0.08*c ∧
    base+8*0.006 < 0.01*c ∧
    0.010+64*0.002+8*0.035+cap*slew < 60*0.09 := by decide +kernel

def signal : Q := 0.290-0.5*rate-0.060-reverse
def lateCost : Q := base+8*0.24+0.5*head
theorem low :
    signal > 0 ∧ lateCost < 0.04*c ∧
    lateCost+cap*swing < 0.04*c + signal*(swing/slew) ∧
    base+8*0.50+0.5*head+cap*(0.070+launch+swing)+(0.060+reverse)*10 <
        signal*140 := by decide +kernel

-- Selected highs use the physical drain gradients over a segment.
def upper : Q := 168
def expense : Q :=
  base+64*0.00043+64*0.000000000001*0.1+8*0.002*(0.70+swing)
def draw : Q := 0.010+64*0.000284
def cut : Q := 0.00525
def tail : Q := 9
def recentNet : Q := (0.060-draw)*tail

theorem endpoint :
    (0.78:Q) ≤ 0.784 ∧ 110+64*(0.882:Q)+8*(1-0.882) < upper ∧
    8*0.433 < c ∧ 0.00010 < (0.000284:Q) ∧
    tail*slew < 0.020 ∧ 0.020 ≤ swing ∧
    expense+8*0.433*(0.020-tail*slew) < c*(0.020-tail*slew) ∧
    draw < 6*cut ∧ cut < launch ∧ launch < 0.010 ∧
    0.030 ≤ swing+cut ∧
    expense+upper*(swing+cut-0.030) < recentNet ∧
    expense+upper*(swing+launch-0.030) < recentNet+(6*cut-draw)*(150-tail) := by
  decide +kernel

-- Nonnegative x. Take the degree-six positive partial sum at x/8,
-- raise to the eighth power, and invert for an upper bound on exp(-x).
def sq (a : Q) := a*a
def decay (x : Q) :=
  let a := x/8
  let p := 1+a*(1+a/2*(1+a/3*(1+a/4*(1+a/5*(1+a/6)))))
  1/sq (sq (sq p))

def oldDraw : Q := 64*(0.00164-0.00055)
def steady : Q := 64*0.00055
def carry : Q := 0.30*cap*0.00005+err+0.103+oldDraw*0.028/0.36
theorem age :
    0.36*cap ≤ 60 ∧ decay (0.36*28) ≤ 0.00005 ∧
    decay (0.36*10) ≤ 0.028 ∧ decay (0.36*12) ≤ 0.014 ∧
    (0.1:Q)/(1-0.028) ≤ 0.103 ∧
    1*cap ≤ 170 ∧ decay 10 ≤ 0.00005 ∧
    (0.1:Q)/(1-0.00005) ≤ 0.10001 := by decide +kernel

theorem restart :
    cap*slew+steady ≤ 60*0.00614 ∧ carry < (launch-0.00614)*c ∧
    cap*slew+steady ≤ 170*0.00218 ∧
    0.30*cap*0.00005+err+0.10001 < (0.003-0.00218)*c ∧
    cap*0.00050+steady ≤ 60*0.00198 ∧
    carry+cap*slew*0.014/0.36 < (0.003-0.00198)*c := by decide +kernel

def offLeak : Q := 64*0.0000003
def pulse : Q := 0.00001
def fall (g l r t w : Q) : Bool :=
  let f := 160.6*r-offLeak
  decide (g/160.6 < l ∧ f*0.01 > 0.001 ∧ t > 0.01+pulse ∧
          t ≤ 10 ∧ r*t ≤ swing ∧
          166*w+0.000001 < f/l*(1-decay (l*(t-0.01)))+0.1*(1-l*pulse))

theorem obstruction :
    (110:Q)+64*(0.791-0.000000000001) > 160.6 ∧
    (110:Q)+64*0.87 < 166 ∧
    (64:Q)*0.7*0.000000000001 < 0.000001 ∧
    (0.36:Q)*166 < 60 ∧ 0.30*166*decay (0.36*40)+offLeak/0.36 < 0.001 ∧
    (fall 60 0.374 0.001 7.3 0.003 && fall 60 0.374 slew 1.70 0.003 &&
     fall 60 0.374 0.00256 9.9 launch && fall 170 1.059 0.00266 9.5 0.003) = true := by
  decide +kernel

-- For the tighter restart obstruction, track charge at V + launch.
theorem shiftedFailure :
    (0.00247:Q)*10 ≤ swing ∧ (0.00247:Q)*100 ≤ 125*slew ∧
    (0.001:Q)+166*launch ≤ 1.163 ∧ (0.36:Q)*166 ≤ 60 ∧
    60*launch+offLeak-160.6*0.00247 ≤ 0.0234 ∧
    decay (0.36*(10-pulse)) ≤ 0.028 ∧
    1.163*0.028+0.0234/0.36+pulse*(18+offLeak)+0.000001 < 0.10 := by
  decide +kernel

theorem highFailure :
    (110:Q)+63*0.791+0.87 > 160.6 ∧ (110:Q)+63*0.87+0.96 < 166 ∧
    (0.010-6*0.00161-0.0000001:Q)*60000 >
        166*0.10161+0.00025*0.7+0.000001 ∧
    (0.00161-0.00160:Q)*160.6 > 0.00025*0.7+0.000001 ∧
    (0.0338:Q) = 16.9*slew ∧
    (0.0338-0.030+0.00160:Q)*160.6 - 0.40*0.0338 - 0.00025*0.7338-0.000001 >
       (0.060-0.010+0.0000001)*16.9 := by decide +kernel
end Supply
