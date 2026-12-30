#pragma once
namespace BW::Fx {
constexpr Word loopAt=0xE184F4F0DC5910E7ULL,loopOn=0x1AE42C1660FD6517ULL,
    loopOffsets=0xF7DDEBEC43483C43ULL,loopColour=0x7F8F65877F88783BULL,
    loopStop=0x8F75998877616996ULL,loopAlive=0x74AFEF0D2E1E409BULL,
    loopAlpha=0x726845132380142EULL;
constexpr Text pyro="veh_sm_pyro",burial="scr_reburials";
struct Loop {
    int id;
    void stop(){
        if(id)call(loopStop,id,0);
        id=0;
    }
};
struct BeamContact {
    Loop effect;
    Timer retry,burst;
    V previous;
    int object;
    void stop(){effect.stop();*this={};}
    void update(int mode,int target,V p,float scale){
        Text name=mode==0?"proj_flare_trail":"proj_flare_fuse";
        if(effect.id&&(target!=object||(p-previous).length()>3.f))stop();
        previous=p;object=target;
        if(effect.id&&!call(loopAlive,effect.id))effect.id=0;
        if(effect.id){
            call(loopOffsets,effect.id,p,V{});
            return;
        }
        if(!call(HAS_NAMED_PTFX_ASSET_LOADED,"core"))return;
        if(retry.every(450)){
            call(SELECT_PARTICLE,"core");
            effect.id=call(loopAt,name,p,V{},scale,0,0,0,0);
        }
        // Some builds only allow a one-shot emitter for a given rule.
        if(!effect.id&&burst.every(100))spark("core",name,p,scale);
    }
};
}
