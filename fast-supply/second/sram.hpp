// Reader's own column simulator. Every row has its own bits, offsets, word line and disturbances.
#pragma once
#include "device.hpp"
#include <algorithm>
#include <array>
#include <memory>
#include <random>
using std::array; using std::max; using std::min;
struct Wave {                                       // continuous, piecewise linear
  vector<double> t,y;
  double at(double s)const{ if(s<=t.front())return y.front(); if(s>=t.back())return y.back();
    size_t k=std::upper_bound(t.begin(),t.end(),s)-t.begin(); double w=(s-t[k-1])/(t[k]-t[k-1]); return y[k-1]+w*(y[k]-y[k-1]); }
};
struct Pulse{double a,b,q;};                        // charge q spread evenly over [a,b]
struct Current { double dc=0; vector<Pulse> p;      // disturbance injected into one node
  double mean(double a,double b)const{ double s=dc*(b-a); for(auto&u:p){double l=max(a,u.a),h=min(b,u.b); if(h>l)s+=u.q*(h-l)/(u.b-u.a);} return s/(b-a);} 
  double worst()const{                              // largest absolute charge in any closed 10 ps window
    vector<double> s; for(auto&u:p)for(double x:{u.a,u.b}){s.push_back(x);s.push_back(x-10);}
    double m=std::abs(dc)*10;
    for(double x:s){double c=0;for(auto&u:p){double l=max(x,u.a),h=min(x+10,u.b);if(h>l)c+=std::abs(u.q)*(h-l)/(u.b-u.a);} m=max(m,c+std::abs(dc)*10);} return m;} };
struct Read { double start,D,off,next;              // release, last observation (absolute), full deselection, next release
  double boost=60,boostFrom=0;                      // last part of precharge at another conductance
  vector<char> sel; vector<Wave> dip,ramp; };       // per group: V-WL on plateau, fraction during turn on
