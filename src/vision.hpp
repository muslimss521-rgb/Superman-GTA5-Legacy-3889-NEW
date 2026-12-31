#pragma once
namespace BW {
void line(V a,V b,int r,int g,int blue,int alpha=255){call(DRAW_LINE,a,b,r,g,blue,alpha);}
void halo(V p,float size,int r,int g,int b,int a){
    if(size>0)call(DRAW_MARKER,28,p,V{},V{},V{size,size,size},r,g,b,a,0,0,2,0,0,0,0);
}
void boom(V p,int type){if(type>=0)call(ADD_EXPLOSION,p,type,1.f,1,0,0.f,0);}
struct Status {
    int id,model; Timer ice,emp,ash,detonation;
    bool permanent,engine; int alpha;
    bool driveable,siren;float heat;
    void release(bool clear){
        if(!exists(id)||call(GET_ENTITY_MODEL,id)!=model){id=0;return;}
        if(ice.running&&(clear||!living(id)||(!permanent&&!ice.busy()))){
            call(FREEZE_ENTITY_POSITION,id,0);ice={};permanent=false;
        }
        if(emp.running&&(clear||!emp.busy())){
            call(SET_VEHICLE_LIGHTS,id,0);
            if(driveable)call(SET_VEHICLE_UNDRIVEABLE,id,0);
            if(siren)call(SET_VEHICLE_SIREN,id,1);
            if(engine&&living(id))call(SET_VEHICLE_ENGINE_ON,id,1,1,1);
            emp={};
        }
        if(ash.running&&(clear||!ash.busy())){call(SET_ENTITY_ALPHA,id,alpha,0);ash={};}
        if(clear){heat=0;detonation={};}
        if(!ice.running&&!emp.running&&!ash.running&&!detonation.busy()&&heat<=0)id=0;
    }
} effects[256];
Status* status(int id){
    Status* empty=nullptr;
    for(auto& s:effects){
        if(s.id==id)return &s;
        if(!s.id)empty=&s;
    }
    if(empty)*empty={id,call(GET_ENTITY_MODEL,id),{},{},{},{},false,false,0,false,false,0};
    return empty;
}
void freeze(int id,bool permanent,bool limb,V point){
    if(!id||id==frame.hero||!living(id))return;
    if(auto s=status(id)){
        if(limb&&person(id)){
            int joints[]={18905,57005,14201,52301,31086};
            float nearest=.32f;V original=point;
            for(int j:joints){
                if(call(GET_PED_BONE_INDEX,id,j)<0)continue;
                V p=vector(GET_PED_BONE_COORDS,id,j,0.f,0.f,0.f);
                float d=(p-original).length();if(d<nearest){nearest=d;point=p;}
            }
            halo(point,.16f,170,235,255,140);
        }
        s->heat=0;
        if(!s->ice.running)call(FREEZE_ENTITY_POSITION,id,1);
        s->ice.set(cfg.FreezeBreath.FreezeDurationMs);
        s->permanent|=permanent;
        if(cfg.FreezeBreath.ExtinguishFires)call(STOP_ENTITY_FIRE,id);
    }
}
void emp(int id,int duration){
    if(auto s=status(id)){
        if(!s->emp.running){
            s->engine=call(GET_IS_VEHICLE_ENGINE_RUNNING,id);
            s->driveable=call(IS_VEHICLE_DRIVEABLE,id,0);
            s->siren=call(IS_VEHICLE_SIREN_ON,id);
        }
        s->emp.set(duration);call(SET_VEHICLE_ENGINE_ON,id,0,1,1);call(SET_VEHICLE_LIGHTS,id,1);
    }
}
struct Mesh {
    int entity,model;
    void reset(){if(exists(entity))call(DELETE_OBJECT,&entity);entity=model=0;}
    void place(Text name,V p,V dir,float length,float width){
        if(!*name){if(entity)reset();return;}
        int hash=call(GET_HASH_KEY,name);
        if(hash!=model){reset();model=hash;}
        if(!call(IS_MODEL_IN_CDIMAGE,hash))return;
        if(!call(HAS_MODEL_LOADED,hash)){call(REQUEST_MODEL,hash);return;}
        if(!exists(entity)){
            entity=call(CREATE_OBJECT_NO_OFFSET,hash,p,0,0,0);
            if(!entity)return;
            call(SET_ENTITY_COLLISION,entity,0,0);
            call(SET_MODEL_AS_NO_LONGER_NEEDED,hash);
        }
        call(SET_ENTITY_MATRIX,entity,dir*length,frame.right*width,frame.vertical*width,p);
    }
};
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
V head(int id){return vector(GET_PED_BONE_COORDS,id,31086,0.f,0.f,0.f);}
}
#include "effects/lasers.hpp"
#include "effects/particles.hpp"
namespace BW {
struct BeamHeat {
    float ms;
    bool held;
    Timer rest;
    bool allow(bool down,float seconds){
        auto& profile=cfg.Overheat;
        if(settings.unlimited||!profile.Enabled||profile.LaserMaxMs<=0){ms=0;rest={};return held=down;}
        if(rest.busy())return held=false;
        if(rest.running){rest={};ms=0;}
        ms=clamp(ms+seconds*(down?1000.f:-1600.f),0,float(profile.LaserMaxMs));
        if(ms>=profile.LaserMaxMs){
            rest.set(profile.LaserCooldownMs);
            return held=false;
        }
        return held=down;
    }
};
struct Vision {
    int index,loadedWeapon;
    Time started;
    unsigned seed;
    BeamHeat heat;
    Timer shot;bool rightShot;
    Timer pulse,flash,ignition,blast,visual,parts,arc,discharge,douse,smoke,scorch,sparks;
    Mesh mesh[3];
    Fx::RedEyes eyes;
    Fx::BeamContact flare;
    Fx::PowerLoop haze;
    Timer afterglow;
    V hotPoint;
    Timer vapor;
    int firstTarget;
    void clearEmitter(){
        haze.stop();flare.stop();
    }
    Contact impact;
    bool active;
    float seconds;
    int fires[24],used;
    int random(int n){
        seed=seed*1664525u+1013904223u;
        return int((seed>>8)%unsigned(n));
    }
    void clearFires(){while(used)call(REMOVE_SCRIPT_FIRE,fires[--used]);}
    void stop(){
        clearEmitter();eyes.restore();firstTarget=0;fraction=0;
        if(active){
            for(auto& m:mesh)m.reset();
            post(cfg.laser[index].PostFx,false);audio(2);animations.clearUpper(Layer::Eyes);
        }
        active=false;
    }
    void select(){
        int next=index;
        if(input.tap[LaserCycle])next=(index+1)%5;
        for(int i=0;i<5;i++)if(input.tap[Laser1+i])next=i;
        if(next!=index){afterglow={};stop();index=next;flash={};if(cfg.laser[index].Mode==2)clearFires();}
    }
    Contact aim(int lock){
        V origin=head(frame.hero);
        float range=float(cfg.laser[index].Range);
        V end=frame.cam+frame.dir*range;
        if(lock!=frame.hero&&living(lock)&&(head(lock)-frame.cam).length()<=range)end=head(lock);
        Contact target=trace(frame.cam,end);
        V delta=target.point-origin;
        if(delta.length()>range)target={origin+delta.normal()*range,0,false};
        Contact nearHit=trace(origin,target.point);
        if(nearHit.hit)return nearHit;
        if(!target.hit)target.point=origin+(target.point-origin).normal()*range;
        return target;
    }
    V eyeAxis(V dir){
        int h=frame.hero;
        if(call(GET_PED_BONE_INDEX,h,25260)>=0&&call(GET_PED_BONE_INDEX,h,27474)>=0){
            V separation=vector(GET_PED_BONE_COORDS,h,27474,0.f,0.f,0.f)
                        -vector(GET_PED_BONE_COORDS,h,25260,0.f,0.f,0.f);
            if(separation.length()>.01f&&separation.length()<.25f)return separation.normal();
        }
        V axis=cross(dir,up).normal();
        return axis.length()>.01f?axis:frame.right;
    }
    void fireBeamBullet(V a,V b,const Beam& l){
        if(!*l.Weapon||(l.Mode!=1&&shot.busy()))return;
        int hash=call(GET_HASH_KEY,l.Weapon);
        if(!hash)return;
        if(hash!=loadedWeapon){call(REQUEST_WEAPON_ASSET,hash,31,0);loadedWeapon=hash;}
        if(!call(HAS_WEAPON_ASSET_LOADED,hash))return;
        if(l.Mode!=1){
            Time period=Time(settings.interval);
            if(!shot.running||now-shot.end>=period)shot.set(settings.interval);
            else shot.end+=period;
            rightShot=!rightShot;
        }
        call(SHOOT_IGNORE_ENTITY,a,b,l.BulletDamage>0?l.BulletDamage:-1,1,hash,
             frame.hero,!settings.hidden,settings.hidden,1000.f,frame.hero,0);
    }
    // Integrate one pulse period per bolt, regardless of render frame length.
    float damageTime(const Beam& l)const{
        return l.Mode==1?clamp(l.PulseMs,50,60000)*.001f:seconds;
    }
    int lastEntity,lastProfile;
    float fraction;
    void directDamage(int e,const Beam& l){
        if(!e||l.PedDamagePerSecond<=0)return;
        bool ped=person(e);
        if(!ped&&(!call(IS_ENTITY_AN_OBJECT,e)||call(IS_ENTITY_A_MISSION_ENTITY,e)))return;
        if(lastEntity!=e||lastProfile!=index)fraction=0;
        lastEntity=e;lastProfile=index;
        float gain=index==3?clamp(cfg.Effects.BlastMultiplier,0,5):1.f;
        float budget=clamp(gain*l.PedDamagePerSecond*damageTime(l)+fraction,0,100000);
        int amount=int(budget);
        fraction=budget-amount;
        if(!amount)return;
        if(ped)call(APPLY_DAMAGE_TO_PED,e,amount,1);
        else{
            int health=call(GET_ENTITY_HEALTH,e);
            if(health>0)call(SET_ENTITY_HEALTH,e,health>amount?health-amount:0,0);
        }
    }
    void damageCar(int id,V p,const Beam& l){
        if(!living(id))return;
        Status* state=l.VehicleExplode&&l.DamageMode==0&&!l.StructuralOnly?status(id):nullptr;
        if(state&&state->detonation.busy()){state->detonation.set(10000);return;}
        float loss=clamp(l.VehicleDamagePerSecond*l.VehicleDamageMult,0,1000000)*damageTime(l);
        if(loss<=0)return;
        bool thermal=is(l.Effect,"melt")&&l.DamageMode==0;
        float body=real(GET_VEHICLE_BODY_HEALTH,id);
        V local=vector(GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS,id,p);
        if(l.VehicleDeform)
            call(SET_VEHICLE_DAMAGE,id,local,loss*(thermal?1.6f:l.StructuralOnly?.9f:.5f),thermal?65.f:l.StructuralOnly?160.f:120.f,1);
        if(l.DamageMode==1)return;
        float hp=real(GET_VEHICLE_ENGINE_HEALTH,id);
        float remaining=body>loss?body-loss:0.f;
        if(body>0)call(SET_VEHICLE_BODY_HEALTH,id,remaining);
        if(l.StructuralOnly){
            if(parts.every(421)){
                call(SMASH_VEHICLE_WINDOW,id,random(8));
                call(SET_VEHICLE_TYRE_BURST,id,random(6),1,1000.f);
                if(!random(3))call(SET_VEHICLE_DOOR_BROKEN,id,random(6),0);
                call(SET_VEHICLE_UNDRIVEABLE,id,1);call(SET_VEHICLE_ENGINE_ON,id,0,1,1);
            }
        }else{
            // Do not ignite the engine early or repair a previously damaged one.
            float floor=thermal?0.f:-4000.f;
            if(hp>floor)call(SET_VEHICLE_ENGINE_HEALTH,id,clamp(hp-loss,floor,hp));
            if(index!=0&&(l.StartFires||is(l.Effect,"incinerate"))&&!call(IS_ENTITY_ON_FIRE,id))call(START_ENTITY_FIRE,id);
            if(l.VehicleExplode&&(remaining<=0||(!thermal&&hp<=loss))&&living(id)){
                // Debounce even if the game reports the wreck as alive for a few frames.
                if(state)state->detonation.set(10000);
                call(EXPLODE_VEHICLE,id,1,0);
            }
        }
    }
    void melt(int e,V p,const Beam& l){
        if(!person(e)&&!vehicle(e))return;
        auto s=status(e);if(!s||s->ash.running)return;
        s->heat+=seconds*1000;
        float t=clamp(s->heat/(l.MeltTimeMs>0?l.MeltTimeMs:1500),0,1);
        if(index!=0)halo(p,l.EmberScale*(.6f+.8f*t),255,int(170-140*t),20,220);
        if(index!=0&&scorch.every(351))spark("core","exp_grd_bzgas_smoke",p,.3f);
        if(vehicle(e)){
            if(index!=0)Fx::hotMetal(p,t,sparks);
            return;
        }
        if(index!=0&&smoke.every(121))spark("core","exp_grd_bzgas_smoke",p,.45f);
        if(index!=0&&l.TargetFire&&l.IgniteAfterMs>=0&&s->heat>=l.IgniteAfterMs&&!call(IS_ENTITY_ON_FIRE,e))
            call(START_ENTITY_FIRE,e);
        if(t>.45f&&!call(IS_PED_RAGDOLL,e))call(SET_PED_TO_RAGDOLL,e,4000,4000,0,0,0,0);
        if(t<1||call(IS_ENTITY_A_MISSION_ENTITY,e)||call(IS_PED_A_PLAYER,e))return;
        if(!l.Disintegrate){call(APPLY_DAMAGE_TO_PED,e,1000,1);return;}
        s->alpha=call(GET_ENTITY_ALPHA,e);s->ash.set(12000);
        if(index!=0)spark("core","exp_grd_bzgas_smoke",p,1.1f);
        if(index!=0)spark("core","ent_sht_flame",p,.6f);
        call(SET_ENTITY_HEALTH,e,0,0);call(STOP_ENTITY_FIRE,e);
        int victim=e;
        call(DELETE_ENTITY,&victim);
        if(!exists(e))*s={};
        else call(SET_ENTITY_ALPHA,e,0,0);
    }
    void applyLaserEffect(const Beam& l,int e,V p){
        if(e&&vehicle(e))damageCar(e,p,l);
        if(is(l.Effect,"melt")&&e)melt(e,p,l);
        if(index!=0&&l.DamageMode!=1&&l.ExplosionType>=0&&is(l.Effect,"explosive")&&(l.Mode==1||blast.every(l.PulseMs>0?l.PulseMs:250)))
            call(ADD_OWNED_EXPLOSION,frame.hero,p,l.ExplosionType,1.f,1,0,.4f);
        if(index!=0&&is(l.Effect,"incinerate")&&e&&!call(IS_ENTITY_ON_FIRE,e))call(START_ENTITY_FIRE,e);
        if(is(l.Effect,"chain")&&arc.every(90)){
            int chosen[32],usedTargets=0;
            int left=int(clamp(l.ChainTargets,0,32));
            around(p,l.ChainRange,1,[&](int v,V delta,int){
                if(v==e||left<=0||!living(v))return;
                for(int i=0;i<usedTargets;++i)if(chosen[i]==v)return;
                chosen[usedTargets++]=v;--left;
                for(int i=0;i<3;i++){
                    V offset{(random(100)*.01f-.5f)*.25f,(random(100)*.01f-.5f)*.25f,.5f};
                    line(p,p+delta+offset,l.ColorR,l.ColorG,l.ColorB,220);
                }
                call(APPLY_DAMAGE_TO_PED,v,int(clamp(.5f*l.PedDamagePerSecond*.09f,1,100000)),1);
                call(SET_PED_TO_RAGDOLL,v,900,900,0,0,0,0);
            });
        }
        bool electrical=is(l.Effect,"emp");
        if(electrical||is(l.Effect,"disintegrate")){
            around(p,3.5f,1,[&](int v,V d,int){
                float scale=electrical?1.2f:1.5f;
                if(v!=e)call(APPLY_DAMAGE_TO_PED,v,int(clamp(l.PedDamagePerSecond*seconds*scale,1,100000)),1);
                call(SET_PED_TO_RAGDOLL,v,3000,3000,0,0,0,0);
                V velocity=d.normal()*(electrical?20.f:22.f);
                velocity.z=electrical?9.f:10.f;
                move(v,velocity);
            });
        }
        if(electrical&&l.EmpRadius>0&&discharge.every(601)){
            spark("core","bul_carmetal",p,.55f);
            call(PLAY_SOUND_FRONTEND,-1,"Zap","LOCAL_SNDS",1);
            around(p,l.EmpRadius,2,[&](int v,V d,int){
                if(!living(v))return;
                emp(v,l.EmpDurationMs);
                call(SET_VEHICLE_UNDRIVEABLE,v,1);call(SET_VEHICLE_INTERIORLIGHT,v,0);
                call(SET_VEHICLE_SIREN,v,0);

                V tip=p+d+up*.8f;
                line(p,tip,180,220,255,150);spark("core","bul_carmetal",tip,1);
            });
        }
    }
    void ice(const Beam& l,int id,V p){
        if(id&&person(id)&&l.FreezeLimbs){
            int bone=0;
            if(call(GET_PED_LAST_DAMAGE_BONE,id,&bone)&&call(GET_PED_BONE_INDEX,id,bone)>=0&&
               (vector(GET_PED_BONE_COORDS,id,bone,0.f,0.f,0.f)-p).length()<.24f){
                switch(bone){
                case 0x5c01:case 0xca72:case 0x9000:case 0xf9bb:case 0x3779:case 0xcc4d:
                    call(SET_PED_TO_RAGDOLL,id,4000,4000,0,0,0,0);break;
                case 0xdead:case 0x49d9:case 0xeeeb:case 0x6e5c:case 0xb1c5:case 0x9d4d:
                    call(SET_PED_DROPS_WEAPON,id);break;
                }
            }
        }
        if(id&&(person(id)||vehicle(id)))freeze(id,l.FreezePermanent,l.FreezeLimbs,p);
        around(p,l.Mode==2?1.5f:1.8f,1,[&](int v,V,int){
            if(v!=id)freeze(v,l.FreezePermanent,false,p);
        });
        if(cfg.FreezeBreath.ExtinguishFires&&douse.every(181))call(STOP_FIRE_IN_RANGE,p,4.f);
    }
    void contact(const Beam& l,V left,V right){
        V p=impact.point;
        int e=impact.object;
        if(!exists(e)||e==frame.hero)e=0;

        if(index!=0&&index!=2&&visual.every(91)){
            if(l.Mode==2)call(SET_PARTICLE_FX_NON_LOOPED_COLOUR,cfg.FreezeBreath.TintR,cfg.FreezeBreath.TintG,cfg.FreezeBreath.TintB,0);
            spark(l.PtfxAsset,l.PtfxName,p,is(l.Effect,"melt")?clamp(l.PtfxScale,0,.6f):l.PtfxScale);
        }
        if(l.Mode==2){ice(l,e,p);return;}
        if(l.DamageMode==1){
            fireBeamBullet(l.Mode!=1&&rightShot?right:left,p,l);
        }else{
            if(index!=0&&l.ExplosionType>=0&&!is(l.Effect,"explosive")&&
               (l.Mode==1||blast.every(int(clamp(l.ExplosionIntervalMs,30,60000))+1)))
                call(ADD_OWNED_EXPLOSION,frame.hero,p,l.ExplosionType,l.Mode==1?1.f:.6f,1,0,l.Mode==1?.3f:0.f);
            // The first hit belongs to one continuous contact, not each render frame.
            if(e&&person(e)&&index!=4&&e!=firstTarget){
                auto& fx=cfg.Effects;
                int bonus=index==0?fx.HeatFirstHit:index==1?fx.SliceDamage:
                          index==3?fx.BlastFirstHit:0;
                if(bonus>0)call(APPLY_DAMAGE_TO_PED,e,int(clamp(bonus,0,10000)),1);
                if(index==1){
                    Fx::powerFx("laser_hit_haze",p,.55f);
                    call(SET_PED_TO_RAGDOLL,e,1000,1200,0,0,0,0);
                    sound("laser_cut");
                }
            }
            firstTarget=e;
            directDamage(e,l);
            if(index==2&&e&&person(e)&&!living(e)&&!call(IS_PED_A_PLAYER,e)&&
               !call(IS_ENTITY_A_MISSION_ENTITY,e)){
                auto s=status(e);
                if(s&&!s->ash.running){
                    s->alpha=call(GET_ENTITY_ALPHA,e);s->ash.set(12000);
                    Fx::powerFx("solar_exp",p,.38f);
                    call(SET_ENTITY_ALPHA,e,0,0);
                }
            }
        }
        if(is(l.Effect,"freeze"))ice(l,e,p);
        else applyLaserEffect(l,e,p);
        if(index!=0&&l.StartFires&&l.FireIntervalMs>0&&ignition.every(l.FireIntervalMs)){
            if(used==24)clearFires();
            int id=call(START_SCRIPT_FIRE,p,4,0);
            if(id>=0)fires[used++]=id;
        }
        if(l.Knockback>0&&exists(e)&&person(e)){
            V push=(p-head(frame.hero)).normal()*l.Knockback;
            push.z=clamp(push.z,3,10000);
            call(SET_PED_TO_RAGDOLL,e,1200,1200,0,0,0,0);move(e,push);
        }
    }
    void tick(bool down,int lock,bool inFlight){
        select();
        seconds=real(GET_FRAME_TIME);
        if(seconds<=0)seconds=dt;
        bool allowed=heat.allow(down,seconds);
        int heating=allowed&&is(cfg.laser[index].Effect,"melt")?impact.object:0;
        for(auto& s:effects)if(s.id&&s.id!=heating&&s.heat>0)
            s.heat=clamp(s.heat-seconds*1400,0,1000000);
        if(!allowed){
            bool cooling=!down&&index==0&&cfg.Effects.Lasers;
            if(active&&cooling&&impact.hit){hotPoint=impact.point;afterglow.set(140);}
            if(cooling&&afterglow.busy()){
                float fade=float(afterglow.end-now)/140.f;
                call(DRAW_LIGHT_WITH_RANGE,hotPoint+up*.06f,255,90,25,1.3f,fade*2.f);
            }
            stop();
            if(!down&&cfg.laser[index].Mode==1&&flash.busy()&&!*cfg.laser[index].BeamModel)
                Fx::drawBeam(mesh[0],impact.hit,head(frame.hero),impact.point,cfg.laser[index],int((flash.end-now)*255/90),index==0);
            return;
        }
        auto& l=cfg.laser[index];
        afterglow={};
        bool bolt=l.Mode==1;
        if(!active){
            if(!shot.busy())shot={};
            if(!pulse.busy())pulse={};
            Text sounds[]={"heat_vision","plasma_arc","solar_flare","pulse_cannon","cryo_beam"};
            post(l.PostFx,true);
            if(!bolt)audio(2,sounds[index],cfg.Sound.BeamVolume);
            active=true;started=now;
        }
        eyes.render();
        for(int control=24;control<=25;control++)call(DISABLE_CONTROL_ACTION,0,control,1);
        call(DISABLE_CONTROL_ACTION,0,45,1);
        if(inFlight)animations.clearUpper(Layer::Eyes);
        else animations.spec(Layer::Eyes,cfg.Animations.HeatVision);
        bool fire=!bolt||!pulse.busy();
        if(fire){
            impact=aim(lock);
            if(bolt){
                Time period=Time(clamp(l.PulseMs,50,60000));
                if(!pulse.running||now-pulse.end>=period)pulse.set(int(period));
                else pulse.end+=period;
                flash.set(90);sound("pulse_cannon");shake(l.CameraShake*.5f);
            }
        }else if(!flash.busy()){
            clearEmitter();firstTarget=0;
            for(auto& m:mesh)if(m.entity)m.reset();
            return;
        }
        V eye=head(frame.hero),dir=(impact.point-eye).normal();
        // Do not steer the camera from the animated head position or a bouncing impact.
        if(!inFlight&&frame.dir.x*frame.dir.x+frame.dir.y*frame.dir.y>.001f)
            call(SET_ENTITY_HEADING,frame.hero,real(GET_HEADING_FROM_VECTOR_2D,frame.dir.x,frame.dir.y));
        V center=eye+dir*l.EyeForward+up*.03f;
        V right=eyeAxis(dir);
        V offset=right*(l.EyeSeparation*.5f);
        V left=center-offset,rightEye=center+offset;
        if(call(GET_PED_BONE_INDEX,frame.hero,25260)>=0&&call(GET_PED_BONE_INDEX,frame.hero,27474)>=0){
            V a=vector(GET_PED_BONE_COORDS,frame.hero,25260,0.f,0.f,0.f);
            V b=vector(GET_PED_BONE_COORDS,frame.hero,27474,0.f,0.f,0.f);
            if((a-b).length()>.01f&&(a-b).length()<.2f&&(a-eye).length()<.3f){
                left=a+dir*.012f;rightEye=b+dir*.012f;
            }
        }
        float gain=clamp((now-started)/140.f,0,1);
        int opacity=int(255*gain*(.9f+random(100)*.001f));
        for(int i=0;i<2;++i){
            V a=i?rightEye:left;
            float length=(impact.point-a).length();
            V b=impact.point;
            if(!bolt&&!l.Converge)b=a+dir*length;
            else if(!bolt&&l.ConvergeDistance>.03f){
                V focus=impact.point+dir*l.ConvergeDistance;
                b=a+(focus-a).normal()*length;
            }
            // Only the endpoint-bounded renderer draws the two rays.
            Fx::drawBeam(mesh[i],impact.hit,a,b,l,opacity,index==0);
        }
        if(!bolt&&l.CameraShake>0&&!call(IS_GAMEPLAY_CAM_SHAKING))shake(l.CameraShake);
        if(index!=0&&impact.hit)halo(impact.point,l.Spread,l.ColorR,l.ColorG,l.ColorB,opacity*120/255);
        if(index!=0&&impact.hit)call(DRAW_LIGHT_WITH_RANGE,impact.point+up*.15f,l.ColorR,l.ColorG,l.ColorB,7.f,gain*3);
        if(impact.hit){
            if(index==0&&cfg.Effects.Lasers)call(DRAW_LIGHT_WITH_RANGE,impact.point-dir*.08f,255,85,20,1.3f,gain*2.f);
            bool custom=cfg.Effects.Lasers&&index!=4&&haze.follow("laser_hit_haze",impact.point,dir,.42f);
            if(custom&&vapor.every(175))Fx::powerFx("eyes_smoke",center,.12f);
            if(!custom&&(index==0||index==2)&&cfg.Effects.Lasers){
                float scale=l.PtfxScale>0?clamp(l.PtfxScale,.02f,2.f):(index==0?.30f:.22f);
                flare.update(index,impact.object,impact.point-dir*.035f,scale);
            }else flare.stop();
            if(index!=0)mesh[2].place(l.BlastModel,impact.point,dir,1,1);
            if(fire)contact(l,left,rightEye);
        }else{firstTarget=0;haze.stop();flare.stop();if(mesh[2].entity)mesh[2].reset();}
    }
} vision;
}
