// Start a second, overlapping proof in the read paper's primary chart after 24 ps.
// Use the original Core, but allow either drain to remain anywhere in [0,1.1].
// Earlier invariant supplies the spatial restriction during this proof.
int flip(int j){return j<4?((j%2)?j:j^2):j^2;}
void handoff(Audit& a,Hull e){
    string filename=string(getenv("READ"))+"/data/"+to_string(int(Tcell.lo))+"_"+to_string(int(Tcell.hi))+"_"+to_string(vdd)+"_"+to_string(vhigh)+".txt";
    ifstream in(filename);string name;
    while(in>>name&&name!="levels"){string line;getline(in,line);}
    require(bool(in),"read file");
    K target;
    for(int j=0;j<N;j++){
        string x;in>>x;require(bool(in),"read level");
        Dir d=make(j);int f=flip(j);
        require(make(f).a==-d.a&&make(f).b==d.b,"face");
        target[f]=out(B(stod(x))).a;
    }
    // The read reference uses physical source charge. The write-only
    // translation 0.460 * gate_offset must be absent here. Reuse raw
    // accessBox leaves before the write adjustment or any hull.
    Tab physical;
    for(int j=0;j<M;j++)
        physical[j]=grid.port(lo+j*step,-30,30,0,1100,15,50,false);
    Core c(5,true);
    array<B,2> ref;
    array<vector<Port>,2> p;
    for(int i:{0,1}){
        ref[i]=B(accessBox({rail(),0,i?B(0):rail()}).qs.mid());
        for(auto x:c.xs[i]){
            B s=c.phys(i,x);
            Accum col;
            for(int j=0;j<M;j++){
                B u=span(lo+j*step,lo+j*step+step);
                if(u.hi>=s.lo&&u.lo<=s.hi)col.push(physical[j]);
            }
            p[i].push_back(col.empty?Port{}:col.get());
        }
    }
    require(e.h>vhigh-300&&e.H<vdd+300&&e.l> -180&&e.L<350,"read domain");
    vector<Rect> a2;
    K start=blank(-50000000);
    for(auto&r:c.data){
        B H=c.phys(0,r.v[0]),L=r.v[1];
        auto outside=[](B x,B y){return x.hi<y.lo||x.lo>y.hi;};
        if(outside(H,span(e.h,e.H))||outside(L,span(e.l,e.L)))continue;
        auto node=[&](int i){
            auto s=p[i][r.index[i]];
            require(s.dd.lo>0,"no port");
            return Node{out(sign(i)*r.z[i]+s.qs-ref[i]),out(sign(i)*r.f[i]-s.is)};
        };
        // Dummy spatial indices. All actual voltage checks use the first invariant.
        a2.push_back({0,0,node(0),node(1)});
        join(start,a2.back());
    }
    for(const auto& row:a2)for(int j=0;j<N;j++)
        require(Audit::sup(row.x.q,row.y.q,j,1)<8LL*start[j],"read start");
    auto seq=path(a2,start,24,1);
    a.moves("handoff",a2,seq,1);
    a.levels("primary",target);
    int margin=INT_MAX;
    for(int j=0;j<N;j++){
        if(getenv("VERBOSE"))cout<<"join "<<j<<" "<<target[j]-seq.back()[j]<<endl;
        margin=min(margin,target[j]-seq.back()[j]);
    }
    require(margin>=2928,"read inclusion");
    cout<<"handoff "<<margin<<endl;
}
