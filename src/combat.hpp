#pragma once
namespace BW {
bool project(V p,float& x,float& y){return call(SCREEN_POS,p,&x,&y);}
struct CombatState {
    enum Phase {Idle,Close,Pair,Rise,Slam} phase;
    bool enabled,pinned;
    int target,victim;
    Action action;
    Timer deadline,hit,combo;
    float scale;
    char dict[128],ours[128],theirs[128];
    int acquire(){
        auto& c=cfg.Combat;
        int best=0;float score=1000;
        around(frame.pos,c.LockRange,1,[&](int e,V d,int){
            if(!living(e)||(c.LockOnlyHostile&&!call(IS_PED_IN_COMBAT,e,frame.hero)))return;
            V aim=(where(e)-frame.cam).normal();
            float dot=aim.dot(frame.dir);
            if(dot<cosine(c.LockCone*rad*.5f)||!call(HAS_ENTITY_CLEAR_LOS_TO_ENTITY,frame.hero,e,17))return;
            float x=0,y=0;
            if(!project(where(e),x,y))return;
            float dx=x-frame.rx,dy=y-frame.ry;
            float cost=dx*dx+dy*dy;
            if(cost>cfg.Reticle.LockRadius*cfg.Reticle.LockRadius&&!input.mouse)return;
            cost+=d.length()*.0001f;
            if(cost<score){score=cost;best=e;}
        });
        return best;
    }
    void cancel(){
        if(phase==Close&&exists(frame.hero))move(frame.hero,{});
        if(pinned)detach(victim);
        if(phase==Rise||phase==Slam){
            if(exists(frame.hero)){call(SET_ENTITY_HAS_GRAVITY,frame.hero,1);move(frame.hero,{});}
        }
        if(phase==Pair){
            if(exists(frame.hero))call(STOP_ANIM_TASK,frame.hero,dict,ours,-5.f);
            if(exists(victim))call(STOP_ANIM_TASK,victim,dict,theirs,-5.f);
        }
        phase=Idle;pinned=false;victim=0;
    }
    void pair(Text list){
        int n=1;
        for(Text q=list;*q;q++)if(*q==',')++n;
        for(int i=int(now%n);i>0;i--)list=strchr(list,',')+1;
        while(*list==' ')++list;
        list=token(list,dict,128);list=token(list,ours,128);token(list,theirs,128);
    }
    void strike(){
        auto& c=cfg.Combat;
        int e=victim;V forward=(where(e)-frame.pos).normal();
        bool upper=action==UppercutLaunch,take=action==Takedown;
        cancel();
        scale=combo.busy()?clamp(scale+c.ComboForceStep,1,c.ComboForceMax):1;
        combo.set(c.ComboWindowMs);
        call(APPLY_DAMAGE_TO_PED,e,upper?c.UppercutDamage:take?c.TakedownDamage:c.HitDamage,0);
        if(upper)shove(e,up*c.UppercutForce);
        else if(take){if(c.TakedownLaunch)shove(e,forward*c.TakedownLaunchForce+up*8);}
        else shove(e,(forward*cfg.Strength.PunchForce+up*cfg.Strength.PunchLift)*scale);
        sound("super_punch");
    }
    bool tick(){
        auto& c=cfg.Combat;auto& p=cfg.Piledrive;auto& cd=cfg.Cooldowns;
        if(input.tap[CombatMode]){enabled=!enabled;target=0;cancel();}
        if(!enabled)return false;
        if(target&&(!living(target)||(where(target)-frame.pos).length()>c.LockRange*1.4f))target=0;
        if(phase!=Idle&&(!living(victim)||call(IS_PED_IN_ANY_VEHICLE,victim,0)||input.tap[LockTarget]||(phase==Close&&!target))){cancel();return false;}
        if(phase==Idle){
            if(c.LockOn&&input.tap[LockTarget])target=target?0:acquire();
            if(c.LockOn&&!target&&input.mouse)target=acquire();
            if(input.attack){
                int e=trace(frame.eye,frame.eye+frame.dir*4).object;
                if(vehicle(e)){move(e,frame.dir*cfg.Strength.VehiclePunchForce+up*cfg.Strength.PunchLift);return false;}
                if(!target&&person(e))target=e;
            }
            if(!target||carry.id||call(IS_PED_IN_ANY_VEHICLE,target,0))return false;
            if(input.tap[Piledrive]&&ready(Piledrive,cd.PiledriveMs))action=Piledrive;
            else if(input.tap[Takedown]&&ready(Takedown,cd.TakedownMs))action=Takedown;
            else if((input.tap[UppercutLaunch]||(input.attack&&input.down[UppercutLaunch]))&&ready(UppercutLaunch,cd.UppercutMs))action=UppercutLaunch;
            else if(input.attack)action=LockTarget;
            else return false;
            victim=target;phase=Close;deadline.set(c.ApproachTimeoutMs);
            bool rear=vector(GET_ENTITY_FORWARD_VECTOR,victim).dot(where(victim)-frame.pos)>0;
            pair(action==UppercutLaunch?c.UppercutPair:action==Takedown?(rear?c.TakedownsRear:c.TakedownsFront):c.HitMoves);
            flight.stop();
        }
        if(phase==Close){
            if(!deadline.busy()){cancel();return false;}
            V d=where(victim)-frame.pos;
            bool punch=action==LockTarget;
            float reach=action==Piledrive?p.GrabRange:action==Takedown?c.TakedownRange:c.ApproachRange;
            float threshold=punch?c.LungeStopDist:clamp(c.ApproachStopDist,.5f,reach);
            if(d.length()>threshold){
                move(frame.hero,d.normal()*clamp((d.length()-.5f)/dt,0,punch?c.LungeSpeed:c.ApproachSpeed));
                return true;
            }
            move(frame.hero,{});
            if(action==Piledrive){
                attach(victim,{0,.7f,0});pinned=true;phase=Rise;deadline.set(p.LiftMs);
                call(SET_ENTITY_HAS_GRAVITY,frame.hero,0);
            }else if(punch&&!c.PairedHits){strike();return false;}
            else if(loaded(dict)){
                call(SET_ENTITY_HEADING,frame.hero,real(GET_HEADING_FROM_VECTOR_2D,d.x,d.y));
                attach(victim,{0,.85f,c.TakedownZOffset});pinned=true;
                animate(frame.hero,dict,ours,c.HitMoveMs,0);animate(victim,dict,theirs,c.HitMoveMs,0);
                phase=Pair;hit.set(c.HitImpactMs);
            }
        }
        if(phase==Pair&&!hit.busy())strike();
        if(phase==Rise){
            move(frame.hero,up*p.LiftSpeed);
            if(!deadline.busy()){phase=Slam;deadline.set(4000);}
        }
        if(phase==Slam){
            move(frame.hero,up*(-p.SlamSpeed));
            if(frame.height<1.65f||!deadline.busy()){
                int v=victim;cancel();
                if(frame.height<1.65f){
                    wave(frame.pos,p.ImpactRadius,p.ImpactForce,20,-1,1);
                    call(APPLY_DAMAGE_TO_PED,v,p.Damage,0);sound("piledrive_slam");
                }
            }
        }
        return phase!=Idle;
    }
} combat;
}
