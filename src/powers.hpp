#pragma once
namespace BW {
struct Powers {
    Heat breath;
    Timer puffs,blast,action,spin;
    int mode;
    Fx::PowerLoop wind;
    Timer tornadoHit;
    void scatter(){
        auto& t=cfg.Tornado;
        around(frame.pos,t.Radius,7,[&](int id,V d,int type){
            if(!call(HAS_ENTITY_CLEAR_LOS_TO_ENTITY,frame.hero,id,17))return;
            shove(id,d.normal()*(1.2f*t.Force)+up*t.Lift);
            if(!type&&!call(IS_PED_A_PLAYER,id))
                call(APPLY_DAMAGE_TO_PED,id,int(clamp(cfg.Effects.TornadoReleaseDamage,0,10000)),0);
        });
    }
    Action queued;
    void change(int next){
        if(next==mode)return;
        if(mode){wind.stop();animations.clearUpper(Layer::Power);audio(3);}
        if(next){
            Text names[]={"","freeze_breath","super_breath","tornado_spin"};
            audio(3,names[next],cfg.Sound.EffectVolume);
        }
        mode=next;
    }
    void burst(){
        auto& f=cfg.SolarFlare;
        around(frame.pos,f.Radius,3,[&](int e,V d,int type){
            if(type==0){
                shove(e,d.normal()*f.PedForce);
                call(APPLY_DAMAGE_TO_PED,e,f.PedDamage,0);
                if(f.KillPeds)call(SET_ENTITY_HEALTH,e,0,0);
            }else{
                emp(e,f.EmpDurationMs);
                call(SET_VEHICLE_ENGINE_HEALTH,e,real(GET_VEHICLE_ENGINE_HEALTH,e)-f.VehicleDamage);
                if(f.DestroyVehicles)call(EXPLODE_VEHICLE,e,1,0);
            }
            if(f.Ignite)call(START_ENTITY_FIRE,e);
        });
        Fx::powerFx("solar_exp",frame.pos,1.f);
        boom(frame.pos,f.ExplosionType);shake(f.CameraShake);sound("solar_flare_emp");
    }
    void tick(bool free){
        auto& cd=cfg.Cooldowns;
        if(input.tap[SolarFlare]&&free&&ready(SolarFlare,cd.SolarFlareMs))burst();
        if(free&&queued==Actions){
            if(input.tap[ThunderClap]&&ready(ThunderClap,cd.ThunderClapMs))queued=ThunderClap;
            else if(input.tap[GroundPound]&&ready(GroundPound,cd.GroundPoundMs))queued=GroundPound;
            if(queued!=Actions){
                Text spec=queued==GroundPound?cfg.Animations.GroundPound:cfg.Animations.ThunderClap;
                animations.spec(Layer::Power,spec,950);action.set(clip(spec).impact);
            }
        }
        if(queued!=Actions&&!action.busy()){
            if(queued==ThunderClap){
                Fx::powerFx("thunderclap_dust",frame.pos,1);
                Fx::powerFx("shockwave_sphere",frame.pos,1);
                auto& t=cfg.ThunderClap;wave(frame.pos,t.Radius,t.Force,t.Lift,-1,.7f);sound("thunder_clap");
            }else if(Fx::events.contact.kind==Fx::Landing::None){
                auto& l=cfg.Landing;
                auto& hit=Fx::events.punch;
                hit=Fx::punchContact();
                if(hit.valid){
                    wave(hit.at,l.ShockRadius*1.35f,l.ShockForce*2,l.ShockLift,hit.water?-1:l.ShockExplosionType,
                         l.ShockCameraShake,cfg.Effects.GroundStrikeDamage);
                    if(!hit.water)sound("ground_pound");
                }
            }
            queued=Actions;
        }
        int next=input.down[TornadoSpin]?3:input.down[FreezeBreath]?1:input.down[SuperBreath]?2:0;
        if(!breath.allow(free&&next!=0,cfg.Overheat.BreathMaxMs,cfg.Overheat.BreathCooldownMs))next=0;
        if(mode==3&&free&&input.released[TornadoSpin])scatter();
        change(next);
        if(!mode)return;
        if(mode==3){
            auto& t=cfg.Tornado;
            animations.spec(Layer::Power,cfg.Animations.Tornado);
            if(!flight.ownsBody())call(SET_ENTITY_HEADING,frame.hero,real(GET_ENTITY_HEADING,frame.hero)+t.SpinRate*dt*60);
            wind.follow("windfx",frame.pos,up,1.3f);
            if(!spin.every(60))return;
            bool hit=tornadoHit.every(500);
            around(frame.pos,t.Radius,7,[&](int v,V d,int type){
                if(hit&&!type&&!call(IS_PED_A_PLAYER,v))
                    call(APPLY_DAMAGE_TO_PED,v,int(clamp(cfg.Effects.TornadoDamage,0,10000)),0);
                V tangent={-d.y,d.x,0};shove(v,tangent.normal()*t.Force+up*t.Lift-d*.8f);
            });
            return;
        }
        animations.spec(Layer::Power,cfg.Animations.Breath);
        auto& f=cfg.FreezeBreath;auto& g=cfg.SuperBreath;
        float range=mode==1?f.Range:g.Range;
        float angle=(mode==1?f.ConeAngle:g.ConeAngle)*rad*.5f;
        V origin=frame.eye+frame.dir*.3f;
        wind.follow(mode==1?"windfreezefx":"windfx",origin,frame.dir,.8f);
        if(mode==1){
            auto stream=[&](int i,int n){
                float a=i*6.283185f/clamp(n,1,128)+now*.002f;
                return frame.dir*cosine(angle)+(frame.right*sine(a)+frame.vertical*cosine(a))*sine(angle);
            };
            if(f.DrawCone)for(int i=0;i<f.ConeDensity&&i<64;i++)
                line(origin,origin+stream(i,f.ConeDensity)*range,f.ColorR,f.ColorG,f.ColorB,f.ConeAlpha);
            if(puffs.every(f.SmokeIntervalMs)){
                for(int i=0;i<f.SmokePuffs&&i<24;i++){
                    call(SET_PARTICLE_FX_NON_LOOPED_COLOUR,f.TintR,f.TintG,f.TintB,0);
                    spark(f.PtfxAsset,f.PtfxName,origin+stream(i,f.SmokePuffs)*(range*(i+1)/f.SmokePuffs),f.PuffScale);
                }
                if(f.ExtinguishFires)call(STOP_FIRE_IN_RANGE,origin+frame.dir*(range*.5f),range*.5f);
            }
        }
        if(blast.every(65))around(origin,range,7,[&](int e,V d,int kind){
            if(d.normal().dot(frame.dir)<cosine(angle)||!call(HAS_ENTITY_CLEAR_LOS_TO_ENTITY,frame.hero,e,17))return;
            if(mode==1){
                auto s=status(e);
                if(!kind&&s&&!s->ice.running&&!call(IS_PED_A_PLAYER,e))
                    call(APPLY_DAMAGE_TO_PED,e,int(clamp(cfg.Effects.FreezeDamage,0,10000)),0);
                freeze(e,false,false,origin+d);
            }else{
                float force=kind==1?g.VehicleForce:g.PedForce;
                if(!kind&&!call(IS_PED_A_PLAYER,e)){
                    int hp=call(GET_ENTITY_HEALTH,e);
                    if(hp<300)force*=.35f;
                    if(hp>136)call(APPLY_DAMAGE_TO_PED,e,hp<300?1:2,0);
                }
                shove(e,frame.dir*force+up*4);
            }
        });
    }
} powers;
void deflect(V p){
    auto& d=cfg.Deflection;
    if(d.BulletSparks)spark(d.SparkAsset,d.SparkName,p,d.SparkScale);
    sound("bullet_deflect");
}
struct Round {bool active,frozen;V p,speed;Timer life;};
struct Perception {
    bool xray,hearing;
    int camera;
    float zoom;
    Timer scan,snipe,deflection;
    Round rounds[112];int cursor;
    void timeMode(bool on){
        if(slow==on)return;
        slow=on;post(cfg.BulletTime.PostFx,on);
        if(on)sound("bullet_time");
        else{
            call(SET_TIME_SCALE,1.f);
            for(auto& q:rounds){
                if(q.active&&q.frozen)spark("core","bul_glass",q.p,.35f);
                q={};
            }
        }
    }
    void bullets(){
        auto& t=cfg.BulletTime;
        if(cfg.Deflection.BulletSparks&&!slow&&call(HAS_ENTITY_BEEN_DAMAGED_BY_ANY_PED,frame.hero)&&deflection.every(130)){
            deflect(frame.pos+up*.4f);call(CLEAR_ENTITY_LAST_DAMAGE_ENTITY,frame.hero);
        }
        if(input.tap[BulletTime]){
            if(slow){timeMode(false);if(cfg.Cooldowns.Enabled)cooldown[BulletTime].set(cfg.Cooldowns.BulletTimeMs);}
            else if(!cfg.Cooldowns.Enabled||!cooldown[BulletTime].busy())timeMode(true);
        }
        if(!slow)return;
        call(SET_TIME_SCALE,clamp(t.TimeScale,.05f,1));
        if(t.PlayerMovesNormally)call(SET_PED_MOVE_RATE_OVERRIDE,frame.hero,rate());
        if(!t.ShowBullets)return;
        if(scan.every(70))around(frame.pos,t.TrackRadius,1,[&](int e,V,int){
            if(!call(IS_PED_SHOOTING,e))return;
            V p=vector(GET_PED_BONE_COORDS,e,57005,0.f,.22f,0.f);
            auto& q=rounds[cursor++%112];cursor%=112;
            q={true,false,p,(frame.pos+up*.35f-p).normal()*t.BulletSpeed,{}};
            q.life.set(7500);
        });
        for(auto& q:rounds)if(q.active){
            V relative=q.p-frame.eye;
            if(!q.life.busy()){q.active=false;continue;}
            if(input.down[FreezeBreath])q.frozen=true;
            if(input.down[SuperBreath]){q.frozen=false;q.speed=relative.normal()*t.BlowAwaySpeed;}
            if(input.down[HeatVision]&&relative.length()<t.LaserSnipeRange&&relative.normal().dot(frame.dir)>.96f&&
               snipe.every(int(1000/clamp(t.LaserSnipePerSecond,1,100)))){
                line(frame.eye,q.p,255,40,20);deflect(q.p);q.active=false;continue;
            }
            V step=q.frozen?V{}:q.speed*dt;
            V toHero=frame.pos+up*.35f-q.p;
            float fraction=clamp(step.dot(toHero)/clamp(step.dot(step),.0001f,10000),0,1);
            if(t.DeflectOnContact&&(toHero-step*fraction).length()<t.DeflectRadius){
                deflect(q.p+step*fraction);q.active=false;continue;
            }
            q.p=q.p+step;
            line(q.p,q.p-q.speed.normal()*t.TrailLength,t.TrailR,t.TrailG,t.TrailB,145);
            halo(q.p,t.BulletSize,q.frozen?80:255,q.frozen?205:180,q.frozen?255:50,240);
        }
    }
    void close(){
        if(camera){
            call(RENDER_SCRIPT_CAMS,0,0,0,1,0,0);call(DESTROY_CAM,camera,0);camera=0;
        }
    }
    void reset(){
        close();timeMode(false);
        if(xray)post(cfg.XRay.PostFx,false);
        if(hearing)call(SET_RADAR_ZOOM,1000);
        xray=hearing=false;
    }
    void sight(){
        if(input.tap[XRayVision]){xray=!xray;sound(xray?"xvision_start":"xvision_end");post(cfg.XRay.PostFx,xray);}
        if(input.tap[SuperHearing]){
            hearing=!hearing;call(SET_RADAR_ZOOM,hearing?cfg.SuperHearing.RadarZoom:1000);
        }
        auto& t=cfg.Telescope;
        if(input.down[Telescope]){
            if(!camera){
                camera=call(CREATE_CAM,"DEFAULT_SCRIPTED_CAMERA",1);
                zoom=t.StartFov;
                if(camera)call(RENDER_SCRIPT_CAMS,1,0,0,1,0,0);
            }
            if(camera){
                zoom=clamp(zoom-dt*t.ZoomSpeed,t.MinFov,t.StartFov);
                call(SET_CAM_COORD,camera,frame.cam);call(SET_CAM_ROT,camera,frame.rotation,2);call(SET_CAM_FOV,camera,zoom);
            }
        }else close();
    }
} senses;
}
