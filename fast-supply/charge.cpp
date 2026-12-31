// Independent numerical check, no safety decisions. Integrate the six physical
// charges by RK4. Invert the algebraic map at each stage with a fresh Jacobian.
// Only the scalar terminal evaluator is shared with the trapezoid experiment.
#include "scalar.hpp"
using V=array<double,6>;
using A=array<V,6>;
struct PointData { V q{},i{}; A J{}; };
struct Trial {
    int count,mode; // mode 3 high, 4/-4 restart, 1 low, 0 clean
    double load,hmax,ampl,rate,boost,period;
    double end() const {return abs(mode)==4?204:150;}
    double duration() const {return abs(ampl)/rate;}
    double vdd(double t) const {
        double phase=period>0 ? (1+cos((t-end())*(2*M_PI/period)))*.5
                     : clamp(1+(t-end())/duration(),0.,1.);
        return 1.05+min(0.,-ampl*.001)+ampl*.001*phase;
    }
    PointData evaluate(const V &x,double t,double g,double pulse) const {
        PointData z;
        double rail=vdd(t);
        double word=rail*clamp(min(.1*t,.25*(154-t)),0.,1.);
        if(mode==3)word-=.02*clamp((t-149.999)*1000,0.,1.)*clamp(.25*(154-t),0.,1.);
        // Each storage charge counts once. A drain's line contributions
        // include the number of cells in its group.
        for(int h:{0,2})for(int r:{h,h+1}){
            z.q[r]+=.2*x[r]; z.J[r][r]+=.2;
            double offset=h?.03:0;
            int other=r^1;
            for(int pol:{0,1}){
                double sign=pol?-1.:1., ref=pol?rail:0;
                auto m=calc(pol,{sign*(x[r]-ref),sign*(x[other]+offset-ref),0});
                for(int term:{0,1}){
                    int node=r^term;
                    z.q[node]+=sign*m.q[term].v;
                    z.i[node]-=sign*(m.rest[term]+(term?0:m.core.v));
                    z.J[node][r]+=m.q[term].p[0];z.J[node][other]+=m.q[term].p[1];
                }
            }
            int bit=4+((r%2)^int(h!=0&&mode!=-4));
            int n=h?64-count:count;
            auto m=calc(0,{x[bit],h?offset:word,x[r]});
            z.q[r]+=m.q[2].v; z.q[bit]+=n*m.q[0].v;
            z.i[r]+=m.core.v-m.rest[2]; z.i[bit]-=n*(m.core.v+m.rest[0]);
            z.J[r][bit]+=m.q[2].p[0]; z.J[r][r]+=m.q[2].p[2];
            z.J[bit][bit]+=n*m.q[0].p[0]; z.J[bit][r]+=n*m.q[0].p[2];
        }
        for(int r:{4,5}){
            double drop=rail-x[r],limit=count<=4?5:10;
            z.q[r]+=load*x[r]; z.J[r][r]+=load;
            z.i[r]+=g?g*drop:clamp(6*drop,-.06,.06)+(limit-.06)*clamp((drop-.11)/.04,0.,1.);
        }
        if(mode)z.i[3]-=.005;
        z.i[4]+=pulse;
        return z;
    }
    V field(V &x,V target,double t,double g,double pulse) const {
        for(int it=0;it<16;it++){
            auto z=evaluate(x,t,g,pulse);
            double err=0;
            for(int r=0;r<6;r++){
                z.q[r]=target[r]-z.q[r];
                require(isfinite(z.q[r]),"nonfinite");
                err=max(err,abs(z.q[r]));
            }
            if(err<2e-11)return z.i;
            // Gauss-Jordan elimination
            for(int r=0;r<6;r++){
                double inv=1/z.J[r][r];
                for(int j=r+1;j<6;j++)z.J[r][j]*=inv;
                z.q[r]*=inv;
                for(int j=0;j<6;j++)if(j!=r){
                    z.q[j]-=z.J[j][r]*z.q[r];
                    for(int k=r+1;k<6;k++)z.J[j][k]-=z.J[j][r]*z.J[r][k];
                }
            }
            for(int r=0;r<6;r++)x[r]+=z.q[r];
        }
        throw runtime_error("charge inversion");
    }
    void run() const {
        V x{vdd(0),0,vdd(0),0,vdd(0)-.003,vdd(0)};
        V q=evaluate(x,0,0,0).q;
        vector<double> stops={0,10,150,154,194,204};
        if(period==0)stops.push_back(max(0.,end()-duration()));
        if(abs(mode)>=3)for(double t=end();t>0;t-=10){
            stops.push_back(t);stops.push_back(t-.001);
        }
        sort(stops.begin(),stops.end());
        double high=-1,low=1,store=0,restart=0,guard=-1;
        auto axpy=[](V a,double h,V b){for(int j=0;j<6;j++)a[j]+=h*b[j];return a;};
        for(size_t s=1;s<stops.size();s++){
            double t0=stops[s-1],t1=stops[s];
            if(t0>=t1)continue;
            int parts=int(ceil((t1-t0)/hmax));
            double h=(t1-t0)/parts,g=t0>=194?boost:t0>=154?60:0;
            double pulse=mode==1?-.01:0;
            if(abs(mode)>=3&&t1<=end()&&fmod(end()-t1,10.)==0){
                require(abs(t1-t0-.001)<1e-10,"pulse split");
                pulse=(mode<0?.1:-.1)/(t1-t0);
            }
            for(int r=0;r<parts;r++){
                double t=t0+r*h,u=r+1==parts?t1:t+h;
                V a=field(x,q,t,g,pulse);
                V b=field(x,axpy(q,h/2,a),t+h/2,g,pulse);
                V c=field(x,axpy(q,h/2,b),t+h/2,g,pulse);
                V d=field(x,axpy(q,h,c),u,g,pulse);
                for(int j=0;j<6;j++)q[j]+=h/6*(a[j]+d[j]+2*(b[j]+c[j]));
                field(x,q,u,g,pulse);
                double rail=vdd(u),dh=rail-x[4],dl=rail-x[5];
                if(u==150){high=dh;low=dl;}
                restart=max(abs(dh),abs(dl));
                store=max({store,abs(rail-x[0]),abs(rail-x[2]),abs(x[1]),abs(x[3])});
                guard=max({guard,dh-.3,dl-.3,-dh-.1,-dl-.1});
            }
        }
        printf("storage %.8f high %.8f low %.8f restart %.8f guard_excess %.8f\n",
               store*1000,high*1000,low*1000,restart*1000,guard*1000);
    }
};
int main(int argc,char** argv){
    require(argc==9,"k mode load step mV mV/ps final_G period");
    Trial{atoi(argv[1]),atoi(argv[2]),atof(argv[3]),atof(argv[4]),
          atof(argv[5]),atof(argv[6]),atof(argv[7]),atof(argv[8])}.run();
}
