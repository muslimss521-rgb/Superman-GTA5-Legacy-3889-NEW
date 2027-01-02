#pragma once
namespace BW::Impact {
constexpr Word isInAir=0x886E37EC497200B6ULL;
bool installed();
bool hard(float speed);
}
namespace BW::Fx {
constexpr Word materialResult=0x65287525D951F6BEULL,waterHeight=0x8EE6B53CE13A9794ULL;
struct Surface {
    V at,normal;
    unsigned material;
    int object;
    bool valid,water;
    bool match(Text name)const{return material&&material==unsigned(call(GET_HASH_KEY,name));}
};
// Static road meshes can carry an object handle. Mobile props, actors and
// vehicles must never acquire a terrain mark fixed in world coordinates.
inline bool fixedSupport(int object){
    constexpr Word isStatic=0x1218E6886D3D8327ULL;
    return !object||object==-1||(exists(object)&&call(IS_ENTITY_AN_OBJECT,object)&&call(isStatic,object));
}
// Always read the synchronous ticket once. Only the visual pass considers water.
Surface solidBelow(V pos,float range,bool material=true){
    int ticket=call(PROBE,pos,pos-up*range,19,frame.hero,7),hit=0,object=0;
    alignas(8) Slots p{},n{};unsigned mat=0;
    int status=material?call(materialResult,ticket,&hit,&p,&n,&mat,&object):
                        call(_GET_RAYCAST_RESULT,ticket,&hit,&p,&n,&object);
    if(status!=2||!hit||
       n.z<cfg.Landing.MinGroundNormal||p.z>pos.z||pos.z-p.z>range+.001f)return {};
    return {p.xyz(),n.xyz().normal(),mat,object,true,false};
}
Surface punchContact();
enum class Landing {None,Soft,Normal,Hard};
struct ContactEvent {
    Landing kind;
    Surface support;
    float speed;
    V incoming;
};
struct Events {
    bool launch,running,repeatSonic;
    V along;
    ContactEvent contact;
    Surface punch;
} events;
}
