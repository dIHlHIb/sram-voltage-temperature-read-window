"""Report point integration diagnostics. These are never proof inputs."""
from collections import defaultdict
import sys

def rows(path):
    for line in open(path):
        t,v,b,h,r,u,n,m,*z=line.split(',')
        yield tuple(map(int,(t,v,b,h,r,u,n,m))),tuple(map(float,z))

def report(path):
    by=defaultdict(dict)
    for (t,v,b,h,r,u,n,m),z in rows(path):
        by[t,v,b,h,r,u][n,m]=z
    assert len(by)==25*2*2*68
    diff=[0,0]
    for k,a in by.items():
        if (40,1) in a:
            for j,alt in enumerate([(10,1),(40,0)]):
                diff[j]=max(diff[j],max(abs(x-y) for x,y in zip(a[40,1][2:4],a[alt][2:4])))
    print('Max abs voltage discrepancy at deadline, V, coarse and explicit',diff)
    for h in [0,1]:
        z=[(k,a.get((40,1),a[10,1])) for k,a in by.items() if k[3]==h]
        if h:
            print('Lowest H, highest L throughout half select')
            print(min(z,key=lambda a:a[1][4]),max(z,key=lambda a:a[1][5]))
            print('half-select sign misses',sum(v[4]<=k[1]/2000 or v[5]>=k[1]/2000 for k,v in z))
        else:
            print('misses at 30 ps',sum(v[2]<max(.680,k[1]/1000-.32) or v[3]>.18 for k,v in z))
            print('largest translated and absolute crossing estimates')
            for j in (0,1):
                print(max(z,key=lambda a:a[1][j]))
            for t in (0,27,45,65,85):
                print(t,[max(v[1] for k,v in z if k[:2]==(t,b)) for b in range(950,1051,25)])
    print('key = C, mV, mask, half, rise, burst. Values = translated ps, absolute ps, H,L at deadline, Hmin,Lmax, H,L after fall.')
if __name__=='__main__':
    report(sys.argv[1])
