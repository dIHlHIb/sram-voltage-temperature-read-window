// Moving-rail storage and line port checker. See PROOF.md for definitions.
// Compiles against the original read-only device and arithmetic headers.
#include "column.hpp"
#include <memory>
#include <numeric>
#include <climits>
using namespace std;
using I=int32_t;
constexpr int N=32,U=1<<23; // scalar inputs rounded out to 2^-23, levels to 2^-26
using L=array<int,N>;
struct BoxI{int l,h;};
BoxI fix(B x){
    require(x.mag()<15,"coordinate");
    return {int(floor(x.lo*U)),int(ceil(x.hi*U))};
}
struct Rect{BoxI x,y;};
struct A{Rect z,f;};
struct Normal{
    int a,b;
    int hi(Rect r) const{return a*(a>=0?r.x.h:r.x.l)+b*(b>=0?r.y.h:r.y.l);}
    int lo(Rect r) const{return a*(a>=0?r.x.l:r.x.h)+b*(b>=0?r.y.l:r.y.h);}
} p[N];
int ceiling(B x){require(x.mag()<10,"face");return int(ceil(x.hi*(8*U)));}
double realq(int n){return double(n)/(8*U);}
int head,drift,limit;
L padded(L a,int b){for(auto& i:a)i+=b;return a;}
L combine(L a,L b,bool big){for(int i=0;i<N;++i)a[i]=big?max(a[i],b[i]):min(a[i],b[i]);return a;}
bool kept(Rect r,const L& top){
    for(int i=0;i<N;i++)if(p[i].lo(r)>top[i])return false;
    return true;
}
struct Data{
    L lower{},upper{};
    Two ext{};
    double signal=100,load=0;
    Accum active[2],plat[2];
    long long checks=0;
    int slack=INT_MAX;
    void include(State& t){
        require(!t.edge,"edge");
        for(int i:{0,1})ext[i]=hull(ext[i],t.v[i]);
    }
    void audit(A a,int extra=0){
        for(int i=0;i<N;i++)if(p[i].hi(a.z)>=lower[i]){
            auto s=-(p[i].hi(a.f)+drift+upper[i]-lower[i]-extra);
            ++checks;slack=min(slack,s);
        }
    }
};
struct Leaf{A a; int idx;};
struct Table{
    int v,w;
    Core c,r;
    Cell on,off;
    vector<Leaf> prim;
    vector<pair<int,A>> idle;
    L outer{};
    Table(int l,int h):v(l),w(h),c(5,true),r(5,false),on(c,true),off(r,false){
       require(on.ref[0].qs.lo==off.ref[0].qs.lo && on.ref[0].qs.hi==off.ref[0].qs.hi,"reference");
    }
    A rec(State& t,const Port& h,const Port& l){
        // Round sums just once. The high and low use separate gate slots.
        return {{fix(t.z[0]+h.qs),fix(t.z[1]+l.qs)},{fix(t.f[0]+h.is),fix(t.f[1]+l.is)}};
    }
    void prepare(){
       // A prefilter, verified against actual levels after the fixed point.
       outer.fill(ceiling(dec(2.6)));
       outer[0]=ceiling(dec(1.75));outer[1]=ceiling(dec(1.65));
       outer[2]=ceiling(dec(.55));outer[3]=ceiling(dec(.68));
       auto top=padded(outer,head);
       auto &g=on.gates;
       require(g.size()<64,"key");
       prim.reserve(2100000);
       for(int n=0;n<int(c.data.size());n++){
          auto &t=c.data[n];
          auto &u=on.ports[0][t.index[0]],&b=on.ports[1][t.index[1]];
          BoxI x[64],y[64],f[64],a[64];
          for(int j=0;j<int(g.size());j++){
             x[j]=fix(t.z[0]+u[j].qs); y[j]=fix(t.z[1]+b[j].qs);
             f[j]=fix(t.f[0]+u[j].is); a[j]=fix(t.f[1]+b[j].is);
          }
          for(int j=0;j<int(g.size());j++){
             if(x[j].l*8>top[0]||-x[j].h*8>top[2])continue;
             for(int k=0;k<int(g.size());k++){
                 if(g[j].first>g[k].second+60||g[k].first>g[j].second+60)continue;
                 if(y[k].l*8>top[1]||-y[k].h*8>top[3])continue;
                 prim.push_back({{{x[j],y[k]},{f[j],a[k]}},(n*64+j)*64+k});
             }
          }
       }
    }
    L force(L top,L need){
        top=padded(top,head);
        for(auto &e:prim){
            auto &a=e.a;
            if(!kept(a.z,top))continue;
            for(int i=0;i<N;i++)if(p[i].hi(a.f)>=-drift)need[i]=max(need[i],p[i].hi(a.z)+1);
        }
        return need;
    }
    Data audit(L l,L h){
        Data d;d.lower=combine(l,h,false);d.upper=combine(l,h,true);
        auto top=padded(d.upper,head);
        double speed=0;
        for(int i=0;i<N;i++){
            require(d.upper[i]<=outer[i],"prefilter");
            speed=max(speed,(B(realq(d.upper[i]-d.lower[i]))/mv(w-v)).hi);
        }
        for(auto &e:prim){
            auto &a=e.a;
            if(!kept(a.z,top))continue;
            auto& t=c.data[e.idx/4096];
            int j=(e.idx/64)%64,k=e.idx%64;
            auto& u=on.ports[0][t.index[0]][j];auto& b=on.ports[1][t.index[1]][k];
            d.include(t);
            for(int i=0;i<N;i++)if(p[i].hi(a.z)>=d.lower[i]){
                d.slack=min(d.slack,-(p[i].hi(a.f)+drift));d.checks++;
            }
            bool plateau=j>=on.cut&&k>=on.cut;
            d.active[0].push(u);d.active[1].push(b);
            B joint=(b.id+(b.net-t.f[1]))/2;
            d.load=max(d.load,(joint-mv(160)*(t.f[0]+u.is)).hi);
            if(plateau){
                d.plat[0].push(u);d.plat[1].push(b);
                d.signal=min(d.signal,joint.lo);
            }
            if(!j&&!k){
                auto& s=r.data[e.idx/4096];
                require(s.index[0]==t.index[0]&&s.index[1]==t.index[1],"off tile");
                idle.emplace_back(e.idx/4096,rec(s,off.ports[0][s.index[0]][0],off.ports[1][s.index[1]][0]));
            }
        }
        printf("AUDIT %d cells %zu slack %.9f speed %.5f x %.6g %.6g y %.6g %.6g sig %.6f load %.6f\n",v,prim.size(),realq(d.slack),speed,d.ext[0].lo,d.ext[0].hi,d.ext[1].lo,d.ext[1].hi,d.signal,d.load);
        require(d.slack>0&&d.checks>0,"drift");
        vector<Leaf>().swap(prim);
        return d;
    }
};
#include "finish.hpp"
int main(int argc,char** argv)try{
 setvbuf(stdout,nullptr,_IOLBF,0);
 require(argc==6,"usage");
 int step=stoi(argv[1]);
 head=ceiling(B(stoi(argv[2]))/1000000);drift=ceiling(B(stoi(argv[3]))/1000000);
 limit=ceiling(mv(step)*stoi(argv[4]));
 faces={{1,0},{0,1},{-1,0},{0,-1}};
 for(int i=1;i<=7;i++)for(int a:{1,-1})for(int b:{1,-1})faces.push_back({a*i/8.,b*(8-i)/8.});
 for(int i=0;i<N;i++)p[i]={int(faces[i].x*8),int(faces[i].y*8)};
 int n=100/step;
 vector<unique_ptr<Table>> tab;
 vector<L> levels(n+1);
 for(auto& l:levels)l.fill(ceiling(dec(.04)));
 require((step==5||step==10)&&head>0&&head<10000000&&drift>0&&drift<1000000&&Tcell.lo>=0&&Tcell.hi<=85&&Tcell.hi-Tcell.lo==5,"setup");
 for(int j=0;j<n;j++){
    vdd=950+j*step;vhigh=vdd+step;
    tab.emplace_back(make_unique<Table>(vdd,vhigh));auto& t=*tab.back();t.prepare();
    auto cur=levels[j+1];
    while(true){auto a=t.force(cur,cur);if(a==cur)break;cur=a;}
    levels[j]=combine(levels[j],cur,true);levels[j+1]=cur;
    printf("LOCAL %d %.5f %.5f %.5f %.5f\n",vdd,realq(cur[0]),realq(cur[1]),realq(cur[2]),realq(cur[3]));
 }
 for(int it=0;;it++){
    bool changed=false;
    for(int z=0;z<n;z++){
        int j=it%2?z:n-1-z;
        auto& a=levels[j];auto& b=levels[j+1];
        auto u=combine(a,b,true);
        auto m=tab[j]->force(u,combine(a,b,false));
        for(int i=0;i<N;i++){
           int bound=max(m[i],u[i]-limit);
           if(min(a[i],b[i])<bound)changed=true;
           a[i]=max(a[i],bound);b[i]=max(b[i],bound);
           if(i==0&&getenv("SMOOTH")){
               int next=a[i]-ceiling(mv(12));
               if(b[i]<next){b[i]=next;changed=true;}
           }
        }
    }
    printf("pass %d\n",it);
    if(!changed)break;
    require(it<100,"closure");
 }
 vector<Data> receipts;
 for(int j=0;j<n;j++)receipts.push_back(tab[j]->audit(levels[j],levels[j+1]));
 finish(tab,receipts,levels,argv[5]);

}catch(exception& e){printf("ERROR %s\n",e.what());return 1;}
