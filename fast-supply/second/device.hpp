// Reader's own scalar transcription of the stated charge law. The card is read at run time.
#pragma once
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <map>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>
using std::string; using std::vector;
struct Dual { double v,a[3];                       // value and d/d(D,G,S)
  Dual(double x=0):v(x),a{0,0,0}{} };
#define EACH for(int i=0;i<3;i++)
static inline Dual lift(const Dual&x,double f,double g){Dual r(f);EACH r.a[i]=g*x.a[i];return r;}
static inline Dual operator+(const Dual&x,const Dual&y){Dual r(x.v+y.v);EACH r.a[i]=x.a[i]+y.a[i];return r;}
static inline Dual operator-(const Dual&x,const Dual&y){Dual r(x.v-y.v);EACH r.a[i]=x.a[i]-y.a[i];return r;}
static inline Dual operator-(const Dual&x){return lift(x,-x.v,-1);}
static inline Dual operator*(const Dual&x,const Dual&y){Dual r(x.v*y.v);EACH r.a[i]=x.a[i]*y.v+x.v*y.a[i];return r;}
static inline Dual operator/(const Dual&x,const Dual&y){double w=1/y.v;Dual r(x.v*w);EACH r.a[i]=(x.a[i]-r.v*y.a[i])*w;return r;}
static inline Dual Exp(const Dual&x){double e=std::exp(x.v);return lift(x,e,e);}
static inline Dual Log(const Dual&x){return lift(x,std::log(x.v),1/x.v);}
static inline Dual Log1p(const Dual&x){return lift(x,std::log1p(x.v),1/(1+x.v));}
static inline Dual Sqrt(const Dual&x){double s=std::sqrt(x.v);return lift(x,s,.5/s);}
static inline Dual Pow(const Dual&x,double p){double s=std::pow(x.v,p);return lift(x,s,p*s/x.v);}
static inline Dual Sq(const Dual&x){return lift(x,x.v*x.v,2*x.v);}
static inline Dual Pos(const Dual&x){return x.v>0?x:Dual(0);}
static inline double sq(double x){return x*x;}
static inline Dual clipExp(const Dual&x){return x.v>34?Dual(5.834617425e14):x.v<-34?Dual(1.713908431e-15):Exp(x);}

