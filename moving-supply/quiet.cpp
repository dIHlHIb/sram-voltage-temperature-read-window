// Independent local refinement around the ready box. Fixed gate offsets
// permit integrating each row at the actual offsets up to the ideal rails.
#include "qsrc/column.hpp"
#include <string>
using namespace std;
using R=array<B,2>;
struct Tile{R z,f;B raw,net; int x,y;};
vector<Tile> all;
constexpr int N=32;
using L=array<double,N>;
int grid=2,n=50;
B bin(int i){return span(grid*i,grid*(i+1));}
struct SlabData {
  Law c;
  vector<Port> a[2],near;
  vector<vector<State>> m;
  double speed=0;
  SlabData():c(vdd,30){
    c.V=rail();c.cacheStep=.005;
    m.resize(2*n,vector<State>(2*n));
    for(int i:{0,1})for(int j=-n;j<n;j++)
       a[i].push_back(coverPort(c.phys(i,bin(j)),vdd-300,vhigh+100,-30,30));
    // b <= V on the keeper suffix or outward positive precharge deficit
    for(int j=-n;j<n;j++){
       Accum agg;
       for(int g=-30;g<30;g+=5)for(int d=vdd-300;d<vhigh;d+=15)
          agg.push(accessBox({span(d,min(vhigh,d+15)),span(g,g+5),extend(bin(j))}));
       near.push_back(agg.get());
    }
    for(int i:{0,1}){
       auto u=c.inv(i,0,0,0,.005),v=c.inv(i,0,0,1,.005);
       auto b=c.inv(1-i,0,0,0,.005),d=c.inv(1-i,0,0,1,.005);
       require(u.ok&&v.ok&&b.ok&&d.ok,"anchor");
       auto ref=accessBox({c.V,span(-30,30),i?B(0):c.V});
       B rate=i?u.t[0].g-v.t[0].d+b.t[1].g-d.t[1].d+ref.sd:
          -dec(.2)-u.t[0].d+v.t[0].g-b.t[1].d+d.t[1].g-ref.ss-ref.sd;
       speed=max(speed,rate.mag());
    }
    vector<vector<B>> netRow(2*n,vector<B>(2*n));
    for(int r:{0,1}){
      vector<vector<R>> grad(2*n,vector<R>(2*n));
      for(int i=0;i<2*n;i++)for(int j=0;j<2*n;j++){
          auto& t=m[i][j];
          t.v[0]=bin(i-n);t.v[1]=bin(j-n);
          auto row=c.row(r,t.v[r],t.v[1-r],Row{});
          if(r==1) netRow[i][j]=row.f;
          require(row.ok,"row");
          auto& p=a[r][r?j:i];
          // Integrate supply fixed, b fixed, including access storage slope.
          grad[i][j][r]=row.d+p.ss; grad[i][j][1-r]=row.g;
          t.f[r]=row.f-sign(r)*p.is;
      }
      for(int lead:{0,1}){
          auto move=[&](int k,auto f,auto put){
              for(int s:{-1,1}){
                  B sum=0;
                  for(int j=n-(s<0);j>=0&&j<2*n;j+=s){
                      B next=sum+s*mv(grid)*f(j)[k];
                      put(j,hull(sum,next));sum=next;
                  }
              }
          };
          auto g=[&](int i,int j){return lead?grad[j][i]:grad[i][j];};
          move(lead,[&](int i){return g(i,n);},[&](int i,B v){
            move(1-lead,[&](int j){return g(i,j);},[&](int j,B w){
                auto& z=(lead?m[j][i]:m[i][j]).z[r];
                z=lead?meet(z,v+w):v+w;
            });
          });
      }
      B delta=hull(a[r][n].sd,a[r][n-1].sd)*span(-300,100);
      for(auto &row:m)for(auto& t:row)t.z[r]=t.z[r]+sign(r)*delta;
    }
    for(int i=0;i<2*n;i++)for(int j=0;j<2*n;j++){
       auto& t=m[i][j];
       all.push_back({{t.z[0],t.z[1]},{t.f[0],t.f[1]},near[j].id,near[j].net-netRow[i][j],i-n,j-n});
    }
  }
};
int main(int argc,char** argv)try{
   require(argc==6,"args"); setvbuf(stdout,nullptr,_IOLBF,0);
   faces={{1,0},{0,1},{-1,0},{0,-1}};
   for(int j=1;j<=7;j++)for(int a:{1,-1})for(int b:{1,-1})faces.push_back({a*j/8.,b*(8-j)/8.});
   int step=stoi(argv[1]),x=stoi(argv[2]),y=stoi(argv[3]),count=stoi(argv[4]);
   double slope=0; vector<R> initial;
   for(vdd=950;vdd<1050;vdd+=step){
       vhigh=min(1050,vdd+step);
       SlabData s;
       slope=max(slope,s.speed);stats("refined");
       for(int a:{n-1,n})for(int b:{n-1,n})initial.push_back({s.m[a][b].z[0],s.m[a][b].z[1]});
   }
   printf("anchor %.8f\n",slope);
   B H=mv(57),D=dec(.0065);
   L k{};double margin=10;
   auto init=[&](int a,int r){return a*grid>=-r&& (a+1)*grid<=r;};
   require(x%grid==0&&y%grid==0&&x<=grid*n&&y<=grid*n,"mesh");
   for(auto& t:all)if(init(t.x,x)&&init(t.y,y))
      for(int i=0;i<N;i++)k[i]=max(k[i],up(faces[i].dot(t.z).hi));
   ofstream out(argv[5]);out<<hexfloat;
   auto put=[&](string tag,B v){out<<tag<<" "<<v.lo<<" "<<v.hi<<"\n";};
   put("slope",slope);put("high",x);put("low",y);put("time",count);
   vector<Tile*> a;for(auto& t:all)if(init(t.x,x)&&init(t.y,y))a.push_back(&t);
   for(int j=0;j<=count;j++){
      out<<"face";for(double v:k)out<<" "<<v;out<<"\n";
      L cap;
      for(int i=0;i<N;i++)cap[i]=(B(k[i])+H).hi;
      vector<Tile*> b;
      int xm=0,ym=0;
      for(auto t:a){
         int i=0;while(i<N&&faces[i].dot(t->z).lo<=cap[i])i++;
         if(i==N){
            xm=max({xm,-t->x,t->x+1});ym=max({ym,-t->y,t->y+1});
            b.push_back(t);
         }
      }
      a.swap(b);
      double raw=0; for(auto t:a)raw=max(raw,t->raw.hi);
      put("stage",raw);
      L h=k;
      if(j<count)for(int i=0;i<N;i++){
        // Untrusted proposal, exact audit below
        auto p=faces[i];
        auto hi=[&](R r){return p.x*(p.x>=0?r[0].hi:r[0].lo)+p.y*(p.y>=0?r[1].hi:r[1].lo);};
        for(double s=.25;s>1e-6;s/=2){
           double z=max(0.,k[i]-s+1e-9);
           for(auto t:a)if(hi(t->f)+D.hi+s>=-1e-10)z=max(z,hi(t->z)+1e-9);
           h[i]=min(h[i],z);
        }
      }
      for(auto t:a)for(int i=0;i<N;i++){
          auto p=faces[i];require(h[i]<=k[i],"order");
          if(p.dot(t->z).hi>=h[i])margin=min(margin,-(p.dot(t->f)+D+(B(k[i])-h[i])).hi);
      }
      printf("off %d %zu x %d y %d slack %.8g\n",j,a.size(),xm*grid,ym*grid,margin);
      require(!a.empty()&&margin>0,"drift");k=h;
   }
   double start=1;
   for(auto z:initial)for(int i=0;i<N;i++)start=min(start,(B(k[i])-faces[i].dot(z)).lo);
   put("start",start);require(start>0,"start");
   double best=1,raw=0;int coef=0,clip=0;B width=0;
   for(auto t:a)raw=max(raw,t->raw.hi);
   for(int i=0;i<=60;i++){
     B w=B(i)/10000;double fixed=0;
     vector<double> joint;for(auto t:a)joint.push_back(((1-w)*t->raw+w*t->net).hi);
     for(int c=-160;c<=180;c+=10){
         B u=mv(c);if(u.lo< -k[3])continue;
         double m=fixed;
         for(size_t l=0;l<a.size();l++){auto t=a[l]; if(t->z[1].hi>=u.lo)m=max(m,t->raw.hi);if(t->z[1].lo<=(u+mv(7)).hi)m=max(m,joint[l]);}
         B cost=w*(u+mv(64)+k[3]),rate=B(m)+D*w;
         if(rate.hi<best){best=rate.hi;coef=i;clip=c;width=cost;}
     }
   }
   put("raw",raw);put("comp",best);put("clip",clip);put("weight",coef);put("width",width);put("slack",margin);
   printf("cost %.9f %.9f w %d c %d B %.8f\n",raw,best,coef,clip,width.hi);
   out.close();require(out.good(),"output");
}catch(exception& e){printf("FAILED %s\n",e.what());return 1;}
