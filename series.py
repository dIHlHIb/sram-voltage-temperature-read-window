"""Exact arithmetic for the elementary-function error allowances."""
from fractions import Fraction as F
def dyadic(x): return F(float.fromhex(x))
from math import factorial
def tail(z,k):
    return 2*z**k/(k*(1-z*z))
z=F(1,3)
lo=2*sum(z**j/j for j in range(1,71,2))
hi=lo+tail(z,71)
v=dyadic('0x1.62e42fefa39efp-1')
assert v-F(1,2**53)<lo<hi<v+F(1,2**53)
assert max(abs(lo-v),abs(hi-v))<F(1,2**54)
# Product < 512. The reduced rounded difference has magnitude < 0.35.
u=F(1,2**53)
err=600*u/2+512*u+u
assert err<F('2e-13')
R=F('.351')
assert F('.35')+err<R and 1/(1-R)<2
# Roundoff per reduced Horner stage, including subnormal absolute errors.
e=F('4e-15')
assert 20*u<e and 1+2*R+e<2
assert 2*err+16*e+2*R**17/factorial(17)<F('1.99e-12')
Z=F('.181')
assert 8*u<F('1e-15') and 2/(1-Z*Z)<3
assert 1+2*Z*Z+e<2
assert 3*F('1e-15')+14*e+tail(Z,27)<F('9.9e-14')
print("Checked reductions, series tails and rounding allowances")
