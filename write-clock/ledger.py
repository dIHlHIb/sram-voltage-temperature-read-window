"""Independent integer pass. Only contact maxima and voltage hulls come from C++."""
from fractions import Fraction
from pathlib import Path
import sys

def normal(i):
    if i<4:return [(8,0),(0,8),(-8,0),(0,-8)][i]
    return (i//4*(-1 if i&2 else 1),(8-i//4)*(-1 if i&1 else 1))
faces=list(map(normal,range(32)))
assert len(set(faces))==32 and all(abs(x)+abs(y)==8 for x,y in faces)

def le(a,b):
    assert len(a)==len(b)==32 and all(x<=y for x,y in zip(a,b))

def one(path,read,proof=None):
    t,v=map(int,path.stem.split('_'))
    assert v in range(950,1050,10) and t in range(0,85,5)
    lines=iter(path.read_text().splitlines())
    def get(tag,n=32):
        key,*xs=next(lines).split()
        assert key==tag and len(xs)==n,(key,tag,len(xs))
        return tuple(map(int,xs))
    contacts=kept=0
    peak=-10**9
    peak_data=None
    def test(k,h,tag):
        nonlocal contacts,kept,peak,peak_data
        le(h,k)
        r,z,x,X,y,Y,m,*f=get(tag,39)
        assert r > 0 and 0 < z <= 32*r and -300<x<X<1370 and -300<y<Y<1370 and m>=1
        kept+=r
        contacts+=z
        for l,u,p in zip(h,k,f,strict=True):
            if p+8*m*(u-l)>peak:
                peak=p+8*m*(u-l)
                peak_data=(p,m,u,l)
        assert peak+40000<0
        return (x,X,y,Y),m
    def still(tag):
        k=get(tag)
        e,m=test(k,k,'still')
        assert m==1
        return k,e
    def motion(tag,k,n):
        here=get(tag)
        if k is not None:le(k,here)
        duration=Fraction()
        count=0
        history=[]
        while duration<n:
            after=get('to')
            e,m=test(here,after,'step')
            duration+=Fraction(1,m)
            history.append(e)
            count+=1
            here=after
        assert duration==n
        return here,history
    start=get('initial')
    idle,s=still('idle')
    assert all(q<8*b for q,b in zip(start,idle))
    rest,_=motion('settle',idle,30)
    ready,r=still('rest')
    le(rest,ready)
    outer,g=still('outer')
    le(idle,outer)
    le([idle[faces.index((b,a))] for a,b in faces],outer)
    end,e=still('end')
    k,_=motion('write',outer,30)
    le(k,end)
    mem,c=still('stored')
    le(mem,outer)
    le(ready,mem)
    le(idle,mem)
    le(end,mem)
    final,hist=motion('recover',mem,30)
    back,z=still('return')
    le(final,back)
    k,_=motion('handoff',None,24)
    primary=get('primary')
    le(k,primary)
    assert next(lines,None) is None
    p=read/'data'/f'{t}_{t+5}_{v}_{v+10}.txt'
    readk=next(line.split()[1:] for line in p.read_text().splitlines() if line.startswith('levels '))
    assert len(readk)==32
    for i,number in enumerate(readk):
        a,b=normal(i)
        assert primary[faces.index((-a,b))]<=10**6*Fraction(float.fromhex(number))
    if proof is not None:
        j=min(range(32),key=lambda j:primary[j]-k[j])
        proof.update(peak_data=peak_data, primary=(k[j],primary[j]))
    return dict(contacts=contacts,kept=kept,peak=peak,H=e[0],L=e[3],
                reserve=e[0]-v-10,stored=min(s[0],r[0],c[0]),low=max(s[3],r[3],c[3]),
                bridge=min(x-y for x,y in zip(primary,k)))
