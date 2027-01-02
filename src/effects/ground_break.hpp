#pragma once
#include "events.hpp"
namespace BW::Fx {
// The four drawables share a pivot and a mesh. Stream them once per activation.
// Only local, non-colliding scenery is created. Never touch the map's collision.
struct GroundBreaks {
    enum Model {Asphalt,Stone,Earth,Sand,Count};
    static constexpr Text names[Count]={
        "nibsuper_ground_break_asphalt","nibsuper_ground_break1",
        "nibsuper_ground_break_terrain","nibsuper_ground_break_sand"
    };
    static Model material(const Surface& s){
        if(!s.valid||s.water||!s.material||!fixedSupport(s.object)||s.normal.z<cfg.Landing.MinGroundNormal)return Count;
        if(s.match("tarmac")||s.match("tarmac_painted")||s.match("tarmac_pothole"))return Asphalt;
        if(s.match("sand_loose")||s.match("sand_compact")||s.match("sand_wet")||
           s.match("sand_track")||s.match("sand_dry_deep"))return Sand;
        if(s.match("grass")||s.match("grass_short")||s.match("grass_long")||s.match("dirt_track")||
           s.match("soil")||s.match("mud_soft")||s.match("mud_hard")||s.match("mud_pothole")||
           s.match("mud_deep")||s.match("gravel_small")||s.match("gravel_large")||
           s.match("clay_hard")||s.match("clay_soft")||s.match("marsh"))return Earth;
        if(s.match("rock")||s.match("rock_mossy")||s.match("stone")||s.match("cobblestone")||
           s.match("concrete")||s.match("concrete_pothole")||s.match("concrete_pavement")||
           s.match("paving_slab")||s.match("brick")||s.match("sandstone_solid"))return Stone;
        return Count;
    }
    struct Mark {
        int model,id;
        V anchor,normal;
        Time start,life;
        bool owned()const{return exists(id)&&call(GET_ENTITY_MODEL,id)==model;}
        void clear(){
            if(owned())call(DELETE_OBJECT,&id);
            *this={};
        }
        void update(){
            if(!model)return;
            Time age=now-start;
            if(age>=life){clear();return;}
            if(id&&!owned()){*this={};return;}
            if(!id){
                // No late pops after the burst, and no wait on the script thread.
                if(age>600||age>life/2){*this={};return;}
                if(!call(HAS_MODEL_LOADED,model))return;
                id=call(CREATE_OBJECT_NO_OFFSET,model,anchor,0,0,0);
                if(!id){logLine("Ground break creation failed");*this={};return;}
                call(SET_ENTITY_COLLISION,id,0,0);
                call(FREEZE_ENTITY_POSITION,id,1);
                // Shortest rotation from the mesh's +Z axis to the support normal.
                float inv=1.f/float(sqrt(2.f*(1.f+normal.z)));
                call(SET_ENTITY_QUATERNION,id,-normal.y*inv,normal.x*inv,0.f,(1.f+normal.z)*inv);
            }
            Time fade=life<2400?life/3:800;
            if(life-age<=fade){
                float t=1.f-float(life-age)/float(fade);
                float blend=t*t*(3-2*t);
                // GTA quantizes entity alpha. Sink the mesh continuously as it fades.
                call(SET_ENTITY_ALPHA,id,int(255*(1-blend)),0);
                call(SET_ENTITY_COORDS_NO_OFFSET,id,anchor-normal*(.69f*blend),0,0,0);
            }
        }
    } marks[4];
    bool raisedAt(V hit)const{
        for(const auto& m:marks)if(m.id&&(m.anchor-hit).length()<1.25f)return true;
        return false;
    }
    // Standard game surface damage survives the short-lived raised mesh.
    // Keep ownership per handle so cleanup never erases a neighbouring decal.
    static constexpr Word addDecal=0xB302244A1839BDADULL,removeDecal=0xED3F346429CCD659ULL,
                          decalAlive=0xC694D74949CAFD0CULL;
    struct RoadMark {
        int id;
        V anchor;
        Time start,life;
        void clear(){
            if(id&&call(decalAlive,id))call(removeDecal,id);
            *this={};
        }
    } road[12];
    static bool pavement(const Surface& s,Model type){
        return type==Asphalt||(type==Stone&&(s.match("concrete")||s.match("concrete_pothole")||
               s.match("concrete_pavement")||s.match("paving_slab")));
    }
    void stamp(const Surface& s,Model type,float power){
        Time ms=Time(clamp(cfg.Effects.RoadDecalMs,0,60000));
        if(!ms||!pavement(s,type))return;
        RoadMark* slot=&road[0];
        for(auto& d:road){
            if(d.id&&(s.at-d.anchor).length()<1.25f){slot=&d;break;}
            if(!d.id||(slot->id&&now-d.start>now-slot->start))slot=&d;
        }
        V n=s.normal.normal();
        V side=cross({0,1,0},n).normal();
        if(now&256)side=cross(n,side);
        int pattern=power<.35f?4310:((now&512)?5000:5001);
        float size=2.2f+clamp(power,0,1)*2.8f;
        slot->clear();
        int id=call(addDecal,pattern,s.at+n*.015f,n*(-1),side,size,size,
                    .24f,.22f,.20f,.93f,float(ms)*.001f,0,0,0);
        if(id<=0){if(cfg.Effects.DebugFx)logLine("Road decal rejected");return;}
        *slot={id,s.at,now,ms};
    }
    int hashes[Count],available;
    bool checked;
    void prepare(){
        if(checked||cfg.Effects.CrackMs<=0)return;
        checked=true;
        for(int i=0;i<Count;i++){
            int hash=call(GET_HASH_KEY,names[i]);
            if(!hash||!call(IS_MODEL_IN_CDIMAGE,hash))continue;
            hashes[i]=hash;
            ++available;
            call(REQUEST_MODEL,hash);
        }
        char msg[72];
        sprintf(msg,"Ground break models registered %d/%d",available,int(Count));
        logLine(msg,available==Count?"OK":"Built-in paving available");
    }
    // A wide, rigid prop would float over the edge of a roof or a cliff.
    static bool supported(const Surface& s){
        V side=cross({0,1,0},s.normal).normal();
        V along=cross(s.normal,side);
        for(int i=0;i<4;i++){
            V edge=s.at+(i<2?side:along)*(i%2?1.55f:-1.55f);
            Surface floor=solidBelow(edge+up*.35f,.7f);
            if(!floor.valid||!fixedSupport(floor.object)||floor.normal.dot(s.normal)<.85f||
               fabs(floor.at.z-edge.z)>.22f)return false;
            float z=0;
            if(call(waterHeight,edge+up*.35f,&z)&&z>floor.at.z+.025f)return false;
        }
        return true;
    }
    void place(const Surface& s,Model type){
        Time duration=Time(clamp(cfg.Effects.CrackMs,0,15000));
        if(!duration||type==Count||!hashes[type]||!supported(s))return;
        Mark* slot=&marks[0];
        for(auto& m:marks){
            if(m.model&&(s.at-m.anchor).length()<1.25f){slot=&m;break;}
            if(!m.model||(slot->model&&now-m.start>now-slot->start))slot=&m;
        }
        slot->clear();
        *slot={hashes[type],0,s.at-s.normal*.045f,s.normal,now,duration};
        if(cfg.Effects.DebugFx)logLine("Ground break",names[type]);
    }
    void update(){
        for(auto& m:marks)m.update();
        for(auto& d:road)if(d.id){
            Time age=now-d.start;
            if(age>=d.life)d.clear();
            else if(age>100&&!call(decalAlive,d.id))d={};
        }
    }
    void reset(){
        for(auto& d:road)d.clear();
        for(auto& m:marks)m.clear();
        for(int h:hashes)if(h)call(SET_MODEL_AS_NO_LONGER_NEEDED,h);
        *this={};
    }
};
}
