#pragma once
namespace BW {
void line(V a,V b,int r,int g,int blue,int alpha=255){call(DRAW_LINE,a,b,r,g,blue,alpha);}
void halo(V p,float size,int r,int g,int b,int a){
    if(size>0)call(DRAW_MARKER,28,p,V{},V{},V{size,size,size},r,g,b,a,0,0,2,0,0,0,0);
}
void boom(V p,int type){if(type>=0)call(ADD_EXPLOSION,p,type,1.f,1,0,0.f,0);}
struct Status {
    int id,model; Timer ice,emp,ash;
    bool permanent,engine; int alpha;
    void release(bool clear){
        if(!exists(id)||call(GET_ENTITY_MODEL,id)!=model){id=0;return;}
        if(ice.running&&(clear||!living(id)||(!permanent&&!ice.busy()))){
            call(FREEZE_ENTITY_POSITION,id,0);ice={};permanent=false;
        }
        if(emp.running&&(clear||!emp.busy())){
            call(SET_VEHICLE_LIGHTS,id,0);
            if(engine&&living(id))call(SET_VEHICLE_ENGINE_ON,id,1,1,1);
            emp={};
        }
        if(ash.running&&(clear||!ash.busy())){call(SET_ENTITY_ALPHA,id,alpha,0);ash={};}
        if(!ice.running&&!emp.running&&!ash.running)id=0;
    }
} effects[256];
Status* status(int id){
    Status* empty=nullptr;
    for(auto& s:effects){
        if(s.id==id)return &s;
        if(!s.id)empty=&s;
    }
    if(empty)*empty={id,call(GET_ENTITY_MODEL,id),{},{},{},false,false,0};
    return empty;
}
void freeze(int id,bool permanent,bool limb,V point){
    if(!id||id==frame.hero||!living(id))return;
    if(auto s=status(id)){
        if(limb&&person(id)){
            int joints[]={18905,57005,14201,52301,31086};
            float nearest=1000;
            for(int j:joints){
                V p=vector(GET_PED_BONE_COORDS,id,j,0.f,0.f,0.f);
                float d=(p-point).length();if(d<nearest){nearest=d;point=p;}
            }
            halo(point,.16f,170,235,255,140);
        }
        if(!s->ice.running)call(FREEZE_ENTITY_POSITION,id,1);
        s->ice.set(cfg.FreezeBreath.FreezeDurationMs);
        s->permanent|=permanent;
        if(cfg.FreezeBreath.ExtinguishFires)call(STOP_ENTITY_FIRE,id);
    }
}
void emp(int id,int duration){
    if(auto s=status(id)){
        if(!s->emp.running)s->engine=call(GET_IS_VEHICLE_ENGINE_RUNNING,id);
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
struct Vision {
    int index,subject,part;
    Time since;
    float fraction;
    Heat heat;
    Timer pulse,flash,ignition,blast,visual,parts,arc,force;
    Mesh mesh[3];
    Contact impact;
    bool active;
    void stop(){
        if(active){
            for(auto& m:mesh)m.reset();
            post(cfg.laser[index].PostFx,false);audio(2);hands.stop();
        }
        active=false;subject=0;fraction=0;
        pulse=flash=ignition=blast=visual=parts=arc=force={};
    }
    void select(){
        int next=index;
        if(input.tap[LaserCycle])next=(index+1)%5;
        for(int i=0;i<5;i++)if(input.tap[Laser1+i])next=i;
        if(next!=index){stop();index=next;}
    }
    void drawBeam(int side,V a,V b,const Beam& l){
        V d=b-a;float len=d.length();
        mesh[side].place(l.BeamModel,a,d.normal(),len/clamp(l.BeamLength,.1f,1000),1);
        int rings=int(clamp(l.Layers,1,12)),spokes=int(clamp(l.Spokes,3,20));
        for(int i=0;i<spokes;i++){
            float phase=i*6.2831853f/spokes;
            V axis=frame.right*cosine(phase)+frame.vertical*sine(phase);
            for(int j=0;j<rings;j++){
                V r=axis*(j?l.Spread*j/rings:l.CoreWidth);
                if(j)line(a+r,b+r,l.ColorR,l.ColorG,l.ColorB,230-150*j/rings);
                else line(a+r,b+r,255,250,245);
            }
        }
        if(l.Glow){
            float step=clamp(l.GlowStep,.05f,50);
            for(int i=1;i<=128&&i*step<len;++i)
                halo(a+d.normal()*(i*step),l.GlowScale,l.ColorR,l.ColorG,l.ColorB,l.GlowAlpha);
        }
        halo(a,l.MuzzleGlowScale,255,255,255,120);
    }
    void weapon(V a,V b,const Beam& l){
        if(!l.DamageMode||!*l.Weapon)return;
        int w=call(GET_HASH_KEY,l.Weapon);
        if(!call(HAS_WEAPON_ASSET_LOADED,w)){call(REQUEST_WEAPON_ASSET,w,31,0);return;}
        int dmg=l.BulletDamage>0?l.BulletDamage:int(real(GET_WEAPON_DAMAGE,w,0));
        call(SHOOT_SINGLE_BULLET_BETWEEN_COORDS,a,b+(b-a).normal()*.2f,dmg,1,w,frame.hero,0,1,-1.f);
    }
    void affect(const Beam& l){
        int e=impact.object;V p=impact.point;
        if(!impact.hit){subject=0;fraction=0;return;}
        if(e!=subject){subject=e;since=now;part=0;parts={};fraction=0;force={};}
        bool valid=e&&e!=frame.hero&&exists(e);
        if(visual.every(95)){spark(l.PtfxAsset,l.PtfxName,p,l.PtfxScale);shake(l.CameraShake*.3f);}
        if(l.Mode==2||is(l.Effect,"freeze")){
            if(valid)freeze(e,l.FreezePermanent,l.FreezeLimbs,p);
            return;
        }
        if(l.ExplosionType>=0&&blast.every(l.ExplosionIntervalMs))boom(p,l.ExplosionType);
        if(l.StartFires&&ignition.every(l.FireIntervalMs))call(START_SCRIPT_FIRE,p,5,0);
        float damage=clamp(l.PedDamagePerSecond,0,1000000)*dt+fraction;
        int amount=int(damage);fraction=damage-amount;
        if(is(l.Effect,"chain")){
            int left=l.ChainTargets;
            around(p,l.ChainRange,1,[&](int v,V delta,int){
                if(v==e||left<=0||!living(v))return;
                --left;V elbow=p+delta*.46f+up*.4f;
                line(p,elbow,100,195,255);line(elbow,p+delta,200,255,255);
                if(amount)call(APPLY_DAMAGE_TO_PED,v,amount,0);
            });
        }
        if(l.EmpRadius>0&&arc.every(200))
            around(p,l.EmpRadius,2,[&](int v,V,int){emp(v,l.EmpDurationMs);});
        if(is(l.Effect,"incinerate"))around(p,3,3,[](int v,V,int){call(START_ENTITY_FIRE,v);});
        if(!valid)return;
        if(l.Knockback>0&&force.every(180))shove(e,frame.dir*l.Knockback);
        if(vehicle(e)){
            float loss=l.VehicleDamagePerSecond*l.VehicleDamageMult*dt;
            if(l.VehicleDeform&&loss>0)
                call(SET_VEHICLE_DAMAGE,e,vector(GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS,e,p),loss,.65f,1);
            if(l.StructuralOnly&&parts.every(140)){
                int k=part++%6;call(SMASH_VEHICLE_WINDOW,e,k);call(SET_VEHICLE_TYRE_BURST,e,k,1,900.f);
                if(part>2)call(SET_VEHICLE_DOOR_BROKEN,e,k,0);
            }
            if(!l.StructuralOnly&&loss>0){
                float old=real(GET_VEHICLE_ENGINE_HEALTH,e);
                if(old>0){
                    call(SET_VEHICLE_ENGINE_HEALTH,e,clamp(old-loss,0,old));
                    if(l.VehicleExplode&&loss>=old)call(EXPLODE_VEHICLE,e,1,0);
                }
            }
        }else if(person(e)){
            if(!l.DamageMode&&amount)call(APPLY_DAMAGE_TO_PED,e,amount,0);
            if(is(l.Effect,"disintegrate")||is(l.Effect,"emp")){
                call(APPLY_DAMAGE_TO_PED,e,200,0);shove(e,frame.dir*18+up*4);
            }
            if(is(l.Effect,"melt")){
                int age=int(now-since);halo(p,l.EmberScale,255,105,24,90);
                if(l.TargetFire&&age>=l.IgniteAfterMs&&!call(IS_ENTITY_ON_FIRE,e))call(START_ENTITY_FIRE,e);
                if(l.Disintegrate&&age>=l.MeltTimeMs&&!call(IS_ENTITY_A_MISSION_ENTITY,e)){
                    auto s=status(e);
                    if(s&&!s->ash.running){
                        s->alpha=call(GET_ENTITY_ALPHA,e);s->ash.set(12000);
                        call(SET_ENTITY_HEALTH,e,0,0);call(STOP_ENTITY_FIRE,e);call(SET_ENTITY_ALPHA,e,0,0);
                        spark("core","ent_dst_wood_splinter",p,.55f);
                    }
                }
            }
        }
    }
    void tick(bool down){
        select();
        if(!heat.allow(down,cfg.Overheat.LaserMaxMs,cfg.Overheat.LaserCooldownMs)){stop();return;}
        auto& l=cfg.laser[index];
        if(!active){
            Text sounds[]={"heat_vision","plasma_arc","solar_flare_emp","pulse_cannon","cryo_beam"};
            post(l.PostFx,true);audio(2,sounds[index],cfg.Sound.BeamVolume);active=true;
        }
        hands.spec(cfg.Animations.HeatVision);
        bool fire=l.Mode!=1||!pulse.busy();
        if(l.Mode==1&&fire){
            Time period=Time(clamp(l.PulseMs,40,60000));
            if(!pulse.running||now-pulse.end>=period)pulse.set(int(period));
            else pulse.end+=period;
        }
        V origin=frame.eye+frame.dir*l.EyeForward;
        if(fire){
            auto initial=trace(frame.cam,frame.cam+frame.dir*l.Range);
            auto sight=trace(origin,initial.point+(initial.point-origin).normal()*.02f);
            impact=sight.hit?sight:initial;flash.set(92);
            weapon(origin,impact.point,l);affect(l);
        }else if(!flash.busy()){for(auto& m:mesh)if(m.entity)m.reset();return;}
        V delta=impact.point-origin;
        float spread=l.Converge?(l.ConvergeDistance>0?clamp(1-delta.length()/l.ConvergeDistance,0,1):0):1;
        for(int i=0;i<2;++i){
            V offset=frame.right*((i?1:-1)*l.EyeSeparation*.5f);
            drawBeam(i,origin+offset,impact.point+offset*spread,l);
        }
        if(impact.hit){
            halo(impact.point,l.ImpactGlowScale,l.ColorR,l.ColorG,l.ColorB,160);
            call(DRAW_LIGHT_WITH_RANGE,impact.point,l.ColorR,l.ColorG,l.ColorB,l.BeamRadius*4,2.f);
            mesh[2].place(l.BlastModel,impact.point,delta.normal(),1,1);
        }else if(mesh[2].entity)mesh[2].reset();
    }
} vision;
}
