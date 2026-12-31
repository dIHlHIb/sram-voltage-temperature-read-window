// Floating point search only. Nodes 0/1 selected H/L, 2/3 idle H/L,
// 4/5 lines. Idle lows face selected highs. At most two symmetry orbits.
#include "scalar.hpp"
using Vec=array<double,6>;
using Mat=array<Vec,6>;
struct Data{Vec q{},i{};Mat c{},g{};};
struct Run {
 int k=1;
 double ext=110,M=5,noise=1,gate=.03,dt=.5,D=150;
 bool trace=false, same=false, backward=false;
 double v0=1.05,amp=0,dur=1,end=150,period=0;
 double supply(double t){
     if(period>0) return v0+amp*(1-cos(2*M_PI*(t-end+period/2)/period))/2;
     return v0+amp*clamp((t-end+dur)/dur,0.,1.);
 }
 Data law(Vec x,double t,bool pc){
   Data r;
   double v=supply(t), w=v*clamp(min(t/10.,(D+4-t)/4),0.,1.);
   if(noise==3)w-=.02*clamp((t-D+.001)/.001,0.,1.)*clamp((D+4-t)/4,0.,1.);
   auto add=[&](int pol,int d,int g,int s,double vg,int n){
     double a=pol?-1.:1.,b=pol?v:0;
     auto dev=calc(pol,{a*(x[d]-b),a*(vg-b),s>=0?x[s]:0});
     int ix[]={d,g,s};
     for(int u=0;u<3;u++){
       int j=ix[u];if(j<0)continue;
       double m=j>=4?n:1, f=u==0?1:u==2?-1:0;
       r.q[j]+=a*m*dev.q[u].v;
       r.i[j]-=a*m*(dev.rest[u]+f*dev.core.v);
       for(int l=0;l<3;l++)if(ix[l]>=0){
         r.c[j][ix[l]]+=m*dev.q[u].p[l];
         r.g[j][ix[l]]-=m*f*dev.core.p[l];
       }
     }
   };
   for(int j=0;j<4;j++){
     r.c[j][j]+=.2;r.q[j]+=.2*x[j]; // add: node j may already hold gate charge of its partner
     for(int p:{0,1})add(p,j,j^1,-1,x[j^1]+(j<2?0.:gate),1);
     add(0,4+((j&1)^(same?0:j>>1)),-1,j,(j<2?w:gate),j<2?k:64-k);
   }
   for(int j:{4,5}){
      double d=v-x[j],b=(M-.060)/.04;
      r.q[j]+=ext*x[j];r.c[j][j]+=ext;
      r.i[j]+=pc?60*d:clamp(6*d,-.06,.06)+clamp(b*(d-.11),0.,M-.06);
      r.g[j][j]-=pc?60:(abs(d)<.01?6:d>.11&&d<.15?b:0);
   }
   r.i[4]-=.01*clamp(noise,-1.,1.);r.i[3]-=.005*min(1.,abs(noise));
   return r;
 }
 double hi=-1,lo=1,storage=0,restart=0,worst=0,guard=-10;
 Vec simulate(){
   Vec x={supply(0),0,supply(0),0,supply(0)-.003,supply(0)};
   double t=0,pc=D+4,finish=pc+50;
   auto z=law(x,0,false);
   while(t<finish){
      bool pre=t>=pc;
      if(t==pc)z=law(x,t,true);
      double u=min(t+dt,finish);
      for(double stop:{10.,150.,D,pc,end-dur,end})if(t<stop)u=min(u,stop);
      if(noise==3){
          for(int j=0;D-j*10>t;j++){
              double stop=D-j*10;u=min(u,stop);
              if(stop-.001>t)u=min(u,stop-.001);
          }
      }
      if(abs(noise)>=4){
          for(int j=0;finish-j*10>t;j++){
              double stop=finish-j*10;u=min(u,stop);
              if(stop-.001>t)u=min(u,stop-.001);
          }
      }
      if(abs(noise)==2 && t<finish-.001)u=min(u,finish-.001);
      double h=(u-t)*.5;
      double extra=abs(noise)==2?(noise>0?1:-1)*(.02*h-(t>=finish-.001?.10:0)):0;
      if(abs(noise)>=4)extra=(noise>0?1:-1)*(.02*h-(fmod(finish-u,10.)==0?.1:0));
      if(noise==3)extra=.02*h-(u<=D&&fmod(D-u,10.)==0? .1:0);
      for(int it=0;;it++){
         auto b=law(x,u,pre); Vec r; Mat a;
         double err=0;
         for(int j=0;j<6;j++){
           r[j]=z.q[j]-b.q[j]+h*((backward?b.i[j]:z.i[j])+b.i[j])+(j==4?extra:0);err=max(err,abs(r[j]));
           for(int l=0;l<6;l++)a[j][l]=b.c[j][l]-(backward?2:1)*h*b.g[j][l];
         }
         if(err<2e-11){z=b;break;}
         require(it<20&&isfinite(err),"iteration");
         for(int j=0;j<6;j++)for(int l=j+1;l<6;l++){
            double q=a[l][j]/a[j][j];r[l]-=q*r[j];
            for(int m=j+1;m<6;m++)a[l][m]-=q*a[j][m];
         }
         for(int j=5;j>=0;j--){
             for(int l=j+1;l<6;l++)r[j]-=a[j][l]*r[l];
             x[j]+=r[j]/=a[j][j];
             require(isfinite(x[j]),"voltage");
         }
      }
      t=u;double v=supply(t),a=v-x[4],b=v-x[5];
      if(t>=150&&t<=D){if(a>hi){hi=a;worst=t;} lo=min(lo,b);}
      storage=max({storage,abs(v-x[0]),abs(x[1]),abs(v-x[2]),abs(x[3])});
      guard=max({guard,a-.3,b-.3,-a-.1,-b-.1});
      restart=max(abs(a),abs(b));
      if(trace)printf("%.8f %.10g %.10g %.10g %.10g %.10g %.10g %.10g\n",t,v,x[0],x[1],x[2],x[3],x[4],x[5]);
   }
   return x;
 }
 void show(){
    hi=-1;lo=1;storage=0;restart=0;guard=-10;
    simulate();
    printf("k %d C %g N %g dt %g D %g A %g dur %.10g end %g period %g storage %.7f high %.8f @ %.5f low %.8f restart %.8f guard_excess %.6f\n",
     k,ext,noise,dt,D,amp*1000,dur,end,period,storage*1000,hi*1000,worst,lo*1000,restart*1000,guard*1000);
 }
};
int main(int argc,char** argv){
 setvbuf(stdout,nullptr,_IOLBF,0);
 if(argc>1){
    Run r; r.k=atoi(argv[1]);r.M=r.k>4?10:5;r.ext=atof(argv[2]);r.noise=atof(argv[3]);
    r.dt=atof(argv[4]);r.D=atof(argv[5]);r.amp=atof(argv[6])*.001;r.dur=atof(argv[7]);
    r.end=atof(argv[8]);r.period=atof(argv[9]);r.v0=1.05-max(r.amp,0.);
    r.trace=argc>10;r.same=(r.noise==-4);r.backward=getenv("BE")!=nullptr;r.show();return 0;
 }
 for(int k:{1,8})for(double n:{0.,1.})for(double c:{90.,110.}){
   Run r;r.k=k;r.M=k>4?10:5;r.ext=c;r.noise=n;r.show();
   for(double a:{-.1,.1}){
      r.amp=a;r.v0=1.05-max(0.,a);r.dur=.01;
      r.end=150;r.show();r.dur=150;r.show();r.dur=.01;r.end=204;r.show();
      for(double p:{10.,40.,100.,300.,600.}){r.period=p;r.end=150;r.show();}
      r.period=0;
   }
 }
}
