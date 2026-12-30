"""Build temporary C++ headers for replay.py from the pinned parent sources."""
from pathlib import Path
import sys, os, re
S = Path(__file__).resolve().parents[1]
tmp = Path(os.environ['TMPDIR'])

def src(f):
    return (S/'src'/f).read_text()

def prepare(card):
    sys.path.insert(0,str(S))
    import regenerate
    (tmp/'params.inc').write_text(regenerate.parameters(card))
    print('PASS parameter SHA-256',regenerate.PIN,flush=True)
    patch()
    qsrc()

def patch():
    for file in ['column.hpp','enclose.hpp','cache.hpp','ports.hpp']:
        s=src(file)
        if file=='column.hpp':
            assert s.count('ref[i].qs=B(accessBox({c.V,0,i?B(0):c.V}).qs.mid());')==1
            s=s.replace('ref[i].qs=B(accessBox({c.V,0,i?B(0):c.V}).qs.mid());', '''ref[i].qs=B(accessBox({1,0,i?B(0):B(1)}).qs.mid());
            if(!i)ref[i].qs=ref[i].qs+mv(820)*(c.V-1);''')
        if file=='ports.hpp':
            assert s.count('int b=min(gh,j+step);')==s.count('Accum q;')==1
            s=s.replace('int b=min(gh,j+step);','if(!high && j<30 && i>=-20)step=5; int b=min(gh,j+step);')
            s=s.replace('Accum q;', 'if(!high && j<30 && i>=-20)ds=20; Accum q;')
        (tmp/file).write_text(s)

def qsrc():
    d=tmp/'qsrc'
    d.mkdir(exist_ok=True)
    (d/'column.hpp').write_text((tmp/'column.hpp').read_text())
    body=(tmp/'enclose.hpp').read_text()
    assert body.count('return unionInv(*this,pol,drain,gate);')==1
    body=body.replace('return unionInv(*this,pol,drain,gate);','''if(drain.hi<.25){
            // Exact endpoints of this storage tile, including gate and drain padding.
            static map<tuple<int,double,double,int>, Entry> memory;
            auto ij=slots(gate);Entry e;
            for(int j=ij.l;j<ij.h;j++){
                auto key=make_tuple(pol,drain.lo,drain.hi,j);
                auto it=memory.find(key);
                if(it==memory.end())it=memory.emplace(key,range(pol,{drain,bin5(j),0},false)).first;
                auto &u=it->second; require(u.ok,"quiet device");
                if(j==ij.l)e=u;
                else for(int t:{0,1})e.t[t].include(u.t[t]);
            }
            return e;
        }
        return unionInv(*this,pol,drain,gate);''')
    (d/'enclose.hpp').write_text(body)

def scalar():
    d=src('device.h').replace('#include "clip.h"', '''#include <bits-placeholder>
using namespace std;
using B=double;
inline B dec(B x){return x;}
inline B sq(B x){return x*x;}
template<class T> T cube(T x){return x*x*x;}
inline B inv(B x){return 1/x;}
inline B root(B x){return sqrt(x);}
inline B ex(B);inline B ln(B);template<class T> T power(T x,B y){return ex(y*ln(x));}
inline B ex(B x){return exp(x);}
inline B ln(B x){return log(x);}
inline B pos(B x){return max(x,0.);}
inline B positive(B x){return pos(x);}
inline B clipExp(B x){return x>34?5.834617425e14:x< -34?1.713908431e-15:ex(x);}
inline void require(bool ok,const char* msg){if(!ok) throw runtime_error(msg);}
'''.replace('#include <bits-placeholder>','\n'.join('#include <'+n+'>' for n in 'cmath array algorithm string stdexcept cstdio vector cstdlib'.split())))
    d=d.replace('const B Tcell(input("TL"),input("TH"));','const B Tcell=input("TL");')
    d=d.replace('x.mag()','abs(x)').replace('+sym(1e-22)','').replace('range(z).hi','z').replace('z.lo','z')
    d=d.replace(').lo>0 && flat.hi',')>0 && flat').replace('require(z<34,"theta cutoff");','')
    j=src('jet.hpp').split('using Gradient')[1].split('long calls')[0]
    j='using Box=array<double,3>; const Device card[2]={Device(true),Device(false)};\nusing Gradient'+j
    j=j.replace('    J(double a):J(B(a)){}','').replace('inline B positive(B x){return B(max(0.,x.lo),max(0.,x.hi));}','').replace('a.v.lo','a.v').replace('a.v.hi','a.v').replace('B(0,1)','0')
    s=src('law.hpp').split('// Box helpers.')[0]
    s=s[s.index('inline Four'):]
    def sub(a,b,new):
        nonlocal s
        s=s[:s.index(a)]+new+s[s.index(b,s.index(a)+1):]
    sub('inline Four','    const auto &c','inline Four calc(int pol, Box box){bool rev=box[0]<box[2];\n')
    s=s.replace('middle[pol]','card[pol]').replace('Tcell.mid()','Tcell')
    sub('        require(box','y[i].p[i]=1;', '        y[i]=J(box[i]);')
    sub('    auto tight','    const B h','    auto tight=[](J a){return a;};\n')
    sub('    require(rev?', '    T g=tight','')
    sub('        // Integrate','        loge=un','        loge.v=loge.c=log1p(e.v);\n')
    sub('    t.v=meet','    B td','')
    sub('        T q;','        auto deriv','        T q=f(voltage.v<=0);\n')
    sub('        B slope=hull','        for(int j=0;j<3','        B slope=deriv(voltage.v);\n')
    sub('        B e=ex(-arg','    };','        return ex(-arg/diff.v);\n')
    sub('    B clfix=0;', '    T dibl','    B clfix=0;\n')
    s=s.replace('w.v.hi=min(0.,w.v.hi);','').replace('w.v.lo=max(0.,w.v.lo);','')
    s=re.sub(r'meet\((s?num),.5\*dd2\*hull\(ed,B\(1\)\)\)',r'\1',s)
    s=s.replace('return arg.hi<34?r:arg.lo>34?val:hull(r,val);','return arg<34?r:val;')
    s=s.replace('B(max(fieldG.lo,cut.lo),fieldG.hi)','fieldG').replace('fieldG.lo>cut.hi?e:hull(factor,e)','e')
    s=s.replace('hull(B(z.lo)/(cc+z.lo),B(z.hi)/(cc+z.hi))','z/(cc+z)')
    s=re.sub(r'\.(lo|hi)\b','',s)
    (tmp/'scalar.hpp').write_text(d+j+s)
