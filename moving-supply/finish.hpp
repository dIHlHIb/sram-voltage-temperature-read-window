// A single return chart for the full range, with the same history throughout.
using Tables=vector<unique_ptr<Table>>;
B val(int x){return B(realq(x));}
Two derivative(Core& c,bool main){
   B x=main?c.xs[0][c.zero[0]+16].lo:0,y=main?c.xs[1][c.zero[1]+55].lo:0;
   // inverter n H and p L depend on V at normalized D, the other two at G
   auto nh=c.inv(0,x,y,0,.01),ph=c.inv(0,x,y,1,.01);
   auto nl=c.inv(1,y,x,0,.01),pl=c.inv(1,y,x,1,.01);
   require(nh.ok&&ph.ok&&nl.ok&&pl.ok,"anchor");
   return {-dec(.2)-mv(820)-nh.t[0].d+ph.t[0].g-nl.t[1].d+pl.t[1].g,
           nl.t[0].g-pl.t[0].d+nh.t[1].g-ph.t[1].d};
}
double starts(Core& c,Cell& off,L k){
  B x=sym(up(.00025)); Two z;double m=100;
  for(int i:{0,1}){
    auto a=coverPort(c.phys(i,x),vdd-300,vhigh+100,-30,30);
    for(int j:{-1,0})for(int l:{-1,0}){
       B e=c.at(c.zero[0]+j,c.zero[1]+l).z[i]+sign(i)*(a.qs-off.ref[i].qs);
       z[i]=j==-1&&l==-1?e:hull(z[i],e);
    }
  }
  for(int i=0;i<N;i++)m=min(m,(val(k[i])-faces[i].dot(z)).lo);
  require(m>0,"start"); return m;
}
Port idleBounds(Cell& cell,int side,B x){
    Accum all;
    for(int j=0;j<int(cell.c.xs[side].size());j++){
        B y=cell.c.xs[side][j];
        if(y.hi>=x.lo&&y.lo<=x.hi)all.push(cell.ports[side][j][0]);
    }
    return all.get();
}
void finish(Tables& tab,vector<Data>& receipts,vector<L>& levels,string file){
   ofstream out(file);out<<hexfloat;
   auto put=[&](string key,B x){out<<key<<" "<<x.lo<<" "<<x.hi<<"\n";};
   auto level=[&](string key,L x){out<<key;for(auto i:x)out<<' '<<i;out<<"\n";};
   for(auto u:levels)level("vertex",u);
   L k;k.fill(ceiling(dec(.04)));
   vector<A> group;
   for(auto& t:tab)for(auto& [j,a]:t->idle){
      group.push_back(a);
      for(int i=0;i<N;i++)k[i]=max(k[i],p[i].hi(a.z)+1);
   }
   level("off",k);
   int worst=INT_MAX;
   for(int r=0;r<=22;r++){
     L b=k,top=padded(k,head);
     vector<A> left;
     for(auto& a:group)if(kept(a.z,top))left.push_back(a);
     group.swap(left);
     require(!group.empty(),"return");
     if(r<22){
       for(int i=0;i<N;i++)for(int s=(1<<25);s>1024;s/=2){
           int x=max(0,k[i]-s);
           for(auto& a:group)if(p[i].hi(a.f)+drift+s>=0)x=max(x,p[i].hi(a.z)+1);
           b[i]=min(b[i],x);
       }
       level("off",b);
     }
     Data check;check.lower=b;check.upper=k;
     for(auto& a:group)check.audit(a);
     printf("stage %d active %zu slack %.7g axes %.4g %.4g %.4g %.4g\n",r,group.size(),realq(check.slack),realq(b[0]),realq(b[1]),realq(b[2]),realq(b[3]));
     require(check.checks&&check.slack>0,"off drift");
     worst=min(worst,check.slack);k=b;
   }
   put("return",val(worst));
   vector<Record> ready;
   for(int e=0;e<int(tab.size());e++){
      auto &t=*tab[e];auto &d=receipts[e]; vdd=t.v;vhigh=t.w;
      out<<"slab "<<vdd<<" "<<vhigh<<"\n";
      put("x",d.ext[0]);put("y",d.ext[1]);put("drift",val(d.slack));
      put("start",min(starts(t.c,t.off,d.lower),starts(t.r,t.off,k)));
      put("inverse",min({t.on.storage,t.on.line,t.off.storage,t.off.line}));
      auto u=derivative(t.c,true),b=derivative(t.r,false);
      put("Hprime",u[0]);put("Lprime",u[1]);put("hprime",b[0]);put("lprime",b[1]);
      put("signal",d.signal);put("load",d.load);
      Data rest,rec;
      for(auto& [j,a]:t.idle){
          auto& s=t.r.data[j];rec.include(s);
          if(kept(a.z,padded(k,head))){
             rest.include(s);
             auto &hi=t.off.ports[0][s.index[0]][0],&lo=t.off.ports[1][s.index[1]][0];
             ready.push_back({&s,&hi,&lo,{s.z[0]+hi.qs,s.z[1]+lo.qs},{s.f[0]+hi.is,s.f[1]+lo.is},false});
          }
      }
      for(int i:{0,1}){
          string side=i?"L":"H";
          auto q=d.active[i].get();
          require(q.nearFloor<100,"near");
          put(side+"near",q.nearFloor);put(side+"I",q.id);put(side+"Q",q.res);put(side+"P",d.plat[i].get().res);
          for(int j:{0,1}){
             string key=(j?"rec":"idle")+side;
             B v=j?rec.ext[i]:rest.ext[i];
             auto a=idleBounds(t.off,i,v);
             put(key+"V",v);put(key+"I",a.id);put(key+"dd",a.dd);put(key+"ds",a.ds);
          }
      }
      printf("bound D %.5g %.5g d %.5g %.5g idle low %.5g..%.5g I %.6g\n",u[0].mag(),u[1].mag(),b[0].mag(),b[1].mag(),rest.ext[1].lo,rest.ext[1].hi,idleBounds(t.off,1,rest.ext[1]).id.hi);
   }
   double best=1;int weight=0;
   // Linear compensation at all ready states, no clip or rail-dependent change.
   for(int j=0;j<=100;j++){
       B w=B(j)/10000;
       double m=0;
       for(auto& r:ready){
           m=max({m,r.h->id.hi,((1-w)*r.l->id+w*(r.l->net-r.t->f[1])).hi});
       }
       double score=(B(m)+w*val(drift)).hi;
       if(score<best){best=score;weight=j;}
   }
   require(ready.size()>0&&best<1,"comp");
   put("comp",best);put("weight",weight);
   printf("COMP %.9g weight %d\n",best,weight);
   out.close();require(out.good(),"export");
}
