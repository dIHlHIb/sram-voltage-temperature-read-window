#include "boxes.hpp"
#include "contract.hpp"

#include "proof.hpp"
#include "drive.hpp"
#include "handoff.hpp"

void run(int v){
    require(v>=950&&v<=1040&&v%10==0&&Tcell.lo>=0&&Tcell.hi<=85&&Tcell.hi-Tcell.lo==5,"domain");
    int n;
    vdd=v;vhigh=v+10;
    auto prefix=string(getenv("OUT"))+"/"+to_string(int(Tcell.lo))+"_"+to_string(vdd);
    Table t;
    auto off=t.cells(t.off,t.off);
    K start=blank(-50000000);
    for(auto&r:off)if(r.h+step>=vdd-101&&r.h<=vhigh+71&&r.l+step>=-56&&r.l<=56)join(start,r);
    K idle=steady(off,start);
    auto settling=path(off,idle,30,1);
    K ready=settling.back();
    vector<Rect> all=off;
    all.reserve(M*M*28);
    for(int j=0;j<vhigh;j+=40){
        auto [a,b]=t.drive(j-30,min(vhigh,j+40)+30,false);
        auto cells=t.cells(a,b);
        all.insert(all.end(),cells.begin(),cells.end());
    }
    K g=steady(all,idle,true);
    stats("free");
    Audit audit(prefix);
    audit.start(off,idle);
    Hull s=audit.stationary("idle",off,idle);
    audit.moves("settle",off,settling,1);
    Hull r=audit.stationary("rest",off,ready);
    Hull e=audit.stationary("outer",all,g);
    s.show("start");r.show("rest");e.show("outer");
    audit.hand(idle,g);audit.hand(idle,g,true);
    K k=idle;
    Tab a,b;
    for(int i=0;i<M;i++){
        int x=lo+i*step;
        a[i]=grid.port(x,vdd-50,vhigh+30,vdd-50,vhigh+50,5,10);
        b[i]=grid.port(x,vdd-50,vhigh+30,0,80,5,5);
    }
    auto pl=t.cells(a,b);
    vector<K> seq;
    for(n=1;n<=16;n*=2){
        seq=path(pl,g,30,n);
        auto last=bounds(choose(pl,seq.back()),seq.back());
        if(last.h>=max(680,vhigh-320)&&last.L<=180)break;
    }
    require(n<=16,"deadline");
    cout<<"sub "<<n<<endl;
    auto end=seq.back();
    auto final=audit.stationary("end",pl,end);
    final.show("end");
    audit.moves("write",pl,seq,n);
    larger(k,end);
    auto m=steady(all,k);
    auto c=audit.stationary("stored",all,m);
    audit.hand(m,g);
    audit.hand(k,m);audit.hand(ready,m);
    c.show("memory");
    auto rec=path(off,m,30,1);
    audit.moves("recover",off,rec,1);
    auto z=audit.stationary("return",off,rec.back());
    z.show("return");
    require(final.h>=max(680,vhigh-320)&&final.L<=140,"voltage");
    require(min({c.h,s.h,r.h})>=555&&max({c.L,s.L,r.L})<=265,"retention");
    auto common=bounds(choose(off,rec[24]),rec[24]);
    handoff(audit,common);
    ofstream ports(prefix+".ports");
    Hull both{min(z.h,r.h),max(z.H,r.H),min(z.l,r.l),max(z.L,r.L)};
    drive(ports,t,s,both,e,c);
    ports.close();require(ports.good(),"driver");
    audit.file.close();require(audit.file.good(),"write");
    cout<<"seconds "<<clock()/1e6<<endl;
}
int main(int argc,char**argv)try{
    setvbuf(stdout,0,_IOLBF,0);
    for(int i=1;i<argc;i++)run(atoi(argv[i]));
}catch(exception&e){cerr<<e.what()<<endl;return 1;}
