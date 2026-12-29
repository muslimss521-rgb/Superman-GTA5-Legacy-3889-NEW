#pragma once
namespace BW::Fx {
void softLanding(){
    if(!events.soft)return;
    Surface s=below(frame.pos,3);
    if(s.valid)dust(s,.32f);
}
}
