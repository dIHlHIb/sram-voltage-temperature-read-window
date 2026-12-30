// MIT dependencies in the read repository. All physical nodes in absolute V.
#include "column.hpp"
#include <ctime>
#include <climits>
using I=long long;
struct Bound {
    int a,b;
    Bound operator+(Bound z)const{return {a+z.a,b+z.b};}
};
Bound out(B x){
    x=x*1000000;
    require(x.mag()<50000000,"size");
    return {int(floor(x.lo)),int(ceil(x.hi))};
}
struct Node {Bound q,f;};
struct Rect{int h,l;Node x,y;};
constexpr int step=5, lo=-300,hi=1370,M=(hi-lo)/step;

struct Atom{B q,f;};
Atom combine(Atom x,Atom y){return {hull(x.q,y.q),hull(x.f,y.f)};}
struct Base { Atom d,g; };
struct Grid {

    Entry invs[2][400][400];
    bool known[2][400][400]{};
    map<array<int,5>,Port> acc;
    Entry inv(int k,int d,int g){
        int i=100+d/step,j=100+g/step;
        require(d%step==0&&g%step==0&&0<=i&&i<400&&0<=j&&j<400,"key");
        if(!known[k][i][j]){
            Entry t{};bool first=true;
            auto collect=[&](const Four& f,Box b,Point o){
                for(int n:{0,1}){
                   auto q=f.q[n]-J(n?mv(1400):mv(-350))*J(b[1],o[1],{0,1,0,0})-J(n?mv(-350):mv(900))*J(b[0],o[0],{1,0,0,0});
                   Term u{full(q,b,o),current(f,n,full(f.core,b,o)),{},{}};
                   if(first)t.t[n]=u;else t.t[n].include(u);
                }
                first=false;
            };
            pieces(k,{extend(span(d,d+step)),extend(span(g,g+step)),0},collect);
            require(!first,"cover");
            require(t.ok,"inverter");
            invs[k][i][j]=t;
            known[k][i][j]=true;
        }
        return invs[k][i][j];
    }
    // Constant translations of each terminal by its own fixed effective offset.
    // The same translation is used on every write phase, even after relabelling.
    Base inverter(int x,int y){
        Base a{};
        for(int k:{0,1}){
            int s=k?-1:1;
            int d=k?vdd-x-step:x,g=k?vdd-y-step:y;
            int e=k?step+vhigh-vdd:step;
            Base r{};bool first=true;
            for(int i=d;i<d+e;i+=step)for(int j=g-30;j<g+e+30;j+=step){
                auto t=inv(k,i,j);
                auto val=[&](int n)->Atom{return {t.t[n].q,t.t[n].f};};
                auto b=val(0),c=val(1);
                if(first)r={b,c};else r={combine(r.d,b),combine(r.g,c)};
                first=false;
            }
            auto adjust=[&](Atom z,int n)->Atom{
                return {s*(z.q+(n?mv(1400):mv(-350))*span(g,g+step)+(n?mv(-350):mv(900))*span(d,d+step)),-s*z.f};
            };
            r={adjust(r.d,0),adjust(r.g,1)};
            a={{a.d.q+r.d.q,a.d.f+r.d.f},{a.g.q+r.g.q,a.g.f+r.g.f}};
        }
        return a;
    }
    Port port(int x,int a,int b,int u,int w,int dg,int dd,bool translated=true){
        Accum all;
        for(int g=a;g<b;g+=dg)for(int d=u;d<w;d+=dd){
            int r=min(b,g+dg),e=min(w,d+dd);
            auto key=array<int,5>{x,g,r,d,e};
            auto it=acc.find(key);
            if(it==acc.end()){
                Port p=accessBox({span(d,e),span(g,r),extend(span(x,x+step))});
                it=acc.emplace(key,p).first;
            }
            Port z=it->second;
            if(translated)
                z.qs=z.qs+mv(460)*meet(span(g-(b-30),r-(a+30)),span(-30,30));
            all.push(z);
        }
        return all.get();
    }
};
Grid grid;
using Tab=array<Port,M>;
struct Table {
    vector<Node> inv;
    Tab off;
    vector<Rect> cells(const Tab &h,const Tab &l){
        vector<Rect> a;
        a.reserve(M*M);
        for(int i=0;i<M;i++)for(int j=0;j<M;j++){
            auto plus=[](const Node& n,const Port& p){return Node{n.q+out(p.qs),n.f+out(-p.is)};};
            a.push_back({lo+i*step,lo+j*step,plus(inv[i*M+j],h[i]),plus(inv[j*M+i],l[j])});
        }
        return a;
    }
    Table(){
        vector<Base> base;
        for(int h=lo;h<hi;h+=step)for(int l=lo;l<hi;l+=step)base.push_back(grid.inverter(h,l));
        for(int i=0;i<M;i++)for(int j=0;j<M;j++){
            auto d=base[i*M+j].d,g=base[j*M+i].g;
            inv.push_back({out(d.q+g.q+mv(200)*span(lo+i*step,lo+i*step+step)),out(d.f+g.f)});
        }
        stats("inv");
        for(int i=0;i<M;i++)off[i]=grid.port(lo+i*step,-30,30,0,1100,15,50);
        stats("off");
    }
    pair<Tab,Tab> drive(int a,int b,bool plateau){
        Tab t,u;
        for(int i=0;i<M;i++){
            int x=lo+i*step;
            t[i]=grid.port(x,a,b,vdd-50,vhigh+50,plateau?5:20,plateau?10:20);
            u[i]=grid.port(x,a,b,0,100,plateau?5:20,plateau?5:10);
        }
        return {t,u};
    }
};
