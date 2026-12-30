// Point estimates only. Use physical volts, Q in fC.
#ifdef INTERVAL
#include "law.hpp"
#else
#include "scalar/law.hpp"
#endif
#include <iomanip>
using Pair=array<double,2>;
struct View {Pair q{},f{}; double a[2][2]{};};
double V,off[6];
View cell(Pair v,double w,Pair d){
    View b;
    for(int i:{0,1}){
        b.q[i]+=.2*v[i];b.a[i][i]+=.2;
        for(int k:{0,1,2}){
            int pol=k==1, s=1-2*pol;
            double r=pol?V:0;
            Point p={k==2?d[i]:s*(v[i]-r),s*((k==2?w:v[1-i])+off[3*i+k]-r),k==2?v[i]:0};
            auto t=eval(pol,{p[0],p[1],p[2]},p,p[0]<p[2]);
            for(int j=k==2?2:0;j<(k==2?3:2);j++){
                int u=j==1?1-i:i;
                b.q[u]+=s*t.q[j].v.mid();
                b.f[u]-=s*current(t,j,t.core.v).mid();
                b.a[u][u]+=t.q[j].p[j].mid();
                if(k!=2)b.a[u][1-u]+=t.q[j].p[1-j].mid();
            }
        }
    }
    return b;
}
struct Path {
    Pair x,d;
    View b;
    double last=-1,absLast=-1,high=2,low=-1;
    bool half;
    void step(double w,Pair drains,double dt,double noise,bool implicit) {
        auto z=x;
        Pair t;
        for(int i:{0,1})t[i]=b.q[i]+dt*((i?noise:-noise)+(implicit?.5:1)*b.f[i]);
        for(int k=0;;k++){
            auto e=cell(z,w,drains);
            Pair y;
            for(int i:{0,1})y[i]=t[i]+(implicit?.5*dt:0)*e.f[i]-e.q[i];
            if(max(abs(y[0]),abs(y[1]))<2e-10){x=z;b=e;break;}
            require(k<30,"solve");
            auto a=e.a;
            double det=a[0][0]*a[1][1]-a[1][0]*a[0][1];
            z[0]+=(a[1][1]*y[0]-a[0][1]*y[1])/det;
            z[1]+=(a[0][0]*y[1]-a[1][0]*y[0])/det;
        }
        high=min(high,x[0]);low=max(low,x[1]);
    }
    void run(int mv,int bits,bool h,int rise,int noise,int n,int method){
        half=h;V=mv/1000.;
        for(int j=0;j<6;j++)off[j]=bits&(1<<j)?.030:-.030;
        x=h?Pair{V,0}:Pair{0,V};d={V-.05,h?V+.05:.1};
        double wl=h?V:V-.02;
        b=cell(x,0,{V,V});
        for(int j=1;j<=n;j++)step(0,{V+j*(d[0]-V)/n,V+j*(d[1]-V)/n},1./n,.005*(noise<0),method);
        int nr=rise?n*rise:1;
        for(int j=1;j<=nr;j++)step(wl*j/nr,d,(rise?rise:.01)/nr,.005*(noise<0),method);
        for(int j=0;j<30*n;j++){
            if(x[0]<.680 || x[1]>.180)absLast=(j+1.)/n;
            if(x[0]<V-.320 || x[1]>.180)last=(j+1.)/n;
            // periodic bursts start after an initial gap of >=10 ps from earlier noise,
            // or use zero pre-plateau noise when bursts start sooner.
            step(wl,d,1./n,noise<0?.005:((j+10*n-noise*n)%(10*n)<n?.050:0),method);
        }
        auto end=x;
        for(int j=1;j<=4*n;j++)step(wl*(1-j/(4.*n)),d,1./n,.005*(noise<0),method);
        cout<<int(Tcell.lo)<<','<<mv<<','<<bits<<','<<half<<','<<rise<<','<<noise<<','<<n<<','<<method<<','<<last<<','<<absLast<<','<<end[0]<<','<<end[1]<<','<<high<<','<<low<<','<<x[0]<<','<<x[1]<<'\n';
    }
};
int main(int argc,char**argv){
    cout<<setprecision(10);
    int n=atoi(argv[1]),method=atoi(argv[2]),full=atoi(argv[3]);
    for(int v:{950,975,1000,1025,1050})for(int h:{0,1})for(int bits=0;bits<64;bits++){
        if(bits!=(h?35:3)&&!full)continue;
        for(int rise:{0,10})for(int noise:{-1,0,3,6,9}){
            if(noise>=0&&bits!=(h?35:3))continue;
            Path{}.run(v,bits,h,rise,noise,n,method);
        }
    }
}
