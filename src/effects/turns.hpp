#pragma once
namespace BW::Fx {
void turns(V axis,float speed){
    float side=flight.camera.sideHold.busy()?flight.camera.side:input.x;
    if(fabs(side)<.15f)return;
    V p=frame.pos-frame.right*(side*.42f);
    V last=p;
    for(int i=1;i<=16;i++){
        float t=i/16.f;
        V swirl=radial(axis,side*10*t+(now%1000)*.006283185f);
        V next=p-axis*(t*clamp(speed*.045f,1,9))+swirl*(.42f*t)-frame.right*(side*t*t);
        line(last,next,205,235,255,int(130*(1-t)));last=next;
    }
}
}
