// Additional high-side comparison. Straight segment between endpoint triples.
// Independent of which storage records or word-line bins the endpoints used.
#include "column.hpp"
int main(int argc,char** argv)try{
    require(argc==2 && Tcell.lo>=0 && Tcell.hi<=85,"inputs");
    B dd,dg,ds;
    bool first=true;
    auto visit=[&](const Four &f,Box,Point){
        auto &p=f.q[0].p;
        dd=first?p[0]:hull(dd,p[0]);
        dg=first?p[1]:hull(dg,p[1]);
        ds=first?p[2]:hull(ds,p[2]);first=false;
    };
    // b within 30 mV below V, H within 350 mV, gate in [-30,V+30] mV.
    for(int v=950;v<1050;v+=10)
      for(int s=v-350;s<v+360;s+=10)
        for(int g=-30;g<v+40;){
            int u=min(g+(g<v-150?100:20),v+40);
            pieces(0,{span(v-30,v+10),span(g,u),span(s,s+10)},visit);
            g=u;
        }
    require(!first,"no pairs");
    ofstream out(argv[1]);out<<hexfloat;
    auto put=[&](string k,B v){out<<k<<' '<<v.lo<<' '<<v.hi<<'\n';printf("%s %.10g %.10g\n",k.c_str(),v.lo,v.hi);};
    put("dd",dd);put("dg",dg);put("ds",ds);
    out.close();require(out.good(),"file");
}catch(exception& e){printf("FAIL %s\n",e.what());return 1;}
