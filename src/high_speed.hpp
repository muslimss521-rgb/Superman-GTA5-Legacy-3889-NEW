#pragma once
namespace BW {
// Compare two samples: total travel for the HUD, and travel after the last
// correction for detecting a physics limit. Never accumulate missed distance.
struct HighSpeedMotion {
    V before,after,command;
    float limitedTime;
    bool ground,tracking;
    Time stamp;

    static bool clearPath(V axis,float reach,bool run){
        V side=cross(axis,fabs(axis.z)>.95f?frame.right:up).normal();
        V vertical=cross(side,axis).normal();
        V offsets[]={V{},side*.32f,side*(-.32f),vertical*.65f,vertical*(-.65f)};
        for(V offset:offsets){
            V from=frame.pos+offset;
            int id=call(PROBE,from,from+axis*reach,31,frame.hero,7),hit=0,entity=0;
            alignas(8) Slots p{},n{};
            if(!id||call(_GET_RAYCAST_RESULT,id,&hit,&p,&n,&entity)!=2||hit)return false;
        }
        if(run){
            // Do not skip steps or ledges. Leave uneven terrain to GTA.
            for(float d=0;;d=clamp(d+2.f,0,reach)){
                V point=frame.pos+axis*d;
                auto floor=Fx::solidBelow(point+up*.25f,1.8f);
                if(!floor.valid||floor.object||fabs(point.z-floor.at.z-frame.height)>.24f)return false;
                if(d>=reach)break;
            }
        }
        return true;
    }
    void advance(V requested,bool run){
        float seconds=real(GET_FRAME_TIME);
        if(seconds<=0)seconds=dt;
        float speed=requested.length();
        if(!cfg.Flight.SpeedAssist||slow||seconds>.04f||seconds<.001f||dt>.05f||
           speed<155||speed>(run?1000.f:3001.f)||(!run&&!animations.main.playing)){
            *this={};return;
        }
        V pos=frame.pos,axis=requested.normal();
        bool continuous=tracking&&ground==run&&now-stamp<=60;
        float extra=0;
        if(continuous){
            V physical=(pos-after)*(1.f/seconds);
            V total=(pos-before)*(1.f/seconds);
            float nativeSpeed=frame.actual.length();
            float forward=physical.dot(command.normal());
            bool aligned=axis.dot(command.normal())>.97f;
            bool capped=forward>80&&forward<command.length()*.94f&&
                physical.length()<forward*1.04f&&fabs(nativeSpeed-forward)<forward*.18f&&
                frame.actual.dot(axis)>.93f*nativeSpeed;
            if(total.length()<=command.length()*1.25f&&physical.length()>1){
                frame.actual=total;
                frame.speedKmh=total.length()*3.6f;
            }
            if(aligned&&capped&&(run||!call(HAS_ENTITY_COLLIDED_WITH_ANYTHING,frame.hero))){
                limitedTime+=seconds;
                if(limitedTime>=.065f){
                    float gain=clamp((limitedTime-.065f)*8,0,1);
                    extra=clamp((speed-nativeSpeed)*seconds*gain,0,run?16.f:120.f);
                }
            }else limitedTime=0;
        }else limitedTime=0;
        before=after=pos;command=requested;stamp=now;ground=run;tracking=true;
        if(extra<.01f)return;
        if(!clearPath(axis,speed*seconds+.95f,run)){limitedTime=0;return;}
        V target=pos+axis*extra;
        // keepTasks, keepIK, doWarp. Preserve the active clip and contacts.
        call(SET_ENTITY_COORDS_NO_OFFSET,frame.hero,target,1,1,0);
        after=vector(GET_ENTITY_COORDS,frame.hero,0);
        frame.eye=frame.eye+(after-pos);
        frame.pos=after;
    }
};
}
