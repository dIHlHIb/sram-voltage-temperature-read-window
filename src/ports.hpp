unordered_map<long long,Port> saved;
// Use fixed bins on absolute source and gate. Vary their size with drive.
Port coverPort(B s,int dl,int dh,int gl,int gh){
    auto x=slots(s);
    Accum p;
    require(dl==vdd-300 && dh==vhigh+100,"drain domain");
    for(int i=x.l;i<x.h;i++){
      // A one-time union of drain ranges for each gate and source.
      // Always use the tight upper drain endpoint in the high-rail slab.
      for(int j=gl;j<gh;){
        bool high=i>=90;
        int step=high?(j<750?40:10):(j<350?30:j<800?15:5);
        int b=min(gh,j+step);
        int l=dl/50*50,h=((dh+49)/50)*50;
        require(l>=650&&h<=1150&&abs(i)<400&&j>=-30&&b<=1080,"cache key");
        long long key=((((1LL*i*1200+j)*1200+b)*1200+l)*1200+h);
        auto it=saved.find(key);
        if(it==saved.end()){
            int ds=high?50:(j<350?50:j<800?40:20);
            Accum q;
            for(int d=l;d<h;d+=ds)
                {
                    auto chunk=accessBox({span(d,min(d+ds,h)),span(j,b),bin5(i)});
                    if(d+ds>=l+150)chunk.nearFloor=chunk.id.lo;
                    q.push(chunk);
                }
            it=saved.emplace(key,q.get()).first;
        }
        p.push(it->second);j=b;
      }
    }
    return p.get();
}
