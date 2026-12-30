"""Independent rational checks of both inverter covers, forcing, and the 2D union."""
from fractions import Fraction as Q
from pathlib import Path
from itertools import product
import csv
ROOT=Path(__file__).resolve().parent
normals=[(8,0),(0,8),(-8,0),(0,-8)]+[(i*s,(8-i)*t) for i in range(1,8) for s,t in product((1,-1),repeat=2)]
def forcing(path,step):
    levels=[0]*32
    edges=[-30,*range(30,999,40),*range(999,1080,step)]
    records=list(csv.DictReader(path.read_text().splitlines()))
    for n,row in enumerate(records):
        a,b,i,j,p=map(int,(row[k] for k in ('H','L','gH','gL','face')))
        assert -44<=a<76 and -30<=b<76
        assert 0<=i<len(edges)-1 and 0<=j<len(edges)-1 and -1<=p<32
        assert max(edges[i],edges[j])<=min(edges[i+1],edges[j+1])+60
        def vals(c):
            return tuple(Q(float.fromhex(row[c+str(k)])) for k in range(4))
        z,f=vals('z'),vals('f')
        assert all(r[0]<=r[1] and r[2]<=r[3] for r in (z,f))
        def proj(k,X,sg):
            x,y=normals[k]
            return (x*X[int(sg*x>0)]+y*X[2+int(sg*y>0)])/8
        for k in range(32):
            assert proj(k,z,-1)<=levels[k]+Q(1,20)
        if p<0:
            assert n+1==len(records) and b==70 and Q(.005*(b+1))>Q(35,100)
            print(path.name,n,'forced tile',a,b)
            return n
        assert proj(p,f,1)>=-Q(1,200)
        levels[p]=max(levels[p],proj(p,z,1))
    raise ValueError('no final tile')
def chains():
    for j,steps in enumerate([284,284,289]):
        assert forcing(ROOT/'chains'/f'original{j}.csv',20 if j<2 else 10)==steps
    for j,steps in enumerate([290,318],1):
        assert forcing(ROOT/'chains'/f'one{j}.csv',10)==steps

def edge(side,j):
    return Q(.35-1e-13 if side and j==70 else j*.005)
def geometry():
    # Verify both endpoints against the *unexpanded* physical interval using
    # exact dyadic storage edges and decimal rails. The padding also absorbs
    # the extra 2e-12 and all binary operations in the requested range.
    tests=miss=0
    for i,p in product(range(2),repeat=2):
        for j in range(-67 if i else -45,79):
            y,z=edge(1-i,j),edge(1-i,j+1)
            rail=Q(1049,1000)
            l,h=(rail-z,rail-y) if i!=p else (y,z)
            l-=Q(3,100);h+=Q(3,100)
            if Q(round(l*200),200)>l+Q('3e-12') or Q(round(h*200),200)<h-Q('3e-12'):miss+=1
            o=float(rail) if i!=p else 0.
            left,right=round((l-Q(o))*200),round((h-Q(o))*200)
            assert Q(o+left*.005)-Q('3.9e-12')<l-Q('2.1e-12') and Q(o+right*.005)+Q('3.9e-12')>h+Q('2.1e-12')
            tests+=1
    assert tests==540 and miss==270
    print('point ranges',tests,'old fallback',miss,'new missed 0')


    boxes={}
    for path in (ROOT/'data').glob('*.txt'):
        a,b,c,d=map(int,path.stem.split('_'))
        assert 0<=a<b<=85 and 950<=c<d<=1050
        boxes[a,b,c,d]=path
    assert len(boxes)==170
    def strata(pair):
        x=sorted({q[j] for q in boxes for j in pair})
        return x+[Q(i+j,2) for i,j in zip(x,x[1:])]
    T,V=strata([0,1]),strata([2,3])
    assert min(T)==0 and max(T)==85 and min(V)==950 and max(V)==1050
    multiplicity=[sum(a<=t<=b and c<=v<=d for a,b,c,d in boxes) for v,t in product(V,T)]
    assert min(multiplicity)==1 and sum((b-a)*(d-c) for a,b,c,d in boxes)==8500
    print('closed strata',len(multiplicity), 'cover counts',sorted(set(multiplicity)))

    tests=0
    for c,d in sorted(set((c,d) for a,b,c,d in boxes)):
        for side in (0,1):
            for j in range(-45 if side else -67,79):
                y,z=edge(side,j),edge(side,j+1)
                for l,h in [(y,z),(Q(c,1000)-z,Q(d,1000)-y)]:
                    for width in [0,Q('.03')]:
                        l0,h0=l-width,h+width
                        m,n=round(l0*200),round(h0*200)
                        assert Q(m,200)-Q('9e-12')<l0-Q('3e-12') and Q(n,200)+Q('9e-12')>h0+Q('3e-12')
                        assert -500<m<n<500
                        tests+=1
        gates=[-30,*range(30,c-50,40),*range(c-50,d+31,10)]
        assert gates[0]==-30 and gates[-1]==d+30 and c-50 in gates
        assert (c-300)//50*50+150<=c-110
        assert ((d+149)//50*50)>=d+100
        assert all(i<j for i,j in zip(gates,gates[1:]))
    print('continuous supply checks',tests,'including source, drain, gates and plateau')
