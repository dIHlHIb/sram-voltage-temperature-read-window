// Per-port enclosures for last crossings and missed deadlines.
// The other 63 rows reach 'rest' during all-off setup. Charge displacement
// at off endpoints can also be bounded directly by reference to actual rails.
Port hullPort(const Tab& table,Hull v){
    Accum acc;
    for(int j=0;j<M;j++){
        int x=lo+j*step;
        if((x>=v.h&&x<v.H)||(x>=v.l&&x<v.L))acc.push(table[j]);
    }
    return acc.get();
}
B crossCost(const Tab&t,Hull v){
    B b(0);
    for(int i:{0,1}){
        Hull e=i?Hull{v.l,v.L,v.l,v.L}:Hull{v.h,v.H,v.h,v.H};
        Port p=hullPort(t,e);
        b=hull(b,p.ds*mv(e.H-e.h));
    }
    return b;
}
Port subset(int l,int h,Hull v){
    Accum acc;
    for(int j=0;j<M;j++){
        int x=lo+j*step;
        if((x>=v.h&&x<v.H)||(x>=v.l&&x<v.L))
            acc.push(grid.port(x,-30,30,l,h,5,25));
    }
    return acc.get();
}
void drive(ostream& out,Table&t,Hull start,Hull rest,Hull g,Hull m){
    auto print=[&](string key,Port p,B pay=B(0)){
        auto emit=[&](B x){
            Bound v=::out(x);
            out<<' '<<v.a<<' '<<v.b;
        };
        out<<key;
        emit(p.id);emit(p.qd);emit(p.dd);emit(pay);
        out<<'\n';
    };
    for(auto [tag,h]:vector<pair<string,Hull>>{{"start",start},{"rest",rest},{"free",g},{"cool",m}})
        print(tag,hullPort(t.off,h),crossCost(t.off,h));
    Accum ports[2];
    for(int j=0;j<vhigh;j+=40){
        auto [a,b]=t.drive(j-30,min(vhigh,j+40)+30,false);
        ports[0].push(hullPort(a,{g.h,g.H,g.h,g.H}));
        ports[1].push(hullPort(b,{g.l,g.L,g.l,g.L}));
    }
    print("high",ports[0].get());print("low",ports[1].get());
    print("sHi",subset(vdd-3,vhigh+3,start));
    print("sLo",subset(83,vhigh+50,rest));
    print("rHi",subset(0,vhigh-33,rest));
    print("rMid",subset(0,vhigh-290,rest));
    print("rLo",subset(0,vhigh+50,m));
    print("near",subset(vdd-50,vhigh+50,rest),crossCost(t.off,rest));
}
