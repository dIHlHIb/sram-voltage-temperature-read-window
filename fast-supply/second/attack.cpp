// Usage: attack CARD known | attack CARD search SEED RANDOM CLIMB OUT | attack CARD full SEED COUNT OUT
#include "sram.hpp"
#include <cstring>
using Rng=std::mt19937_64;
using Genes=vector<double>;
constexpr int NG=400;
struct Take{const Genes&g;int i=0;double operator()(){return g.at(i++);} int pick(int n){return min(n-1,int((*this)()*n));} double sgn(){return (*this)()<.5?-1:1;}};
struct Made{Trace s;double limit;string option;};
static const double Vlo=.95,Vhi=1.05;
void train(Current&c,double from,double to,double q,double width){ for(double t=to;t-width>=from;t-=10)c.p.push_back({t-width,t,q}); }
Made make(const Genes&gene,bool full){
  Take u{gene}; Made o; Trace&s=o.s; const double temps[]={85,85,85,0,0,27,60}; s.T=temps[u.pick(7)];
  int lc=u.pick(4); s.E0=lc&1?110:90; s.E1=lc&2?110:90; if(u()<.15){s.E0=90+20*u();s.E1=90+20*u();}else{u();u();}
  int opt=u.pick(5); // 0..2 plain, 3 boost, 4 slow finish
  int nr=2+(u()<.15);
  // groups
  vector<int> copies; if(full)copies.assign(64,1); else {int a=1+u.pick(4),b=1+u.pick(4),c=1+u.pick(8); int rest=64-a-b-c; int e=1+int(u()*(rest-2)); copies={a,b,c,e,rest-e};}
  int bitmode=u.pick(4); double offmode=u();
  Rng local(uint64_t(u()*1e15));auto rnd=[&]{return std::uniform_real_distribution<>()(local);};
  for(size_t j=0;j<copies.size();j++){ Group g; g.copies=copies[j]; double b=full?rnd():u();
    if(bitmode==0)g.bit=1; else if(bitmode==1)g.bit=j<2; else if(bitmode==2)g.bit=(full?j<8:j<2)?1:b<.3; else g.bit=b<.5;
    for(double&x:g.off){double z=full?rnd():u();x=offmode<.7?(z<.5?-.03:.03):offmode<.85?.06*z-.03:(z<.2?0:z<.6?-.03:.03);} s.g.push_back(g); }
  // clock
  double t=0; for(int r=0;r<nr;r++){ Read q; q.start=t; double extra=u(); q.D=t+150+(extra<.4?0:extra<.8?25*(extra-.4)/.4:200*(extra-.8)); double f=u(); q.off=q.D+(f<.6?4:.05+3.95*f); double p=u(); q.next=q.off+50+(p<.7?0:60*(p-.7)); if(q.next>q.off+50){} t=q.next;
    if(opt==3){q.boost=170;q.boostFrom=10;} s.r.push_back(q); }
  // supply: targets with a chosen end time, tracked at limited slew, then two Lipschitz envelopes for the evaluation swing
  vector<double> band; double where=u(); for(int r=0;r<nr;r++){double z=u();band.push_back(where<.35?Vhi-.0255:where<.5?Vlo:where<.75?(z<.5?Vlo:Vhi-.0255):Vlo+z*(.1-.0255));}
  struct Edge{double t,y;}; vector<Edge> ed; double y0=band[0]+.0255*(u()<.5?0:1);
  auto off=[&]{double a=u(),b=u();return a<.45?0.:a<.75?(b-.5)*6:(b-.5)*40;};
  for(int r=0;r<nr;r++){ auto&q=s.r[r]; auto lvl=[&]{double z=u();return band[r]+.0255*(z<.4?0:z>.6?1:(z-.4)*5);};
    double a=q.start+off(); ed.push_back({a,lvl()}); double m=q.start+20+u()*100; ed.push_back({m,lvl()});
    ed.push_back({q.start+150+off(),lvl()}); double e3=off(); ed.push_back({q.D+e3,lvl()});
    double z=u(),w=u(); ed.push_back({q.off+w*30,z<.4?Vlo:z<.8?Vhi:Vlo+.1*u.g[u.i]});u();
    double c=off(),n=u(); double nb=r+1<nr?band[r+1]:Vlo+u.g[u.i]*(.1-.0255); u(); ed.push_back({q.next+c,nb+.0255*(n<.4?0:n>.6?1:(n-.4)*5)}); }
  std::sort(ed.begin(),ed.end(),[](Edge a,Edge b){return a.t<b.t;});
  double end=s.r.back().next, dt=.25; vector<double> grid; for(double x=0;x<end;x+=dt)grid.push_back(x); for(auto&q:s.r)for(double x:{q.start,q.start+150,q.D,q.off,q.next,q.next-12})grid.push_back(x);
  std::sort(grid.begin(),grid.end()); vector<double> g2; for(double x:grid)if(g2.empty()||x-g2.back()>1e-6)g2.push_back(x);
  double V=y0; vector<double> y; double slewgene=u(),rate0=slewgene<.8?.002:.0005+.0015*slewgene;
  double S=.0019999999;
  for(size_t i=0;i<g2.size();i++){ double x=g2[i],h=i?x-g2[i-1]:0,target=y0,prev=y0; for(auto&e:ed){ if(x>=e.t-std::abs(e.y-prev)/rate0)target=e.y; prev=e.y; }
    double rate=rate0; if(opt==4)for(auto&q:s.r)if(x>q.next-12+1e-7&&x<=q.next+1e-7)rate=.00049999;
    V+=min(rate*h,max(-rate*h,target-V)); double U=Vhi,L=Vlo; for(int r=0;r<nr;r++){auto&q=s.r[r];double ds=x<q.start?q.start-x:x>q.D?x-q.D:0;U=min(U,band[r]+.0255+S*ds);L=max(L,band[r]-S*ds);} y.push_back(min(U,max(L,V))); V=y.back(); }
  for(size_t i=0;i<g2.size();i++){ size_t n=s.V.t.size(); if(n>=2&&i+1<g2.size()+1){double sl=(s.V.y[n-1]-s.V.y[n-2])/(s.V.t[n-1]-s.V.t[n-2]);double s2=(y[i]-s.V.y[n-1])/(g2[i]-s.V.t[n-1]);if(std::abs(sl-s2)<1e-13){s.V.t[n-1]=g2[i];s.V.y[n-1]=y[i];continue;}} s.V.t.push_back(g2[i]);s.V.y.push_back(y[i]); }
  // word lines
  int m=s.g.size(); for(int r=0;r<nr;r++){auto&q=s.r[r]; q.sel.assign(m,0); q.dip.assign(m,Wave{{0},{0}}); q.ramp.assign(m,Wave{{0,10},{0,1}});
    if(full){int k=1+u.pick(8);for(int z=0;z<k;z++)q.sel[local()%64]=1;}
    else{int c=u.pick(5);int mask[]={1,3,4,2,1};if(r==0&&bitmode<3&&c==2)c=1;for(int j=0;j<3;j++)q.sel[j]=mask[c]>>j&1;}
    for(int j=0;j<m;j++)if(q.sel[j]){double a=full?rnd():u(),b=full?rnd():u(),c=full?rnd():u();
      double d1=a<.5?0:a<.8?.02:.02*b,d2=b<.6?.02:b<.8?0:.02*c; double at=c<.5?q.start+150:q.D; q.dip[j]=Wave{{at-.001,at},{d1,d2}};
      double tr=c<.4?10:.5+9.5*c; if(tr<9.99){double mid=tr*.5,h=b<.5?.5:b;q.ramp[j]=Wave{{0,mid,tr,10},{0,h,1,1}};}
    }}
  // disturbances
  double shape=u(); double sgn[2][2]; for(auto&a:sgn)for(double&x:a)x=u.sgn(); bool flip=u()<.3; double wid=shape<.5?.001:.05; double obsAt=u();
  for(int l=0;l<2;l++){Current&c=l?s.l1:s.l0; if(shape>.9){c.dc=.0099999*sgn[l][0];continue;}
    double from=0; for(int r=0;r<nr;r++){auto&q=s.r[r];double to=obsAt<.5?q.start+150:q.D; train(c,from+(from>0?10-wid:0),to,.0999999*sgn[l][0],wid);
      double e=q.next; double back=to+10-wid; train(c,back,e,.0999999*sgn[l][1]*(flip&&r%2?-1:1),wid); from=e;} }
  for(auto&g:s.g)for(int l=0;l<2;l++){Current&c=l?g.nb:g.na;double a=full?rnd():u(),b=full?rnd():u();double sg=a<.5?-1:1; if(b<.7)c.dc=.0049999*sg;else train(c,0,s.r[0].D,.0499999*sg,.05);}
  s.e0=.00025; s.d0={.007*sgn[0][0],.007*sgn[1][0]};
  // which release clause holds for every release of this trace
  o.limit=7;o.option="60"; if(opt==3){o.limit=3;o.option="170";}
  if(opt==4){bool ok=true;for(auto&q:s.r)for(size_t i=1;i<s.V.t.size();i++){double a=max(s.V.t[i-1],q.next-12),b=min(s.V.t[i],q.next);if(b-a>1e-9&&std::abs((s.V.y[i]-s.V.y[i-1])/(s.V.t[i]-s.V.t[i-1]))>.0005)ok=false;} if(ok){o.limit=3;o.option="slow";}}
  return o; }
