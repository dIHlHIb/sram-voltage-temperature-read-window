// Counter-test for the stronger (and unnecessary) cold-start-box interpretation.
#include "column.hpp"
int main(){
    require(Tcell.lo==27&&Tcell.hi==27,"temperature");
    // At V=1, no offsets, both lines within 3 mV, WL=0.
    B x=sym(up(.00025));
    Law c(1000,0);
    auto y=c.row(1,x,x,Row{});
    require(y.ok,"row");
    auto t=accessBox({span(997,1003),0,x});
    B q=y.q+t.qs;
    cout<<hexfloat<<"Q_L "<<q.lo<<" "<<q.hi<<" width "<<(B(q.hi)-q.lo).hi<<endl;
    require((B(q.hi)-q.lo).hi<mv(10).lo,"wide");
}