struct Card { std::map<string,double> p[2];        // 0 nmos, 1 pmos
  Card(const char*file){ std::ifstream in(file); if(!in)throw std::runtime_error("card");
    string l; int cur=-1; std::regex pair("([a-z_][a-z0-9_]*)\\s*=\\s*([-+0-9.eE]+)");
    while(getline(in,l)){ for(char&c:l)c=tolower(c);
      size_t s=l.find_first_not_of(" \t"); if(s==string::npos||l[s]=='*')continue;
      if(l.compare(s,6,".model")==0)cur=l.find("pmos")!=string::npos?1:0;
      if(cur<0)continue;
      for(std::sregex_iterator it(l.begin(),l.end(),pair),e;it!=e;++it)p[cur][(*it)[1]]=std::stod((*it)[2]); } }
};
struct TermSet { Dual q[3],i[3]; };                // charge fC and current mA INTO terminals D,G,S
struct Mos {
  std::map<string,double> m; bool n;
  double get(const char*k){auto it=m.find(k); if(it==m.end()){ if(string(k)=="kt1l"||string(k)=="prt")return 0; throw std::runtime_error(string("missing ")+k);} return it->second;}
#define P(x) double x=get(#x)
  static constexpr double Q=1.60219e-19,ES=1.03594e-10,KB=8.617087e-5,PI=3.14159265358979323846,TINY=1.713908431e-15,BIG=5.834617425e14;
  double T,kT,kT0,W,L,cox,cp,phi,sphi,vb,xd,scale,shift,polyStart,vt2,eta,out,flat,edge,polyK,mm,lit,bulkCV,rs,vel,fringe,
    isD,isS,botD,sideD,botS,sideS,pre,barrier,debye,ac,kt,kb,mu0,uA,uB,uC,vs,pbj,psw;
  // raw card numbers needed at evaluation time
  double toxe,toxp,k1,k2,dvt1,dvt2,dvtp0,dvtp1,xj,nfactor,voff,voffcv,ags,keta,pclm,pdiblcb,pvag,delta,pscbe1,pscbe2,fprout,pdits,pditsd,pditsl,
    alpha0,alpha1,beta0,agidl,bgidl,egidl,aigc,bigc,cigc,aigsd,bigsd,cigsd,cgdo,cgdl,ckappad,moin,mjswd,cgbo,aigbacc,bigbacc,cigbacc,aigbinv,bigbinv,cigbinv,nigbacc,nigbinv,eigbinv,lint;
  static double theta(double z){double e=std::exp(-z);return e/(sq(1-e)+2*TINY*e);}
  static Dual theta(const Dual&z){Dual e=Exp(-z);return e/(Sq(Dual(1)-e)+Dual(2*TINY)*e);}
  Mos(const Card&c,int pol,double celsius):m(c.p[pol]),n(pol==0){
    #define R(x) x=get(#x)
    R(toxe);R(toxp);R(k1);R(k2);R(dvt1);R(dvt2);R(dvtp0);R(dvtp1);R(xj);R(nfactor);R(voff);R(voffcv);R(ags);R(keta);R(pclm);R(pdiblcb);R(pvag);R(delta);
    R(pscbe1);R(pscbe2);R(fprout);R(pdits);R(pditsd);R(pditsl);R(alpha0);R(alpha1);R(beta0);R(agidl);R(bgidl);R(egidl);R(aigc);R(bigc);R(cigc);R(aigsd);
    R(bigsd);R(cigsd);R(cgdo);R(cgdl);R(ckappad);R(moin);R(mjswd);R(cgbo);R(aigbacc);R(bigbacc);R(cigbacc);R(aigbinv);R(bigbinv);R(cigbinv);R(nigbacc);R(nigbinv);R(eigbinv);R(lint);
    P(epsrox);P(wint);P(xl);P(vth0);P(dsub);P(minv);P(ngate);P(ndep);P(nsd);P(eta0);P(vfb);P(u0);P(ua);P(ub);P(vsat);P(pdiblc1);P(pdiblc2);P(drout);P(rdsw);
    P(jsd);P(jswd);P(jswgd);P(cjd);P(cjswd);P(cjswgd);P(acde);P(cjs);P(cjsws);P(cjswgs);P(kt1);P(kt1l);P(kt2);P(ute);P(ua1);P(ub1);P(uc1);P(at);P(prt);P(tpb);P(tcj);P(tpbsw);P(tcjsw);P(xtid);
    const double T0=300.15; T=273.15+celsius; double dt=celsius-27,r=T/T0,x=dt/T0; kT=KB*T; kT0=KB*T0;
    W=1e-6-2*wint; L=45e-9+xl-2*lint; double ox=epsrox*8.85418e-12; cox=ox/toxe; cp=ox/toxp;
    double Eg=1.16-.000702*T0*T0/(T0+1108), ni=1.45e10*std::exp(21.5565981-Eg/(2*kT0));
    phi=kT0*std::log(ndep/ni)+.4; sphi=std::sqrt(phi); vb=kT0*std::log(nsd*ndep/(ni*ni));
    xd=std::sqrt(2*ES*phi/(Q*ndep*1e6)); scale=L/std::sqrt(ES*xd/cox);
    shift=(n?1:-1)*vth0; polyStart=vfb+phi; vt2=n?4*(shift-polyStart):0;
    eta=eta0*theta(dsub*scale); out=pdiblc1*theta(drout*scale)+pdiblc2;
    kt=(kt1+kt1l/L)*x; kb=kt2*x;
    flat=shift-theta(dvt1*scale)*(vb-phi)-phi-k1*sphi+kt;
    edge=kT0*std::log(ngate/nsd); polyK=1e6*Q*ES*ngate/(cox*cox); mm=.5+std::atan(minv)/PI; lit=std::sqrt(3*xj*toxe); bulkCV=1+std::pow(1e-7/L,.6);
    mu0=u0*std::pow(r,ute); uA=ua+ua1*x; uB=ub+ub1*x; uC=uc1*x; vs=vsat-at*x; rs=.5*(rdsw+prt*x)*(1+std::sqrt(1.01)); vel=W*vs*cox*rs;
    fringe=2*ox/PI*std::log(1+.4e-6/toxe);
    double EgT=1.16-.000702*T*T/(T+1108), mult=std::exp(Eg/kT0-EgT/kT+xtid*std::log(r));
    const double width=1e-6;
    // Drain area 1.0e-13, perimeter 1.3 um. Source area 1.1e-13, perimeter 1.2 um. Gate edge 1 um.
    isD=mult*(1e-13*jsd+.3e-6*jswd+width*jswgd); isS=mult*(1.1e-13*jsd+.2e-6*jswd+width*jswgd);
    double tj=1+tcj*dt,ts=1+tcjsw*dt;
    botD=1e-13*cjd*tj; sideD=(.3e-6*cjswd+width*cjswgd)*ts; botS=1.1e-13*cjs*tj; sideS=(.2e-6*cjsws+width*cjswgs)*ts;
    pbj=1-tpb*dt; psw=1-tpbsw*dt;
    pre=(n?4.97232e-7:3.42537e-7)*W/(toxe*toxe); barrier=-(n?7.45669e11:1.16645e12)*toxe;
    debye=std::sqrt(ES*kT0/(Q*ndep*1e6))/3; ac=acde*std::pow(ndep/2e16,-.25)/(1e8*toxp);
  }
  Dual polyDep(const Dual&g)const{ Dual a=Pos(g-polyStart);
    Dual loss=Dual(2*polyK)*Sq(a/polyK)/Sq(1+Sqrt(1+2*a/polyK)); Dual h=1.07-loss;
    return g-2.24*loss/(2.24-h+Sqrt(Sq(h)+.224)); }
  static Dual frac(const Dual&d,const Dual&s,double e){return 2*d/(s+d+e+Sqrt(Sq(s-d-e)+4*e*s));}
  Dual cen(const Dual&g)const{Dual th=1.9e-9/(1+Pow((g+vt2)/(2e8*toxp),.7));return cp/(1+(cp/ES)*th);}
  static Dual junc(const Dual&v,double cap,double pot,double mj){
    if(v.v<=0)return cap*v*(1-.5*mj*v/pot);
    return cap*pot*(Pow(1+v/pot,1-mj)-1)/(1-mj); }
  TermSet operator()(double vD,double vG,double vS)const{
    Dual D(vD),G(vG),S(vS); D.a[0]=G.a[1]=S.a[2]=1;
    const double eps=.02,h=.001; bool rev=vD<vS;
    Dual d=rev?S-D:D-S, vbs=rev?-D:-S, gate=G-S;
    Dual g=polyDep(G+vbs);
    Dual j=vbs+30-h, lower=2*vbs*30/(60-j+Sqrt(Sq(j)+120*h));
    double pf=.95*phi; Dual top=pf-lower-h, b=2*pf*lower/(2*pf-top+Sqrt(Sq(top)+4*h*pf));
    Dual r=Sqrt(phi-b), dep=xd*r/sphi, nn=1+nfactor*ES/(dep*cox), sw=nn*kT;
    Dual sce=(vb-phi)*theta(dvt1*scale*Sqrt(xd/dep)/(1+dvt2*b));
    Dual vth=shift+k1*(r-sphi)-k2*b-sce-eta*d+kt+kb*b+sw*Log(1+dvtp0/L*(1+Exp(-dvtp1*d)));
    auto over=[&](double m,double off){ Dual raw=g-vth, l=m*raw/sw, le=l.v>30?l+Exp(-l):Log1p(Exp(l));
      return sw*le/(m+nn*(cox*xd/ES)*Exp((off-(1-m)*raw)/sw)); };
    Dual u=over(mm,voff), v=over(.5,voffcv);
    Dual geom=L/(L+2*Sqrt(xj*dep)), kk=.5*k1/r+k2, b0=1+kk*geom, den=1+keta*b;
    Dual bulk=(b0-kk*ags*geom*Sq(geom)*u)/den, acv=b0*bulkCV/den;
    // charge
    Dual a=v-kT*Log(1+v*(2*k1*sphi+v)/(moin*kT*k1*k1))-h, dr=Sqrt(Sq(a)+4*h*v);
    Dual drive=a.v>=0?(a+dr)*.5:2*h*v/(dr-a), sc=drive/acv, t=frac(d,sc,eps), z=1-.5*t;
    Dual src=.5*(1+t*(-4./3+t*(2./3-2./15*t)))/Sq(z), unit=1-.5*t+Sq(t)/(12*z), drn=unit-src;
    Dual area=W*L*cen(v), fac=-area*drive;
    auto ov=[&](const Dual&gd){Dual o=gd+eps,rt=Sqrt(Sq(o)+4*eps),neg=o.v>0?-2*eps/(o+rt):.5*(o-rt),k=Sqrt(1-4*neg/ckappad);
      return W*((cgdo+fringe+cgdl)*gd-cgdl*(neg+.5*ckappad*(k-1)));};
    Dual gd=G-D, oD=ov(gd), oS=ov(gate);
    Dual jD=junc(D,botD,pbj,.5)+junc(D,sideD,psw,mjswd), jS=junc(S,botS,pbj,.5)+junc(S,sideS,psw,mjswd);
    Dual qd=fac*(rev?src:drn)-oD+jD, qs=fac*(rev?drn:src)-oS+jS;
    Dual fb=flat-g+b-eps, drop=.5*(fb+Sqrt(Sq(fb)-4*eps*flat)), x0=g-b-flat;
    double link=h*toxp; Dual l=debye-Exp(ac*x0)*debye-link, r0=Sqrt(Sq(l)+4*link*debye), thick=debye-2*link*debye/(r0-l);
    Dual a0=W*L*cp/(1+(cp/ES)*thick), psi0=x0+drop-v, sub0=k1*(Sqrt(.25*k1*k1+psi0)-.5*k1);
    Dual qg=a0*(sub0-drop)+area*drive*(1-(1-unit)/acv)+oD+oS+cgbo*L*G;
    // channel current
    Dual field=(u+2*vth)/toxe, mu=mu0/(1+field*(uA+uB*field+uC*b)), e=2*vs*L/mu, w=u+2*kT;
    Dual lin=w+bulk*e+3*vel*bulk*w, fre=w*(e+2*vel*w), quad=vel*Sq(bulk), sat=2*fre/(lin+Sqrt(Sq(lin)-4*quad*fre));
    Dual ds=sat*frac(d,sat,delta), dl=sat-d-delta, diff=dl.v>-.01?2*delta*d/(dl+Sqrt(Sq(dl)+4*delta*sat)+2*delta):d-ds;
    if(diff.v<0)diff=0;
    Dual va=(e+sat+2*vel*u*(1-.5*bulk*sat/w))/(1+bulk*vel);
    Dual gc=mu*cen(u)*(W/L)*u*(1-.5*ds*bulk/w)/(1+ds/e), gl=gc/(1+gc*rs);
    Dual pocket=w/(w+fprout*std::sqrt(L)), pv=1+pvag*u/e, clm=pocket*pv*(1+rs*gl)*L*(1+sat/e)/(pclm*lit);
    Dual cl=Log1p(clm*diff/va)/clm, dibl=Sq(w)*pv/((w+bulk*sat)*out*(1+pdiblcb*b)), dits=(1+(1+pditsl*L)*Exp(pditsd*d))*pocket/pdits;
    Dual main=ds*gl*(1+diff/dibl)*(1+diff/dits)*(1+cl);
    auto tail=[&](double arg,double floor){return diff.v<arg/34?Dual(floor):Exp(-arg/diff);};
    Dual extra=main*diff*(pscbe2/L)*tail(pscbe1*lit,1/BIG), sub=main*diff*(alpha0/L+alpha1)*tail(beta0,TINY);
    Dual psi=x0+drop-u, vox=u+k1*(Sqrt(.25*k1*k1+psi)-.5*k1);
    Dual ig=pre*L*g*kT*Log(1+clipExp((g-shift)/kT))*clipExp(barrier*(aigc-bigc*vox)*(1+cigc*vox));
    Dual ed=Exp(-ds),d2=Sq(ds),near=(1-(1+ds)*ed), far=(ed-1+ds), dn=d2+.0002;
    Dual igd=ig*((rev?far:near)+.0001)/dn, igs=ig*((rev?near:far)+.0001)/dn;
    auto tun=[&](const Dual&y){Dual ee=Sqrt(Sq(y-edge)+.0001);return pre*lint*y*ee*clipExp(barrier*(aigsd-bigsd*ee)*(1+cigsd*ee));};
    Dual tD=tun(gd),tS=tun(gate);
    auto soft=[&](const Dual&x,double nn1){Dual q=x/(kT*nn1);return q.v>34?x:nn1*kT*Log(1+clipExp(q));};
    double ba=-7.45669e11*toxe;
    Dual igb=4.97232e-7*W*L/(toxe*toxe)*(g-b)*(soft(-x0,nigbacc)*clipExp(ba*(aigbacc-bigbacc*drop)*(1+cigbacc*drop))
        +.75610*soft(vox-eigbinv,nigbinv)*clipExp(ba*1.31724*(aigbinv-bigbinv*vox)*(1+cigbinv*vox)));
    auto gidl=[&](const Dual&f,const Dual&jn){if(f.v<=0||jn.v<=0)return Dual(0);
      Dual fc=f.v<bgidl/100?Dual(3.720075976e-44):Exp(-bgidl/f);Dual c3=jn*Sq(jn);return 1e-6*agidl*f*fc*c3/(.0002+c3);};
    Dual x=D-S, gD=gidl((x-polyDep(gate)-egidl)/(3*toxe),D), gS=gidl((-x-polyDep(gd)-egidl)/(3*toxe),S);
    Dual di=isD*(1-clipExp(-D/kT)), si=isS*(1-clipExp(-S/kT));
    Dual cd=rev?-(main+extra):main+extra+sub, cs=rev?main+extra+sub:-(main+extra);
    TermSet o; o.q[0]=1e15*qd;o.q[1]=1e15*qg;o.q[2]=1e15*qs;
    o.i[0]=1e3*(cd+gD+di-igd-tD); o.i[1]=1e3*(tD+tS+igd+igs+igb); o.i[2]=1e3*(cs+gS+si-igs-tS);
    return o; }
};
