#pragma once
#include "events.hpp"
namespace BW::Fx {
constexpr Word drawPoly=0xAC26716048436851ULL;

void crackBurst(V point,float scale);
// Some map sections are returned as static object handles. Reject actual
// vehicles, actors and movable props, rather than all nonzero handles.
inline bool fixedSupport(int object){
    constexpr Word isStatic=0x1218E6886D3D8327ULL;
    return !object||object==-1||(exists(object)&&call(IS_ENTITY_AN_OBJECT,object)&&call(isStatic,object));
}

// A depth-tested mark in world space. Sample the floor once per
// joint, then reuse the vertices even when the camera or player moves.
struct LandingCracks {
    struct Branch {
        V tip,axis,edge;
        float stride,width;
        int left;
        bool fork;
    };
    struct Cut {V a,b,c,d;bool lip;};
    struct Mark {
        V centre,normal;
        Time start,life;
        unsigned seed;
        Branch arms[11];
        Cut cuts[47]; // seven main paths of five cuts and four forks of three
        int branches,count,stage;
        float particleSize,clearance,opacity;
        Timer visibility;
        bool occluded;
        float noise(){
            seed=1664525u*seed+1013904223u;
            return float(seed>>8)*(2.f/16777216.f)-1.f;
        }
        void begin(const Surface& s,Landing mode,float strength,Time duration){
            *this={};
            centre=s.at;normal=s.normal;start=now;life=duration;seed=now^0xc96a32u;
            bool hard=mode==Landing::Hard,soft=mode==Landing::Soft;
            int steps=hard?5:soft?3:4;
            int paths=hard?7:soft?4:5;
            // Extend beyond the landing pose so the cape and dust do not
            // hide the entire fracture from a low trailing camera.
            float radius=hard?2.75f+1.25f*strength:soft?1.32f:2.1f;
            float width=hard?.078f+.038f*strength:soft?.033f:.055f;
            // The rendered sand and turf can sit above the collision plane.
            bool loose=s.match("sand_loose")||s.match("sand_compact")||s.match("sand_dry_deep")||
                       s.match("sand_wet")||s.match("sand_track")||s.match("grass")||s.match("soil");
            clearance=loose?.042f:.013f;
            particleSize=hard?.83f+.35f*strength:soft?.38f:.64f;
            V x=cross({0,1,0},normal).normal(),y=cross(normal,x);
            float angle=noise()*3.141593f;
            for(int i=0;i<paths;++i){
                float a=angle+(i+.24f*noise())*(6.2831853f/paths);
                V axis=x*cosine(a)+y*sine(a);
                float w=width*(1+.18f*noise());
                arms[branches++]={centre,axis,cross(normal,axis)*w,
                    radius*(.9f+.18f*noise())/steps,w,steps,!soft&&i%2==0};
            }
        }
        void extend(Branch& arm){
            if(!arm.left||count>=47)return;
            V side=cross(normal,arm.axis);
            V step=(arm.axis*(.97f+.15f*noise())+side*(.42f*noise()))*arm.stride;
            V target=arm.tip+step;
            Surface floor=solidBelow(target+up*.22f,.44f);
            // A short probe can start inside a streamed road mesh. Retry
            // from above with a plain ray. The original contact already
            // supplies the material. Require a hit on the same local plane.
            if(!floor.valid)floor=solidBelow(target+up*1.1f,2.2f,false);
            float water=0;
            if(!floor.valid||!fixedSupport(floor.object)||floor.normal.dot(normal)<.88f||
               fabs(floor.at.z-target.z)>.105f||
               (call(waterHeight,target+up*.22f,&water)&&water>floor.at.z+.015f)){
                arm.left=0;return;
            }
            float w=arm.left==1?.0015f:arm.width*(.78f+.13f*noise());
            V edge=cross(floor.normal,step.normal()).normal()*w;
            V a=arm.tip+normal*clearance,b=floor.at+normal*clearance;
            cuts[count++]={a-arm.edge,a+arm.edge,b-edge,b+edge,arm.width>.024f&&noise()>.05f};
            arm.tip=floor.at;arm.edge=edge;arm.width=w;
            --arm.left;
            if(arm.fork&&arm.left==3&&branches<11){
                arm.fork=false;
                V axis=(arm.axis*.58f+side*(noise()<0?-.81f:.81f)).normal();
                float half=w*.53f;
                arms[branches++]={arm.tip,axis,cross(normal,axis)*half,arm.stride*.66f,half,3,false};
            }
        }
        void update(){
            opacity=0;
            if(!life)return;
            Time age=now-start;
            if(age>=life){life=0;return;}
            // Grow all arms together over a few frames. No repeated probes
            // once the paths have been laid out.
            if(stage<5&&age>=Time(stage*36)){
                int active=branches,first=count;
                for(int i=0;i<active;++i)extend(arms[i]);
                // Emit on new, verified tips only. Rotate the selected arm
                // as the fissure grows. Never emit again on an old segment.
                int added=count-first;
                if(!added&&!count&&!stage)crackBurst(centre+normal*.06f,particleSize);
                if(added&&age<260){
                    int jets=particleSize>.8f&&added>=2?2:1;
                    for(int i=0;i<jets;++i){
                        const auto& c=cuts[first+(stage*3+i*added/jets)%added];
                        crackBurst((c.c+c.d)*.5f+normal*.028f,particleSize);
                    }
                }
                ++stage;
            }
            float distance=(frame.cam-centre).length();
            if(distance>=35)return;
            float fade=clamp(float(life-age)/clamp(float(life)*.2f,1,1200),0,1);
            fade*=clamp((35-distance)*.125f,0,1);
            opacity=fade;
            auto face=[&](V a,V b,V c,int r,int g,int blue,int opacity){
                int alpha=int(opacity*fade);
                call(drawPoly,a,b,c,r,g,blue,alpha);
                call(drawPoly,a,c,b,r,g,blue,alpha);
            };
            for(int i=0;i<count;++i){
                const auto& c=cuts[i];
                face(c.a,c.b,c.c,17,14,12,242);
                face(c.b,c.d,c.c,17,14,12,242);
                if(c.lip&&distance<14)
                    face(c.b,c.b+(c.b-c.a)*.36f,c.d,187,172,147,120);
            }
        }
    } marks[3];
    void place(const Surface& s,Landing mode,float speed){
        Time duration=Time(clamp(cfg.Effects.LandingCrackMs,0,60000));
        if(!duration||!s.valid||s.water||!fixedSupport(s.object)||s.normal.z<cfg.Landing.MinGroundNormal)return;
        Mark* slot=&marks[0];
        for(auto& m:marks){
            if(m.life&&(m.centre-s.at).length()<.7f){slot=&m;break;}
            if(!m.life||(slot->life&&now-m.start>now-slot->start))slot=&m;
        }
        float strength=clamp(speed/clamp(cfg.Effects.LandingFullSpeed,1,10000),0,1);
        slot->begin(s,mode,strength,duration);
        if(cfg.Effects.DebugFx)logLine("Landing crack armed",mode==Landing::Hard?"hard":mode==Landing::Soft?"soft":"normal");
    }
    void update(){for(auto& mark:marks)mark.update();}
};
}
