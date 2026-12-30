#include "column.hpp"
#include <numeric>

// This untrusted search only proposes levels. The original audit verifies
// every storage inequality, including for records missed by the search.
Levels propose(Atlas& on,const Levels& outer){
    vector<size_t> todo(on.tiles.size());
    iota(todo.begin(),todo.end(),0);
    Levels k(faces.size(),.04);
    auto bound=[](Face p,Two z,bool upper){
        return p.x*((p.x>=0)==upper?z[0].hi:z[0].lo)
              +p.y*((p.y>=0)==upper?z[1].hi:z[1].lo);
    };
    for(int it=0;it<200;it++){
        size_t n=0; auto old=k;
        for(auto j:todo){
            auto& r=on.tiles[j];
            bool skip=false;
            for(size_t i=0;i<faces.size();i++)
                if(bound(faces[i],r.z,false)>k[i]+.05000000001){skip=true;break;}
            if(skip){todo[n++]=j;continue;}
            for(size_t i=0;i<faces.size();i++){
                auto p=faces[i];
                if(bound(p,r.f,true)>=-.00500000001)
                    k[i]=max(k[i],bound(p,r.z,true)+.00001);
                if(k[i]>outer[i]){
                    printf("proposal pass %d face %zu target %.8g from tile %.5f %.5f\n",it,i,k[i],r.t->v[0].mid(),r.t->v[1].mid());
                    throw runtime_error("exceeded search domain");
                }
            }
        }
        todo.resize(n);
        if(k==old){
            printf("proposed in %d passes, axes %.10g %.10g %.10g %.10g\n",it+1,k[0],k[1],k[2],k[3]);
            return k;
        }
    }
    throw runtime_error("level search");
}
