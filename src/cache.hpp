// Reuse intervals on an absolute terminal mesh. The source, gate and
// drain axes cover the original CLOSED decimal endpoints and actual tiles.
int vhigh=1050;
B rail(){return span(vdd,vhigh);}
int index5(double x){return int(round(200*x));}
B bin5(int j,int n=1){return span(5*j,5*(j+n))+sym(1.e-11);}
struct Slab{int l,h;};
Slab slots(B a){
    int l=index5(a.lo),h=index5(a.hi);
    if(bin5(l).lo>a.lo)--l;
    if(bin5(h-1).hi<a.hi)++h;
    h=max(h,l+1);
    require(bin5(l).lo<=a.lo&&bin5(h-1).hi>=a.hi,"mesh gap");
    return {l,h};
}
unordered_map<long,Entry> inlookup;
Entry unionInv(Eval& engine,int pol,B a,B b){
    auto x=slots(a),y=slots(b);
    Entry e;bool first=true;
    for(int i=x.l;i<x.h;i++)for(int j=y.l;j<y.h;j++){
        require(abs(i)<500&&abs(j)<500,"key");
        long key=(pol*1000+i)*1000+j;
        auto it=inlookup.find(key);
        if(it==inlookup.end()){
           auto m=engine.range(pol,{bin5(i),bin5(j),0},false);
           require(m.ok,"inv");
           it=inlookup.emplace(key,m).first;
        }
        if(first)e=it->second;
        else for(int t:{0,1})e.t[t].include(it->second.t[t]);
        first=false;
    }
    return e;
}
