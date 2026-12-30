"""Generate a nonrigorous point simulator. The proof uses unmodified intervals."""
from pathlib import Path
import sys
src=Path(sys.argv[1])/'src'
tmp=Path(sys.argv[2])/'scalar'
tmp.mkdir(exist_ok=True)
for f in ['interval.h','clip.h','jet.hpp','device.h','law.hpp']:
    a=(src/f).read_text()
    if f=='interval.h':
        a=a[:a.index('struct B {')]+'''struct B {
    double lo,hi;
    B(double a=0):lo(a),hi(a){}
    B(double a,double):B(a){}
    double mag()const{return abs(lo);}
    double mid()const{return lo;}
};
inline B range(B a){return a;}
inline B dec(double a){return a;}
inline B sym(double){return 0;}
inline B hull(B a,B){return a;}
inline B operator-(B a){return -a.lo;}
inline B operator+(B a,B b){return a.lo+b.lo;}
inline B operator-(B a,B b){return a.lo-b.lo;}
inline B operator*(B a,B b){return a.lo*b.lo;}
inline B inv(B a){return 1/a.lo;}
inline B operator/(B a,B b){return a.lo/b.lo;}
inline B root(B a){return std::sqrt(a.lo);}
inline B sq(B a){return a*a;}
inline B ex(B a){return std::exp(a.lo);}
inline B ln(B a){return std::log(a.lo);}
'''+a[a.index('template<class T> T sq'):]
    if f=='clip.h':
        a=a.replace('return {max(a.lo,b.lo),min(a.hi,b.hi)};', 'return a;')
    if f=='law.hpp':
        a=a.replace('if(diff.v.lo<=dec(1e-10).hi)','if(false)').replace('B e=ex(-arg/meet(diff.v,B((arg/34).lo,diff.v.hi)));','B e=ex(-arg/diff.v);')
        a=a.replace('t.v=meet(t.v,B(0,1));','').replace('d.v=meet(d.v,B(0,d.v.hi));','')
        a=a.replace('auto positiveLog=[](B x,B y){return meet(y,hull(x/(1+x),x));};','auto positiveLog=[](B x,B){return B(log1p(x.lo));};')
    (tmp/f).write_text(a)
