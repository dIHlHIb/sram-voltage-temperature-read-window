// Integer tests for piecewise-linear charge supports. Unit 1e-6 fC / mA.
constexpr int N=32,RATE=5000,A=50000;
using K=array<int,N>;
struct Dir {
    int a,b;
    int top(Bound x,Bound y)const{return a*(a<0?x.a:x.b)+b*(b<0?y.a:y.b);}
    int bot(Bound x,Bound y)const{return a*(a<0?x.b:x.a)+b*(b<0?y.b:y.a);}
};
constexpr Dir make(int j){
    if(j<4)return j==0?Dir{8,0}:j==1?Dir{0,8}:j==2?Dir{-8,0}:Dir{0,-8};
    return {(j&2?-1:1)*(j/4),(j&1?-1:1)*(8-j/4)};
}
constexpr int partner(int j){return j<4?(j^1):4*(8-j/4)+2*(j&1)+(j%4)/2;}
K blank(int y){K k;k.fill(y);return k;}
void larger(K&x,const K&y){for(int j=0;j<N;j++)x[j]=max(x[j],y[j]);}
int ceildiv(int x,int d){return x/d+(x%d>0);}
bool keep(const Rect&r,const K&k){
    for(int j=0;j<N;j++)if(make(j).bot(r.x.q,r.y.q)>8*(k[j]+A))return false;
    return true;
}
using List=vector<const Rect*>;
List choose(const vector<Rect>&a,const K&k){
    List u;
    for(auto& r:a)if(keep(r,k))u.push_back(&r);
    return u;
}
void narrow(List&u,const K&k){
    u.erase(remove_if(u.begin(),u.end(),[&](auto p){return !keep(*p,k);}),u.end());
    require(!u.empty(),"empty");
}
void join(K&k,const Rect&r){
    for(int j=0;j<N;j++)k[j]=max(k[j],ceildiv(make(j).top(r.x.q,r.y.q),8)+1);
}
K propose(const List&u,const K&k,int sub){
    K v=blank(-50000000);
    for(auto p:u)for(int j=0;j<N;j++){
        auto d=make(j);
        int f=d.top(p->x.f,p->y.f)+8*RATE+8;
        if(!sub&&f<=0)continue;
        int z=ceildiv(d.top(p->x.q,p->y.q),8)+1;
        v[j]=max(v[j],sub?min(z,k[j]+ceildiv(f,8*sub)):z);
    }
    return v;
}
K steady(const vector<Rect>&a,K seed,bool both=false){
    K k=both?blank(50000000):seed;
    for(int i=0;i<100;i++){
        auto u=choose(a,k);
        auto v=propose(u,k,0);
        larger(v,both?seed:k);
        if(both)for(int j=0;j<N;j++)v[j]=max(v[j],v[partner(j)]);
        if(v==k)return v;
        k=v;
    }
    throw runtime_error("stationary");
}
struct Hull {
    int h=5000,H=-5000,l=5000,L=-5000;
    void take(const Rect&r){
        h=min(h,r.h);H=max(H,r.h+step);l=min(l,r.l);L=max(L,r.l+step);
    }
    void show(string tag)const{cout<<tag<<" H "<<h<<' '<<H<<" L "<<l<<' '<<L<<endl;}
};
Hull bounds(const List&u,const K&k){
    Hull e;for(auto p:u)if(keep(*p,k))e.take(*p);return e;
}
vector<K> path(const vector<Rect>&a,K k,int time,int sub){
    List u=choose(a,k);
    vector<K> out{k};
    for(int i=1;i<=time*sub;i++){
        narrow(u,k);
        K v=propose(u,k,sub);
        for(int j=0;j<N;j++)require(v[j]<=k[j],"order");
        k=v;
        out.push_back(k);
        if(i%sub==0 && getenv("VERBOSE"))bounds(u,k).show(to_string(i));
    }
    return out;
}
