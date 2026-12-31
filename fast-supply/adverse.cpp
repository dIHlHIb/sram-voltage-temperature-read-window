// At 85 C, H-facing selected access (-30 mV gate offset, WL=V-20 mV).
// Only used for a necessary bound during observation. Include negative drops.
#include "column.hpp"
int main(int argc,char** argv)try{
    require(argc==2 && Tcell.lo==85 && Tcell.hi==85,"hot");
    Accum a;
    B dg;
    auto take=[&](const Four &f,Box,Point){
       dg=hull(dg,f.q[0].p[1]);
    };
    for(int v=950;v<1050;v+=10)
      for(int s=v-350;s<v+360;s+=10)
        for(int d=v-30;d<v+110;d+=20){
            Box z{span(d,d+20),span(v-50,v-40),extend(span(s,s+10))};
            pieces(0,z,take);
            a.push(accessBox(z));
        }
    ofstream out(argv[1]);out<<hexfloat;
    auto put=[&](string k,B v){out<<k<<' '<<v.lo<<' '<<v.hi<<'\n';printf("%s %.10g %.10g\n",k.c_str(),v.lo,v.hi);};
    auto p=a.get();
    put("dd",p.dd);put("dg",dg);put("ds",p.ds);put("I",p.id);
    out.close();require(out.good(),"output");
}catch(exception& e){printf("FAIL %s\n",e.what());return 1;}
