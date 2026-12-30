// Test all inequalities again, retaining integer summaries sufficient for audit.
// Unlike proposal, projections below use signed 64-bit arithmetic throughout.
struct Audit {
    I kept=0,contacts=0;


    ofstream file;
    Audit(string prefix):file(prefix+".txt"){
        require(file.good(),"file");
    }
    void levels(string tag,const K&k){
        file<<tag;
        for(auto v:k){require(abs(v)<=50000000,"level");file<<' '<<v;}
        file<<'\n';
    }
    void hand(const K&a,const K&b,bool swap=false){
        for(int j=0;j<N;j++)require(a[swap?partner(j):j]<=b[j],"handoff");
    }
    static I sup(const Bound&x,const Bound&y,int j,int sign){
        I a=make(j).a*sign,b=make(j).b*sign;
        return max(a*x.a,a*x.b)+max(b*y.a,b*y.b);
    }
    Hull test(const string&tag,const vector<Rect>&a,const K&k,const K&h,int speed=1){
        array<I,N> flow;flow.fill(-1000000000);
        I count=0,check=0;
        Hull e;
        for(int j=0;j<N;j++){
            require(k[j]>=h[j] && abs(k[j])<=50000000 && abs(h[j])<=50000000,"order");

        }
        for(const auto&r:a){
            int j=0;
            for(;j<N;j++)if(-sup(r.x.q,r.y.q,j,-1)>8LL*(k[j]+A))break;
            if(j!=N)continue;
            e.take(r);++count;
            for(j=0;j<N;j++){
                if(sup(r.x.q,r.y.q,j,1)<8LL*h[j])continue;
                ++check;flow[j]=max(flow[j],sup(r.x.f,r.y.f,j,1));
            }
        }
        require(count>0&&check>0&&e.h>lo&&e.H<hi&&e.l>lo&&e.L<hi,"edge");
        kept+=count;contacts+=check;
        file<<tag<<' '<<count<<' '<<check<<' '<<e.h<<' '<<e.H<<' '<<e.l<<' '<<e.L<<' '<<speed;
        for(int j=0;j<N;j++){
            I s=flow[j]+8LL*speed*(k[j]-h[j]);
            require(s < -8LL*RATE,"contact");
            file<<' '<<flow[j];
        }
        file<<'\n';
        return e;
    }
    Hull stationary(string tag,const vector<Rect>&a,const K&k){
        levels(tag,k);return test("still",a,k,k);
    }
    void moves(const string&tag,const vector<Rect>&a,const vector<K>&p,int n){
        levels(tag,p.front());
        for(size_t i=1;i<p.size();i++){
            levels("to",p[i]);test("step",a,p[i-1],p[i],n);
        }
    }
    void start(const vector<Rect>&a,const K&idle){
        K k=blank(-50000000);
        for(auto&r:a)if(r.h+step>=vdd-101&&r.h<=vhigh+71&&r.l+step>=-56&&r.l<=56){
            for(int j=0;j<N;j++){
                I b=sup(r.x.q,r.y.q,j,1);
                require(b<8LL*idle[j],"initial");
                k[j]=max(k[j],int(b));
            }
        }
        file<<"initial";for(auto x:k)file<<' '<<x;file<<'\n';
    }
};