struct Item{Genes g;Score r;double limit;};
double fitness(const Item&a,int goal){ // larger is worse for the claim
  if(goal==0)return a.r.high*1000/30; if(goal==1)return a.r.low<.9?70/(a.r.low*1000):0; if(goal==2)return a.limit==7?a.r.restart*1000/7:0; if(goal==3)return a.limit==3?a.r.restart*1000/3:0; return a.r.store/.35; }
int main(int c,char**v)try{
  if(c<3)return 2; Card card(v[1]); string mode=v[2]; setvbuf(stdout,nullptr,_IOLBF,0);
  if(mode=="known"){
    // counterexamples of PROOF.md: 85 C, 110 fF, one row at 5 mA, all highs on line 0
    auto base=[&](double D){Trace s; s.E0=s.E1=110; Group a,b; a.copies=1;b.copies=63; s.g={a,b}; Read q; q.start=0;q.D=D;q.off=D+4;q.next=D+54;q.sel={1,0};q.dip.assign(2,Wave{{0},{.02}});q.ramp.assign(2,Wave{{0,10},{0,1}}); s.r={q}; return s;};
    struct F{double G,a,t,lim;}; for(F f:{F{60,1,7.3,3},F{60,2,1.7,3},F{60,2.56,9.9,7},F{170,2.66,9.5,3},F{60,2.47,10,7}})for(double h:{.1,.025}){ Trace s=base(150); s.V=Wave{{0,204-f.t,204},{1.05,1.05,1.05-.001*f.a*f.t}}; if(f.G>60){s.r[0].boost=f.G;s.r[0].boostFrom=10;}
      s.l0.p={{204-1e-5,204,.1}}; string why=illegal(s,false); auto r=Column(card,s).run(h); printf("fall %.2f mV in %.2f ps, G %g, step %g: release error %.5f mV (interface %g) %s; high %.3f low %.3f %s\n",f.a*f.t,f.t,f.G,h,r.restart*1000,f.lim,r.restart*1000>f.lim?"VIOLATED":"kept",r.high*1000,r.low*1000,why.c_str()); }
    for(double D:{150.,3016.9}){ Trace s=base(D); s.g[0].off[4]=-.03; s.V=Wave{{0,D-16.9,D},{1.0162,1.0162,1.05}}; s.l0.p={{0,D,-.01*D}}; auto r=Column(card,s).run(.1); printf("rise 33.8 mV in 16.9 ps ending at D=%g: high drop %.4f mV (limit 30) %s %s\n",D,r.high*1000,r.high>.03?"VIOLATED":"kept",illegal(s,false).c_str()); }
    return 0; }
  uint64_t seed=atoll(v[3]); Rng rng(seed); std::uniform_real_distribution<> U; FILE*out=fopen(v[c-1],"w"); fprintf(out,"n,kind,option,limit_mV,T,reads,high_mV,low_mV,release_mV,storage_mV,guard_mV,releases\n");
  int n=0,bad=0,skipped=0,broken=0; double hist[5]={0,0,0,0,0}; bool full=mode=="full";
  auto eval=[&](Item&x,const char*kind,double h)->bool{ Made m=make(x.g,full); string why=illegal(m.s); if(why!=""){skipped++; if(skipped<6)printf("skip %s\n",why.c_str());return false;} x.limit=m.limit; x.r=Column(card,m.s).run(h); n++;
    fprintf(out,"%d,%s,%s,%g,%g,%zu,%.5f,%.5f,%.5f,%.4f,%.4f,",n,kind,m.option.c_str(),m.limit,m.s.T,m.s.r.size(),x.r.high*1000,x.r.low*1000,x.r.restart*1000,x.r.store*1000,x.r.guard*1000);
    for(double r:x.r.releases)fprintf(out,"%.4f ",r*1000); fprintf(out,"\n"); fflush(out);
    bool f=x.r.high>=.03||x.r.low<=.07||x.r.restart*1000>=m.limit||x.r.store>=.35||x.r.guard>0; if(f){broken++;printf("BROKEN at trace %d high %.4f low %.4f release %.4f (limit %g) storage %.3f guard %.3f\n",n,x.r.high*1000,x.r.low*1000,x.r.restart*1000,m.limit,x.r.store*1000,x.r.guard*1000);}
    for(int i=0;i<5;i++)hist[i]=max(hist[i],fitness(x,i)); return true; };
  if(mode=="count"){ // how many of the first N random traces have the supply moving at >=1.9 mV/ps on both sides of an event
    int want=atoi(v[4]); int rel=0,obs=0,D=0,re2=0,big=0; auto slope=[&](const Wave&w,double t){return (w.at(t+.1)-w.at(t))/.1;}; for(int i=0;i<want;i++){Genes g(NG);for(double&z:g)z=U(rng);Made m=make(g,false);bool a=false,b=false,d=false,f=false;for(size_t k=0;k<m.s.r.size();k++){auto&q=m.s.r[k];auto both=[&](double t){return std::abs(slope(m.s.V,t-.2))>=.0019&&std::abs(slope(m.s.V,t+.1))>=.0019;};if(k&&both(q.start)){a=true;}b|=both(q.start+150);d|=both(q.D);f|=std::abs(slope(m.s.V,q.next-.2))>=.0019;double lo=2,hi=0;for(double t=q.start;t<=q.D;t+=.5){lo=min(lo,m.s.V.at(t));hi=max(hi,m.s.V.at(t));}big+=hi-lo>.0254;}rel+=a;obs+=b;D+=d;re2+=f;}
    printf("of %d traces: edge running across a release %d, across 150 ps %d, across the last observation %d, running into a release %d; reads with the full 25.5 mV swing %d\n",want,rel,obs,D,re2,big);
  } else if(mode=="climb"){ // climb CARD-level: SEED GOAL COUNT CSV CLIMBSEED OUT. Rebuilds the worst recorded random traces from their seed, then mutates them.
    int goal=atoi(v[4]),count=atoi(v[5]); std::ifstream in(v[6]); string l; getline(in,l); vector<std::pair<double,int>> rank; while(getline(in,l)){ vector<string> f; size_t a=0; while(true){size_t b=l.find(',',a); f.push_back(l.substr(a,b-a)); if(b==string::npos)break; a=b+1;} if(f.size()<12)continue; Item q; q.limit=stod(f[3]); q.r.high=stod(f[6])/1000; q.r.low=stod(f[7])/1000; q.r.restart=stod(f[8])/1000; q.r.store=stod(f[9])/1000; rank.push_back({fitness(q,goal),stoi(f[0])}); }
    int last=rank.size(); std::sort(rank.rbegin(),rank.rend()); std::map<int,double> want; for(int i=0;i<8;i++)want[rank[i].second]=rank[i].first; vector<Item> best; for(int i=1;i<=last;i++){Item x;x.g.resize(NG);for(double&z:x.g)z=U(rng); if(want.count(i)){if(!eval(x,"start",.5))throw std::runtime_error("start"); if(std::abs(fitness(x,goal)-want[i])>1e-4)throw std::runtime_error("trace not reproduced"); best.push_back(x);}}
    rng.seed(atoll(v[7])); auto cmp=[&](const Item&a,const Item&b){return fitness(a,goal)<fitness(b,goal);};
    for(int i=0;i<count;i++){ Item x=*std::max_element(best.begin(),best.end(),cmp); if(U(rng)<.4)x=best[rng()%best.size()]; double rate=U(rng)<.5?.01:.04; for(double&z:x.g)if(U(rng)<rate)z=U(rng)<.5?U(rng):min(.999999,max(0.,z+.1*(U(rng)-.5)));
      try{if(!eval(x,"climb",.5))continue;}catch(std::exception&e){bad++;continue;} auto w=std::min_element(best.begin(),best.end(),cmp); if(fitness(x,goal)>fitness(*w,goal))*w=x; }
    auto b=*std::max_element(best.begin(),best.end(),cmp); Made m=make(b.g,false); for(double h:{.25,.0625}){auto r=Column(card,m.s).run(h);printf("goal %d option %s T %g step %g: high %.5f low %.5f release %.5f storage %.3f\n",goal,m.option.c_str(),m.s.T,h,r.high*1000,r.low*1000,r.restart*1000,r.store*1000);}
  } else if(full){int want=atoi(v[4]); while(n<want){Item x;x.g.resize(NG);for(double&z:x.g)z=U(rng);try{eval(x,"full",.5);}catch(std::exception&e){bad++;printf("numerical %s\n",e.what());}} }
  else{ int want=atoi(v[4]),climb=atoi(v[5]); vector<Item> pool; while(n<want){Item x;x.g.resize(NG);for(double&z:x.g)z=U(rng);try{if(eval(x,"random",.5))pool.push_back(x);}catch(std::exception&e){bad++;printf("numerical %s\n",e.what());}}
    printf("random %d skipped %d numerical %d worst ratios high %.4f low %.4f release7 %.4f release3 %.4f storage %.4f\n",n,skipped,bad,hist[0],hist[1],hist[2],hist[3],hist[4]);
    for(int goal=0;goal<5;goal++){ std::sort(pool.begin(),pool.end(),[&](const Item&a,const Item&b){return fitness(a,goal)>fitness(b,goal);}); vector<Item> best(pool.begin(),pool.begin()+min<size_t>(6,pool.size()));
      for(int i=0;i<climb;i++){ Item x=best[rng()%best.size()]; double rate=U(rng)<.5?.02:.08; for(double&z:x.g)if(U(rng)<rate)z=U(rng)<.5?U(rng):min(.999999,max(0.,z+.1*(U(rng)-.5)));
        try{if(!eval(x,"climb",.5))continue;}catch(std::exception&e){bad++;continue;} auto w=std::min_element(best.begin(),best.end(),[&](const Item&a,const Item&b){return fitness(a,goal)<fitness(b,goal);}); if(fitness(x,goal)>fitness(*w,goal))*w=x; }
      auto b=*std::max_element(best.begin(),best.end(),[&](const Item&a,const Item&b){return fitness(a,goal)<fitness(b,goal);}); Made m=make(b.g,false); for(double h:{.25,.0625}){auto r=Column(card,m.s).run(h);printf("goal %d option %s T %g step %g: high %.5f low %.5f release %.5f storage %.3f\n",goal,m.option.c_str(),m.s.T,h,r.high*1000,r.low*1000,r.restart*1000,r.store*1000);}
    } }
  printf("legal traces %d skipped %d numerical failures %d broken %d worst ratios high %.4f low %.4f release7 %.4f release3 %.4f storage %.4f\n",n,skipped,bad,broken,hist[0],hist[1],hist[2],hist[3],hist[4]); fclose(out); return broken>0;
}catch(std::exception&e){printf("error %s\n",e.what());return 1;}