struct Group { int bit=1,copies=1; array<double,6> off{}; Current na,nb; }; // node a joins line 0, b line 1
struct Trace { double T=85,E0=110,E1=110; Wave V; vector<Group> g; vector<Read> r; array<double,2> d0{}; double e0=0; Current l0,l1; };
struct Score { double high=-1,low=1,restart=0,store=0,guard=-1; vector<double> releases; };
struct Column {
  const Trace&s; Mos n,p;
  Column(const Card&c,const Trace&t):s(t),n(c,0,t.T),p(c,1,t.T){}
  double word(const Read&r,int j,double t)const{
    if(!r.sel[j]||t<=r.start||t>=r.off)return 0;
    double V=s.V.at(t),u=t-r.start,full=max(0.,V-r.dip[j].at(t));
    if(u<10)full*=r.ramp[j].at(u);
    if(t>r.D)full*=(r.off-t)/(r.off-r.D);
    return full; }
  struct Cellx { double q[2],i[2],c[2][2],k[2][2],lq[2],li[2],lc[2][2],lk[2][2],bc[2],bk[2]; };
  // c = dQ/dx, k = d(inflow)/dx for nodes a,b. l* belong to the lines (row = line, column = cell node). b*: node against its line.
  void cell(const Group&g,double V,double wl,const double*x,const double*b,Cellx&z,double*lineC,double*lineK)const{
    z=Cellx{};
    for(int j=0;j<2;j++){z.q[j]=.2*x[j];z.c[j][j]=.2;}
    for(int j=0;j<2;j++){ int o=1-j;
      { TermSet m=n(x[j],x[o]+g.off[2*j],0);
        z.q[j]+=m.q[0].v; z.q[o]+=m.q[1].v; z.i[j]-=m.i[0].v; z.i[o]-=m.i[1].v;
        z.c[j][j]+=m.q[0].a[0]; z.c[j][o]+=m.q[0].a[1]; z.c[o][j]+=m.q[1].a[0]; z.c[o][o]+=m.q[1].a[1];
        z.k[j][j]-=m.i[0].a[0]; z.k[j][o]-=m.i[0].a[1]; z.k[o][j]-=m.i[1].a[0]; z.k[o][o]-=m.i[1].a[1]; }
      { TermSet m=p(V-x[j],V-x[o]-g.off[2*j+1],0);
        z.q[j]-=m.q[0].v; z.q[o]-=m.q[1].v; z.i[j]+=m.i[0].v; z.i[o]+=m.i[1].v;
        z.c[j][j]+=m.q[0].a[0]; z.c[j][o]+=m.q[0].a[1]; z.c[o][j]+=m.q[1].a[0]; z.c[o][o]+=m.q[1].a[1];
        z.k[j][j]-=m.i[0].a[0]; z.k[j][o]-=m.i[0].a[1]; z.k[o][j]-=m.i[1].a[0]; z.k[o][o]-=m.i[1].a[1]; }
      { TermSet m=n(b[j],wl+g.off[4+j],x[j]);
        z.lq[j]=m.q[0].v; z.li[j]=-m.i[0].v; z.q[j]+=m.q[2].v; z.i[j]-=m.i[2].v;
        z.c[j][j]+=m.q[2].a[2]; z.k[j][j]-=m.i[2].a[2]; z.bc[j]=m.q[2].a[0]; z.bk[j]=-m.i[2].a[0];
        z.lc[j][j]=m.q[0].a[2]; z.lk[j][j]=-m.i[0].a[2]; lineC[j]=m.q[0].a[0]; lineK[j]=-m.i[0].a[0]; } } }
  static double clip(double x,double l,double h){return min(h,max(l,x));}
  struct Env{double V;vector<double> wl;bool pre;double G,M;};
  // Solve Q(x) = target + a*I(x) with extra charges already in target. Updates x, returns flows.
  void solve(vector<double>&x,const vector<double>&target,double a,const Env&e,vector<double>&flow,vector<double>*charge)const{
    int m=s.g.size(),N=2*m+2; vector<Cellx> z(m);
    for(int it=0;;it++){
      double S[2][2]={{s.E0,0},{0,s.E1}},K[2]={0,0},q[2]={s.E0*x[2*m],s.E1*x[2*m+1]},f[2];
      for(int l=0;l<2;l++){ double d=e.V-x[2*m+l];
        if(e.pre){f[l]=e.G*d;K[l]=-e.G;}
        else{ double b=(e.M-.06)/.04; f[l]=clip(6*d,-.06,.06)+clip(b*(d-.11),0,e.M-.06); K[l]=(std::abs(d)<.01?-6:0)-(d>.11&&d<.15?b:0);} }
      double lc[2],lk[2]; vector<array<double,2>> C1(m),K1(m);
      for(int j=0;j<m;j++){ cell(s.g[j],e.V,e.wl[j],&x[2*j],&x[2*m],z[j],lc,lk);
        for(int l=0;l<2;l++){double w=s.g[j].copies;q[l]+=w*z[j].lq[l];f[l]+=w*z[j].li[l];S[l][l]+=w*lc[l];K[l]+=w*lk[l];} }
      double err=0; vector<double> r(N);
      for(int j=0;j<m;j++)for(int l=0;l<2;l++){r[2*j+l]=target[2*j+l]+a*z[j].i[l]-z[j].q[l];err=max(err,std::abs(r[2*j+l]));}
      for(int l=0;l<2;l++){r[2*m+l]=target[2*m+l]+a*f[l]-q[l];err=max(err,std::abs(r[2*m+l]));S[l][l]-=a*K[l];}
      if(!std::isfinite(err))throw std::runtime_error("nonfinite");
      if(err<1e-10){ for(int j=0;j<m;j++)for(int l=0;l<2;l++){flow[2*j+l]=z[j].i[l];if(charge)(*charge)[2*j+l]=z[j].q[l];}
        for(int l=0;l<2;l++){flow[2*m+l]=f[l];if(charge)(*charge)[2*m+l]=q[l];} return; }
      if(it>40)throw std::runtime_error("newton");
      // eliminate each cell's 2x2 block
      double R[2]={r[2*m],r[2*m+1]};
      vector<array<double,6>> back(m);
      for(int j=0;j<m;j++){ auto&c=z[j]; double A[2][2],B[2],Cc[2];
        for(int u=0;u<2;u++){for(int v=0;v<2;v++)A[u][v]=c.c[u][v]-a*c.k[u][v]; B[u]=c.bc[u]-a*c.bk[u]; Cc[u]=s.g[j].copies*(c.lc[u][u]-a*c.lk[u][u]);}
        double det=A[0][0]*A[1][1]-A[0][1]*A[1][0],I[2][2]={{A[1][1]/det,-A[0][1]/det},{-A[1][0]/det,A[0][0]/det}};
        double y[2]={I[0][0]*r[2*j]+I[0][1]*r[2*j+1],I[1][0]*r[2*j]+I[1][1]*r[2*j+1]};
        back[j]={y[0],y[1],I[0][0]*B[0],I[0][1]*B[1],I[1][0]*B[0],I[1][1]*B[1]};
        for(int u=0;u<2;u++){R[u]-=Cc[u]*y[u]; S[u][0]-=Cc[u]*back[j][2+2*u]; S[u][1]-=Cc[u]*back[j][3+2*u];} }
      double det=S[0][0]*S[1][1]-S[0][1]*S[1][0],dx[2]={(S[1][1]*R[0]-S[0][1]*R[1])/det,(S[0][0]*R[1]-S[1][0]*R[0])/det};
      double big=max(std::abs(dx[0]),std::abs(dx[1])); vector<double> u(N); u[2*m]=dx[0];u[2*m+1]=dx[1];
      for(int j=0;j<m;j++)for(int l=0;l<2;l++){u[2*j+l]=back[j][l]-back[j][2+2*l]*dx[0]-back[j][3+2*l]*dx[1];big=max(big,std::abs(u[2*j+l]));}
      double damp=big>.2?.2/big:1; for(int j=0;j<N;j++)x[j]+=damp*u[j];
    } }
  Env env(const Read&r,double t,bool pre,double G)const{Env e;e.V=s.V.at(t);e.pre=pre;e.G=G;int k=0;for(int j=0;j<(int)s.g.size();j++)k+=r.sel[j]?s.g[j].copies:0;
    e.M=k<=4?5:10;for(int j=0;j<(int)s.g.size();j++)e.wl.push_back(pre?0:word(r,j,t));return e;}
  Score run(double hmax,FILE*dump=nullptr)const{
    int m=s.g.size(),N=2*m+2; vector<double> x(N); double V=s.V.at(0);
    for(int j=0;j<m;j++){double s1=j%2?s.e0:-s.e0; x[2*j]=s.g[j].bit?V-s.e0:-s1; x[2*j+1]=s.g[j].bit?s1:V+s.e0;}
    x[2*m]=V-s.d0[0];x[2*m+1]=V-s.d0[1];
    vector<double> stops; auto add=[&](double t){if(t>0&&t<s.r.back().next)stops.push_back(t);};
    for(double t:s.V.t)add(t);
    auto cur=[&](const Current&c){for(auto&u:c.p){add(u.a);add(u.b);}};
    cur(s.l0);cur(s.l1);for(auto&g:s.g){cur(g.na);cur(g.nb);}
    for(auto&r:s.r){for(double t:{r.start,r.start+10,r.start+150,r.D,r.off,r.next})add(t); if(r.boostFrom>0)add(r.next-r.boostFrom);
      for(int j=0;j<m;j++)if(r.sel[j]){for(double t:r.dip[j].t)add(t);for(double t:r.ramp[j].t)add(r.start+t);}}
    stops.push_back(s.r.back().next); std::sort(stops.begin(),stops.end());
    vector<double> clean{0}; for(double t:stops)if(t-clean.back()>1e-9)clean.push_back(t);
    Score o; vector<double> q(N),f(N),f2(N),tg(N); size_t ri=0;
    solve(x,vector<double>(N,0),0,env(s.r[0],0,false,60),f,&q,true); // charges only
    const double gam=1-std::sqrt(.5);
    for(size_t k=1;k<clean.size();k++){ double a=clean[k-1],b=clean[k];
      while(ri+1<s.r.size()&&a>=s.r[ri].next-1e-9)ri++;
      const Read&r=s.r[ri]; bool pre=a>=r.off-1e-9; double G=pre&&r.boostFrom>0&&a>=r.next-r.boostFrom-1e-9?r.boost:60;
      int parts=max(1,int(std::ceil((b-a)/hmax-1e-9))); if(b-a>.02)parts=max(parts,2); double h=(b-a)/parts;
      vector<double> inj(N); for(int j=0;j<m;j++){inj[2*j]=s.g[j].na.mean(a,b);inj[2*j+1]=s.g[j].nb.mean(a,b);} inj[2*m]=s.l0.mean(a,b);inj[2*m+1]=s.l1.mean(a,b);
      for(int i=0;i<parts;i++){ double t=a+i*h,t2=i+1==parts?b:t+h;
        for(int j=0;j<N;j++)tg[j]=q[j]+h*gam*inj[j];
        solve(x,tg,h*gam,env(r,t+gam*h,pre,G),f,nullptr);
        for(int j=0;j<N;j++)tg[j]=q[j]+h*inj[j]+h*(1-gam)*f[j];
        solve(x,tg,h*gam,env(r,t2-1e-12,pre,G),f2,&q);
        double vv=s.V.at(t2);
        for(int l=0;l<2;l++){double d=vv-x[2*m+l]; o.guard=max({o.guard,d-.3,-d-.1});
          if(!pre&&t2>=r.start+150-1e-9&&t2<=r.D+1e-9){bool any=false; for(int j=0;j<m;j++)if(r.sel[j]&&(s.g[j].bit?l==1:l==0))any=true; if(any)o.low=min(o.low,d);else o.high=max(o.high,d);}}
        for(int j=0;j<m;j++){int hi=s.g[j].bit?0:1; o.store=max({o.store,std::abs(vv-x[2*j+hi]),std::abs(x[2*j+1-hi])});}
        if(dump)fprintf(dump,"%.5f %.6f %.6f %.6f\n",t2,vv,vv-x[2*m],vv-x[2*m+1]);
      }
      if(std::abs(b-r.next)<1e-9){double w=max(std::abs(s.V.at(b)-x[2*m]),std::abs(s.V.at(b)-x[2*m+1]));o.releases.push_back(w);o.restart=max(o.restart,w);}
    }
    return o; }
  void solve(vector<double>&x,const vector<double>&,double,const Env&e,vector<double>&f,vector<double>*q,bool)const{ // evaluate charges at given voltages
    int m=s.g.size(); double lc[2],lk[2]; double L[2]={s.E0*x[2*m],s.E1*x[2*m+1]}; Cellx z;
    for(int j=0;j<m;j++){cell(s.g[j],e.V,e.wl[j],&x[2*j],&x[2*m],z,lc,lk);for(int l=0;l<2;l++){(*q)[2*j+l]=z.q[l];f[2*j+l]=z.i[l];L[l]+=s.g[j].copies*z.lq[l];}}
    for(int l=0;l<2;l++)(*q)[2*m+l]=L[l]; }
};
// Independent legality check of a trace against the claimed hypotheses. Empty string if legal.
inline string illegal(const Trace&s,bool rail=true){
  char b[200]; int rows=0; for(auto&g:s.g)rows+=g.copies; if(rows!=64)return "rows";
  if(rail){ for(size_t k=1;k<s.V.t.size();k++){ double sl=(s.V.y[k]-s.V.y[k-1])/(s.V.t[k]-s.V.t[k-1]); if(std::abs(sl)>.002+1e-12){snprintf(b,200,"slew %g",sl);return b;} }
    for(auto&r:s.r){ double lo=s.V.at(r.start),hi=lo; for(double t:s.V.t)if(t>r.start&&t<r.D){lo=min(lo,s.V.at(t));hi=max(hi,s.V.at(t));} for(double t:{r.D}){lo=min(lo,s.V.at(t));hi=max(hi,s.V.at(t));}
      if(hi-lo>.0255+1e-12){snprintf(b,200,"swing %g",hi-lo);return b;} } }
  for(double v:s.V.y)if(v<.95-1e-12||v>1.05+1e-12)return "range";
  if(s.T<0||s.T>85||min(s.E0,s.E1)<90||max(s.E0,s.E1)>110)return "T or load";
  for(auto&g:s.g){for(double x:g.off)if(std::abs(x)>.03+1e-15)return "offset"; if(max(g.na.worst(),g.nb.worst())>.05+1e-9)return "node budget";}
  if(max(s.l0.worst(),s.l1.worst())>.1+1e-9)return "line budget";
  if(s.e0>.00025||max(std::abs(s.d0[0]),std::abs(s.d0[1]))>.007)return "start";
  double prev=0; for(auto&r:s.r){ if(std::abs(r.start-prev)>1e-9||r.D-r.start<150-1e-9||r.off<=r.D||r.off>r.D+4+1e-9||r.next<r.off+50-1e-9)return "clock"; prev=r.next;
    int k=0; for(size_t j=0;j<s.g.size();j++)if(r.sel[j]){k+=s.g[j].copies;for(double y:r.dip[j].y)if(y<0||y>.02+1e-15)return "dip";for(double y:r.ramp[j].y)if(y<0||y>1)return "ramp";if(r.ramp[j].y.front()!=0||r.ramp[j].at(10)!=1)return "ramp ends";}
    if(k<1||k>8)return "rows selected"; }
  return ""; }
