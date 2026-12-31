// Samples the storage invariant and the line supports with the reader's own device code. faces CARD TABLE Tlo Thi SAMPLES SEED M(fF)
#include "device.hpp"
#include <array>
#include <cstring>
#include <random>
#include <sstream>
#include <algorithm>
using A2=std::array<double,2>;
struct Cellv{A2 X,F;double I[2],dd[2],dg[2],ds[2];};
int main(int c,char**v){ Card k(v[1]); double lo=atof(v[3]),hi=atof(v[4]); long N=atol(v[5]); std::mt19937_64 g(atoll(v[6])); double rate=atof(v[7])*.002; std::uniform_real_distribution<> U;
 std::ifstream in(v[2]); string l; vector<vector<double>> K; while(getline(in,l)&&l.compare(0,6,"vertex")==0){std::istringstream s(l.substr(6));vector<double> a;double x;while(s>>x)a.push_back(x/67108864.);K.push_back(a);}
 vector<A2> p={{1,0},{0,1},{-1,0},{0,-1}}; for(int i=1;i<=7;i++)for(int a:{1,-1})for(int b:{1,-1})p.push_back({a*i/8.,b*(8-i)/8.});
 double worst=1,sumI=-9,sig=9,hiI=-9,g1[2]={9,-9},g2[2]={9,-9},g3=0,xm=0,ym=0,slope=0,worstRest=0; long kept=0,contact=0;
 for(int block=0;block<200;block++){ double T=block%3==0?lo:block%3==1?hi:lo+(hi-lo)*U(g); Mos n(k,0,T),q(k,1,T),nm(k,0,.5*(lo+hi)),*rf=&nm; double refH=(*rf)(1,0,1).q[2].v,refL=(*rf)(1,0,0).q[2].v;
  double o[4]; for(double&x:o)x=U(g)<.7?(U(g)<.5?-.03:.03):.06*U(g)-.03; // nH pH nL pL
  auto inv=[&](double V,double x,double y,A2&X,A2&F,A2*dR){ double H=V-x,L=y; auto a=n(H,L+o[0],0),b=q(x,V-L-o[1],0),c=n(L,H+o[2],0),d=q(V-L,x-o[3],0);
    double QH=.2*H+a.q[0].v-b.q[0].v+c.q[1].v-d.q[1].v, QL=.2*L+c.q[0].v-d.q[0].v+a.q[1].v-b.q[1].v; double IH=-a.i[0].v+b.i[0].v-c.i[1].v+d.i[1].v, IL=-c.i[0].v+d.i[0].v-a.i[1].v+b.i[1].v; X={-QH,QL};F={-IH,IL};
    if(dR)*dR={-.2-.820-a.q[0].a[0]+b.q[0].a[1]-c.q[1].a[1]+d.q[1].a[0], c.q[0].a[1]-d.q[0].a[0]+a.q[1].a[0]-b.q[1].a[1]}; };
  for(long i=0;i<N/200;i++){ double V=.95+.1*(U(g)<.1?0:U(g)<.1?1:U(g)); double x=-.3+.65*U(g),y=-.2+.56*U(g); double wl=U(g)<.35?V-.02*U(g):V*U(g); bool plat=wl>=V-.02; double b0=V-(-.1+.4*U(g)),b1=V-(-.1+.4*U(g)); if(U(g)<.2)b1=V+.1; if(U(g)<.2)b0=V-.3; double s1=U(g)<.5?-.03:.03,s2=U(g)<.5?-.03:.03;
    A2 X,F,X0,F0,dR; inv(V,x,y,X,F,nullptr); inv(V,.08,.275,X0,F0,&dR); auto h=n(b0,wl+s1,V-x),lw=n(b1,wl+s2,y);
    A2 z={X[0]-X0[0]+.915-(h.q[2].v-refH-.82*(V-1)), X[1]-X0[1]+1.5+(lw.q[2].v-refL)}; A2 f={F[0]+h.i[2].v,F[1]-lw.i[2].v};
    double w=(V-.95)/.005; int j=std::min(19,std::max(0,int(w))); w-=j; bool in=true; double lev[32]; for(int r=0;r<32&&in;r++){lev[r]=K[j][r]*(1-w)+K[j+1][r]*w; if(p[r][0]*z[0]+p[r][1]*z[1]>lev[r]+.05)in=false;} if(!in)continue; kept++; xm=std::max(xm,std::abs(x));ym=std::max(ym,std::abs(y));
    for(int r=0;r<32;r++){ double kp=200*(K[j+1][r]-K[j][r]), sp=std::abs(p[r][0]*dR[0]+p[r][1]*dR[1]+kp); slope=std::max(slope,sp); if(p[r][0]*z[0]+p[r][1]*z[1]>=lev[r]){contact++; double s=-(p[r][0]*f[0]+p[r][1]*f[1]+.005+.002*sp); if(s<worst)worst=s;} }
    double I=lw.i[0].v; sumI=std::max(sumI,I-.5*f[1]-.16*f[0]); if(plat)sig=std::min(sig,I-.5*f[1]); hiI=std::max(hiI,h.i[0].v);
    // endpoint gradients of a selected high: drop 0..30 mV, any gate, any source error up to 350 mV
    auto e=n(V-.03*U(g),-.03+(V+.06)*U(g),V-(-.35+.7*U(g))); double*t=e.q[0].a; g1[0]=std::min(g1[0],t[0]);g1[1]=std::max(g1[1],t[0]);g2[0]=std::min(g2[0],t[1]);g2[1]=std::max(g2[1],t[1]);g3=std::max(g3,std::abs(t[2])); } }
 printf("%s kept %ld contacts %ld worst inward slack %.6f mA, largest |face+reference slope| %.4f fF (allowed %s), |x| %.3f |y| %.3f V, load %.4f signal %.4f high draw %.2e, dQ/db %.4f..%.4f dQ/dg %.4f..%.2e dQ/dH %.5f\n",v[2]+(strlen(v[2])>9?strlen(v[2])-9:0),kept,contact,worst,slope,v[7],xm,ym,sumI,sig,hiI,g1[0],g1[1],g2[0],g2[1],g3); }
