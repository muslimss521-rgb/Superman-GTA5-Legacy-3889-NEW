#pragma once
namespace BW::Fx {
constexpr Word loopPedBone=0xF28DA9F38CD1787CULL,loopColour=0x7F8F65877F88783BULL;
constexpr Word loopAt=0xE184F4F0DC5910E7ULL,loopBone=0xC6EB449E33977F0BULL,
    loopOffsets=0xF7DDEBEC43483C43ULL,loopScale=0xB44250AAA456492DULL,
    loopStop=0x8F75998877616996ULL,loopAlive=0x74AFEF0D2E1E409BULL,
    loopAlpha=0x726845132380142EULL;
constexpr Text pack="blackwhitefx";
constexpr Word unloadPack=0x5F61EBBE1A00F96DULL;
constexpr Text vapor="blackwhite_fx",burial="scr_reburials";
struct Loop {
    int id;
    void stop(){
        if(id)call(loopStop,id,0);
        id=0;
    }
};
// Shared dictionary, one handle for each continuous source.
bool powerFx(Text name,V p,float scale){
    return cfg.Effects.PowerParticles&&call(HAS_NAMED_PTFX_ASSET_LOADED,pack)&&spark(pack,name,p,scale);
}
struct PowerLoop {
    Loop effect;
    Timer retry;
    void stop(){effect.stop();retry={};}
    bool follow(Text name,V p,V dir,float scale){
        if(!cfg.Effects.PowerParticles||!call(HAS_NAMED_PTFX_ASSET_LOADED,pack)){stop();return false;}
        V angles={float(asin(clamp(dir.z,-1,1)))/rad,0,float(atan2(-dir.x,dir.y))/rad};
        if(effect.id&&!call(loopAlive,effect.id))effect.id=0;
        if(!effect.id&&retry.every(300)){
            call(SELECT_PARTICLE,pack);
            effect.id=call(loopAt,name,p,angles,scale,0,0,0,0);
        }
        if(effect.id)call(loopOffsets,effect.id,p,angles);
        return effect.id!=0;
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
