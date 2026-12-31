"""Outward device computations. Temporary headers only, no card distribution."""
from tasks import home,moving,init,run,compile_at,Path,sp,shutil,tempfile,time,sys
import read

def replace(path,edits):
    body=path.read_text()
    for a,b in edits:
        assert body.count(a)==1,a
        body=body.replace(a,b)
    return body

def build_main(tmp,check_only=False):
    # The hot bands get a smaller gate mesh. This affects both gate indices.
    (tmp/'column.hpp').write_text(replace(tmp/'column.hpp',[
        ('for(int g=vdd-50;g<vhigh+30;g+=10)v.push_back(get(g,min(g+10,vhigh+30)));',
         '''int pitch=Tcell.lo>=75?5:10;
                    for(int g=vdd-50;g<vhigh+30;g+=pitch)v.push_back(get(g,min(g+pitch,vhigh+30)));''')]))
    # Bound p.R'(V) + K'(V) before taking absolute values. Enforce asymmetric
    # constraints on each adjacent pair. The search is only a proposal. The C++
    # audit and exact read.reduce check the actual proposal independently.
    body=replace(moving/'atlas.cpp',[
    ('Tcell.hi-Tcell.lo==5','Tcell.hi>Tcell.lo&&Tcell.hi-Tcell.lo<=5'),
    ('drift<1000000','drift<2500000'),
    ('limit=ceiling(mv(step)*stoi(argv[4]));','B speed=mv(stoi(argv[4]));'),
    ('vector<unique_ptr<Table>> tab;', 'vector<unique_ptr<Table>> tab; vector<L> upBound(n),downBound(n);'),
    ('    auto cur=levels[j+1];','''    auto ref=derivative(t.c,true);
    for(int i=0;i<N;++i){
        B slope=faces[i].dot(ref);
        upBound[j][i]=-ceiling((slope-speed)*mv(step));
        downBound[j][i]=-ceiling((-slope-speed)*mv(step));
        require(upBound[j][i]+downBound[j][i]>=0,"speed bounds");
    }
    auto cur=levels[j+1];'''),
    ('''           int bound=max(m[i],u[i]-limit);
           if(min(a[i],b[i])<bound)changed=true;
           a[i]=max(a[i],bound);b[i]=max(b[i],bound);
           if(i==0&&getenv("SMOOTH")){
               int next=a[i]-ceiling(mv(12));
               if(b[i]<next){b[i]=next;changed=true;}
           }''','''           int av=max(m[i],b[i]-upBound[j][i]);
           int bv=max(m[i],a[i]-downBound[j][i]);
           if(a[i]<av || b[i]<bv)changed=true;
           a[i]=max(a[i],av); b[i]=max(b[i],bv);'''),
    ('finish(tab,','drift=ceiling(dec(.0145)); finish(tab,')])
    if check_only:
        # The supplied vertices are just witnesses. Skip the search and stream
        # one slab's record list at a time. Audit, closure at zero word line,
        # return contraction, reference derivatives and output are unchanged.
        i=body.index(' for(int j=0;j<n;j++){')
        j=body.index(' drift=ceiling(dec(.0145)); finish(tab,',i)
        body=body[:i]+''' ifstream input("proposal.txt");
 for(auto& l:levels){
    string name;
    require(bool(input>>name)&&name=="vertex","vertex");
    for(int& x:l)require(bool(input>>x)&&x>=0&&x<3*8*U,"coordinate");
 }
 vector<Data> receipts;
 for(int j=0;j<n;j++){
    vdd=950+j*step;vhigh=vdd+step;
    tab.emplace_back(make_unique<Table>(vdd,vhigh));
    auto& t=*tab.back();
    t.prepare();
    receipts.push_back(t.audit(levels[j],levels[j+1]));
 }
''' + body[j:]
    (tmp/'atlas.cpp').write_text(body)
    (tmp/'finish.hpp').write_bytes((moving/'finish.hpp').read_bytes())
    compile_at(tmp,'atlas',tmp)

def build_extras(tmp):
    # On a Lipschitz rail take the actual reference. No roof allowance.
    q=replace(moving/'quiet.cpp',[('grid=2,n=50','grid=2,n=60'),
        ('H=mv(57),D=dec(.0065)','H=mv(50),D=dec(.0142)'),
        ('u+mv(7)','u+mv(0)'),('u+mv(64)','u+mv(50)')])
    (tmp/'quiet.cpp').write_text(q)
    compile_at(tmp,'quiet',tmp)
    compile_at(tmp,'endpoint',home)

def extras(tmp,t,root):
    for name,prefix,args in [('quiet','q',[20,120,80,27]),('endpoint','e',[])]:
        file=root/(prefix+str(t)+'.txt')
        run(tmp,name,[*args,file],t)
        print('rebuilt',file.name,flush=True)

def failure_tables(tmp,root):
    for name,tag,folder in [('adverse','adverse',home),('obstruction','no',moving)]:
        compile_at(tmp,name,folder)
        print(run(tmp,name,[root/(tag+'.txt')]),flush=True)

def main_band(tmp,t,top,m,root,proposal=None):
    path=tmp/f'{t}.txt'
    before=time.monotonic()
    try:
        if proposal is not None:
            shutil.copyfile(proposal,tmp/'proposal.txt')
        run(tmp,'atlas',[5,50000,5000+2*m,m,path],t,th=top,cwd=tmp)
    except sp.CalledProcessError as e:
        print(e.output[-800:])
        raise
    d=read.reduce(path)
    print('band',t,top,m,'sec',round(time.monotonic()-before,1),
          {k:format(float(d[k]),'.14g') for k in ('x','y','signal','speed','drift')},flush=True)
    assert max(d['x'],d['y'])<read.F('.35') and d['speed']<=read.F(m,1000)
    assert d['idleH']<read.F('.12') and d['idleL']<read.F('.08')
    if root!=tmp:shutil.copyfile(path,root/path.name)

if __name__=='__main__':
    with tempfile.TemporaryDirectory(dir=home) as f:
        tmp=Path(f)
        init(tmp)
        build_main(tmp)
        for t,h in [(83,85),(80,83)]:
            main_band(tmp,t,h,3550,home/'tables')
