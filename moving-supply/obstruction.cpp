// A necessary test using only the stated postconditions on the high side.
// Every row faces the chosen line with its high storage node.
#include "column.hpp"
int main(int argc,char** argv)try{
  require(argc==2&&Tcell.lo==85&&Tcell.hi==85,"hot");
  Accum off,on;
  // For the selected gate offset -30 mV, WL = (V-.020)*f.
  for(vdd=950;vdd<1050;vdd+=10){
      vhigh=vdd+10;
      for(int s=vdd-350;s<vhigh+350;s+=10){
          for(int d=vdd-300;d<vhigh+100;d+=25){
              auto D=span(d,min(d+25,vhigh+100));
              off.push(accessBox({D,0,extend(span(s,s+10))}));
          }
          for(int d=vdd-110;d<vhigh+100;d+=20){
              auto D=span(d,min(d+20,vhigh+100));
              for(int g=-30;g<vhigh-50;){
                  int u=min(g+(g<700?80:20),vhigh-50);
                  on.push(accessBox({D,span(g,u),extend(span(s,s+10))}));
                  g=u;
              }
          }
      }
  }
  auto a=off.get(),b=on.get();
  ofstream out(argv[1]);out<<hexfloat;
  auto put=[&](string k,B v){out<<k<<' '<<v.lo<<' '<<v.hi<<'\n';printf("%s %.10g %.10g\n",k.c_str(),v.lo,v.hi);};
  put("I",a.id);put("dd",a.dd);put("ds",a.ds);put("sel",b.id);put("res",b.res);
  out.close();require(out.good(),"output");
}catch(exception& e){printf("FAIL %s\n",e.what());return 1;}
