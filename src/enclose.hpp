// Adapted from capacity/src at 42059ab5 (MIT, dIHlHIb). See LICENSE.
#pragma once
#include "law.hpp"
#include <unordered_map>
#include <functional>
// Cell assembly and tile enclosures. Deviations x = (VDD - VQ, VQB); the sign
// of charge and current on node Q is flipped to match.
struct Term{
    B q,f,d,g;
    void include(const Term& a){q=hull(q,a.q);f=hull(f,a.f);d=hull(d,a.d);g=hull(g,a.g);}
};
struct Entry{Term t[2];bool ok=true;};
struct Row:Term{
    bool ok=true;
    void add(const Term& a,int sign){
        q=q+sign*a.q;f=f-sign*(B(1)*a.f);d=d+a.d;g=g-a.g;
    }
};
struct Eval{
    int misses=0;
    Entry range(int pol,Box b,bool access,int depth=0){
        Entry e;bool first=true;
        auto visit=[&](const Four& y,Box v,Point o){
            for(int i=0;i<(access?1:2);i++){
                int a=access?2:i;
                auto& q=y.q[a];
                Term t{full(q,v,o),current(y,a,full(y.core,v,o)),q.p[a],access?q.p[0]:q.p[1-i]};
                if(first)e.t[i]=t;else e.t[i].include(t);
            }
            first=false;
        };
        try{pieces(pol,b,visit);require(!first,"coverage");return e;}
        catch(runtime_error& err){
            int k=0;for(int i:{1,2})if(width(b[i])>width(b[k]))k=i;
            if(depth==12||width(b[k])<.00006){
                if(++misses<7)printf("unsupported %d %.4g %.4g %.4g %s\n",pol,b[0].mid(),b[1].mid(),b[2].mid(),err.what());
                e.ok=false;return e;
            }
            Box c=b;c[k].lo=b[k].hi=b[k].mid();
            auto a=range(pol,b,access,depth+1);if(!a.ok)return a;
            auto d=range(pol,c,access,depth+1);if(!d.ok)return d;
            for(int i:{0,1})a.t[i].include(d.t[i]);
            return a;
        }
    }
    Entry split(int pol,Box b,bool access,double maxgate=.01){
        Entry e;bool first=true;
        int nd=access?max(1,int(ceil(width(b[0])/.020001))):1;
        int ng=max(1,int(ceil(width(b[1])/maxgate-1.e-7)));
        auto part=[](B x,int j,int n){
            return B(j?x.lo+width(x)*j/n:x.lo,j+1<n?x.lo+width(x)*(j+1)/n:x.hi);
        };
        for(int j=0;j<ng;j++)for(int k=0;k<nd;k++){
            auto z=range(pol,{part(b[0],k,nd),part(b[1],j,ng),b[2]},access);
            if(!z.ok)return z;
            if(first)e=z;
            else for(int a:{0,1})e.t[a].include(z.t[a]);
            first=false;
        }
        return e;
    }
};
inline B mv(int n){return B(n)/1000;}
int vdd;
B span(int,int);
#include "cache.hpp"
struct Law:Eval{
    B V,W;
    double cacheStep=0;
    Law(int supply,int offsets):V(mv(supply)),W(sym(mv(offsets).hi)){}
    B phys(int i,B x)const{return i?x:V-x;}
    Entry inv(int i,B x,B y,int pol,double step){
        B drain=(pol==i?V-x:x)+sym(2e-12);
        B gate=(pol==i?y:V-y)+W+sym(2e-12);
        // DC face checks request direct gate partitioning, without caching.
        if(cacheStep==0)return split(pol,{drain,gate,0},false,step);
        return unionInv(*this,pol,drain,gate);
    }
    Row row(int i,B x,B y,Row r,double step=.01){
        if(!r.ok)return r;
        r.q=r.q+dec(spec::storageShunt)*x;r.d=r.d+dec(spec::storageShunt);
        for(int k:{0,1}){
            int s=(k?-1:1)*(i?1:-1);
            auto a=inv(i,x,y,k,step),b=inv(1-i,y,x,k,step);
            if(!a.ok||!b.ok){r.ok=false;return r;}
            r.add(a.t[0],s);r.add(b.t[1],s);
        }
        return r;
    }
};
