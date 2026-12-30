#include "levels.hpp"
// Primary invariant at ALL times. From the onset of WL=0 use a second
// contraction chart in parallel, starting from a covered set of records.
map<string,B> result;
void put(string name,B value){require(result.emplace(name,value).second,"duplicate");}
void auditStart(Core& c,Cell& off,Levels& k){
  B x=sym(up(.00025));
  Two z;
  for(int i:{0,1}){
    auto p=coverPort(c.phys(i,x),vdd-300,vhigh+100,-30,30);
    for(int a:{-1,0})for(int b:{-1,0}){
       B m=c.at(c.zero[0]+a,c.zero[1]+b).z[i]+sign(i)*(p.qs-off.ref[i].qs);
       z[i]=a==-1&&b==-1?m:hull(z[i],m);
    }
  }
  for(size_t i=0;i<k.size();i++)initialMargin=min(initialMargin,(B(k[i])-faces[i].dot(z)).lo);
  require(initialMargin>0,"start");
}
// Isolate the launch DC box. Use the full rail interval and cancel V-V
// symbolically before adding fixed independent offsets.
void dc(){
    Law c(vdd,30);c.V=rail();
    double margin=1;
    for(int i:{0,1})for(int dir:{-1,1}){
        B x=dir*dec(.00025);
        Row a=c.row(i,x,sym(up(.00025)),Row{},.005);
        require(a.ok,"dc");
        Accum p;
        for(int j=-30;j<30;j+=5)p.push(accessBox({rail(),span(j,j+5),c.phys(i,x)}));
        margin=min(margin,(-dir*(a.f-sign(i)*p.get().is)).lo);
    }
    require(margin>0,"DC sign");
    put("dc",margin);
}
void exportLine(Atlas& on,Levels& k,Atlas& off,Levels& ready,Two rest,Two recover){
    Accum active[2],plateau[2];
    double j=100,load=0;
    for(auto r:on.kept(k)){
       active[0].push(*r->h);active[1].push(*r->l);
       if(r->plateau){
          plateau[0].push(*r->h);plateau[1].push(*r->l);
          j=min(j,((r->l->id+(r->l->net-r->t->f[1]))/2).lo);
       }
       load=max(load,((r->l->id+(r->l->net-r->t->f[1]))/2-mv(160)*r->f[0]).hi);
    }
    require(j<100,"no plateau credit");
    put("signal",j);put("load",load);

    for(int i:{0,1}){
       string s=i?"L":"H";
       auto q=active[i].get();
       require(q.nearFloor<100,"near domain");put(s+"near",q.nearFloor);put(s+"I",q.id);put(s+"Q",q.res);put(s+"P",plateau[i].get().res);
       put(s+"PI",plateau[i].get().id);
       put(s+"Z",B(-k[i+2],k[i])+sym(budget.hi));
       for(int a:{0,1}){
           string pre=(a?"rec":"idle")+s;
           B v=a?recover[i]:rest[i];
           auto p=off.idleBounds(i,v);
           put(pre+"I",p.id);put(pre+"dd",p.dd);put(pre+"ds",p.ds);put(pre+"V",v);
       }
    }
    // Ready compensation in a clipped half-space. No drain restriction.
    auto rows=off.kept(ready);
    double best=1,weight=0,clip=0,burst=0;
    for(int n=0;n<=80;n++)for(int m=-150;m<=180;m+=10){
        B w=B(n)/10000,u=mv(m);double mx=0;
        if(u.lo< -ready[3])continue;
        for(auto r:rows){
            mx=max(mx,r->h->id.hi);
            if(r->z[1].hi>=u.lo)mx=max(mx,r->l->id.hi);
            if(r->z[1].lo<=u.hi)
                mx=max(mx,((1-w)*r->l->id+w*(r->l->net-r->t->f[1]+rate)).hi);
        }
        if(mx<best){
            best=mx;weight=n;clip=m;burst=(w*(u+budget+ready[3])).hi;
        }
    }
    put("comp",best);put("weight",weight);put("clip",clip);put("burst",burst);
    printf("comp %.8g w %.0f clip %.0f charge %.7g signal %.6g load %.6g\n",best,weight,clip,burst,j,load);
}
void run(string path){
  minDrift=100;initialMargin=100;result.clear();
  printf("box %d..%d %.1f..%.1f\n",vdd,vhigh,Tcell.lo,Tcell.hi);
  Core c(5,true),r(5,false);
  Cell idle(r,false),active(c,true),shadow(c,false);
  put("inverse",min({active.line,active.storage,idle.line,idle.storage}));
  Levels outer(32,3.);outer[0]=outer[1]=2.5;outer[2]=outer[3]=.85;
  Atlas on(active,outer),off(idle),fixed(shadow);
  auto a=propose(on,outer);
  for(int i=0;i<32;i++)require(a[i]>=0&&a[i]<=outer[i],"outer");
  auto selected=on.audit(a,a,"selected");
  auto rec=fixed.audit(a,a,"WL-zero");
  put("x",selected[0]);put("y",selected[1]);
  for(auto u:{selected,rec})for(auto x:u)within(x,-.340001,.340001,"storage bound");
  vector<Levels> layers(17,Levels(32,.04));auto& b=layers.front();
  vector<Record> subset;
  for(auto t:fixed.kept(a)){
      auto& row=off.tiles.at(t-fixed.tiles.data());
      require(row.t->index[0]==t->t->index[0]&&row.t->index[1]==t->t->index[1],"tile");
      subset.push_back(row);
      for(int j=0;j<32;j++)b[j]=max(b[j],up(faces[j].dot(row.z).hi));
  }
  off.tiles.swap(subset);
  for(int i=0;i<16;i++){
     layers[i+1]=off.focus(layers[i]);
     off.audit(layers[i],layers[i+1],"return "+to_string(i));
  }
  auto& k=layers.back();
  for(auto& layer:layers)for(double x:layer)require(x>=0,"negative");
  auto rest=off.audit(k,k,"ready");
  auditStart(c,shadow,a);auditStart(r,idle,k);
  put("start",initialMargin);put("drift",minDrift);
  dc();exportLine(on,a,off,k,rest,rec);
  string stem=path+"/"+to_string(int(Tcell.lo))+"_"+to_string(int(Tcell.hi))+"_"+to_string(vdd)+"_"+to_string(vhigh);
  ofstream out(stem+".txt");
  out<<hexfloat;
  for(auto [key,x]:result)out<<key<<' '<<x.lo<<' '<<x.hi<<'\n';
  layers.insert(layers.begin(),a);
  for(auto& u:layers){out<<"levels";for(auto v:u)out<<' '<<v;out<<'\n';}
  out.close();require(out.good(),"export");
  printf("PASS %s\n",stem.c_str());
}
int main(int argc,char** argv)try{
  setvbuf(stdout,nullptr,_IOLBF,0);
  require(argc==2 && Tcell.lo>=0 && Tcell.hi<=85 && Tcell.hi-Tcell.lo==5,"domain");
  faces={{1,0},{0,1},{-1,0},{0,-1}};
  for(int j=1;j<8;j++)for(int a:{1,-1})for(int b:{1,-1})
    faces.push_back({a*j/8.,b*(8-j)/8.});
  for(vhigh=1050;vhigh>950;vhigh-=10){
      vdd=vhigh-10;
      run(argv[1]);
  }
}catch(exception& e){printf("REFUSED %s\n",e.what());return 1;}
