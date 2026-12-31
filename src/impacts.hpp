#pragma once
namespace BW {
struct BodyImpacts {
    static constexpr Word applyForce=0xC5F68BE9613E2D18ULL;
    static constexpr Word touching=0x17FFC1B2BA35A494ULL;
    static constexpr int mask=1|2|4|8|16; // map and props also block hits
    struct ContactLock {int id;Timer release;};
    ContactLock locks[32];
    int next;

    bool firstContact(int id){
        // Keep the lock alive while touching, even when the target stops moving.
        int delay=int(clamp(cfg.Flight.ImpactCooldownMs,120,5000));
        for(auto& lock:locks)if(lock.id==id&&lock.release.busy()){
            lock.release.set(delay);return false;
        }
        auto& entry=locks[next];
        next=(next+1)%32;
        entry.id=id;entry.release.set(delay);
        return true;
    }
    void strike(int id,V point,V normal,V velocity){
        if(!id||id==frame.hero||id==carry.id||!exists(id))return;
        const auto& f=cfg.Flight;
        bool car=vehicle(id);
        bool prop=!car&&call(IS_ENTITY_AN_OBJECT,id);
        if(prop&&call(IS_ENTITY_A_MISSION_ENTITY,id))return;
        if(car||prop){
            if(!f.FlyThroughDamage)return;
        }else if(!f.KnockPedsInFlight||!person(id)||call(IS_PED_A_PLAYER,id)||
                 call(IS_PED_IN_ANY_VEHICLE,id,0)||!living(id))return;
        V prior=vector(GET_ENTITY_VELOCITY,id);
        V relative=velocity-prior;
        V inward=normal.normal()*-1.f;
        if(inward.length()<.5f)return;
        float closing=relative.dot(inward);
        float threshold=car?f.ImpactSpeed:f.FlightKnockMinSpeed;
        if(closing<.08f)return;
        threshold=clamp(threshold,1,500);
        float approach=velocity.dot(inward);
        if(approach<=0)return;
        if(closing<threshold||velocity.length()<8){
            if(!call(touching,frame.hero,id))return;
            // Small sustained pressure while walking. Scale by simulation time,
            // not the number of rays or frames. Do not dent or ragdoll here.
            float seconds=real(GET_FRAME_TIME);
            float response=car?5.7f:7.65f;
            float gain=1-float(exp(-double(clamp(seconds>0?seconds:dt,.001f,.1f))*response));
            float delta=clamp(closing,0,approach)*gain;
            call(applyForce,id,1,inward*delta,V{},0,0,1,1,0,0);
            return;
        }
        if(!firstContact(id))return;
        // Transfer mostly normal momentum with a small friction component.
        V tangent=relative-inward*closing;
        V direction=(inward+tangent.normal()*clamp(.15f*tangent.length()/closing,0,.25f)).normal();
        if(prop){
            call(applyForce,id,1,direction*clamp(closing*.75f,0,135),V{},0,0,1,1,0,0);
            return;
        }
        if(!car){
            auto& profile=cfg.SuperBoost;
            if(flight.air&&closing>=clamp(profile.FlightHitMinMps,1,3000)){
                bool direct=powered(flight.current)&&approach>=.95f*velocity.length();
                int damage=int(clamp(direct?profile.DirectHitDamage:profile.FlightHitDamage,0,10000));
                if(damage)call(APPLY_DAMAGE_TO_PED,id,damage,0);
            }
            float delta=clamp(.72f*closing/(1+closing*.004f),0,150);
            int ms=int(clamp(550+closing*12,650,2500));
            call(SET_PED_TO_RAGDOLL,id,ms,ms+250,0,0,0,0);
            move(id,prior+direction*delta+up*(.15f*delta*(1-float(fabs(direction.z)))));
            return;
        }
        V local=vector(GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS,id,point);
        // World impulse at a local offset. Leave mass and rotational inertia to GTA.
        // Limit momentum at extreme speeds and avoid a second velocity assignment.
        float impulse=clamp(470.f*closing/(1+closing*.003f),0,110000);
        call(applyForce,id,1,direction*impulse,local,0,0,1,0,0,0);
        float energy=clamp(closing*closing*.0001f,0,5);
        float health=real(GET_VEHICLE_BODY_HEALTH,id);
        call(SET_VEHICLE_DAMAGE,id,local,clamp(energy*420,10,1700),clamp(32+closing*.28f,32,95),1);
        // Never undo native collision damage or force an engine explosion.
        float after=real(GET_VEHICLE_BODY_HEALTH,id);
        float remaining=clamp(health-energy*140,0,health);
        if(after>remaining&&health>0)call(SET_VEHICLE_BODY_HEALTH,id,remaining);
    }
    void sweep(V velocity){
        float speed=velocity.length();
        if(speed<.08f||(!cfg.Flight.KnockPedsInFlight&&!cfg.Flight.FlyThroughDamage))return;
        V axis=velocity.normal();
        V side=cross(axis,fabs(axis.z)>.95f?frame.right:up).normal();
        V vertical=cross(side,axis);
        // Probe the next physics step plus the leading edge of the body.
        float seconds=real(GET_FRAME_TIME);
        if(seconds<=0)seconds=dt;
        V travel=axis*((speed<8?.65f:.36f)+clamp(speed*seconds,0,120));
        float width=clamp(cfg.Flight.FlightKnockRadius,.06f,.30f);
        V offsets[]={V{},side*width,side*(-width),vertical*(-.52f)};
        int seen[4]={},count=0;
        for(V offset:offsets){
            V from=frame.pos+offset;
            int ticket=call(PROBE,from,from+travel,mask,frame.hero,7),hit=0,id=0;
            Slots p{},normal{};
            if(call(_GET_RAYCAST_RESULT,ticket,&hit,&p,&normal,&id)!=2||!hit||!id)continue;
            bool duplicate=false;
            for(int i=0;i<count;i++)if(seen[i]==id)duplicate=true;
            if(duplicate)continue;
            seen[count++]=id;
            strike(id,p.xyz(),normal.xyz(),velocity);
        }
    }
    void tick(){
        if(Fx::events.running)sweep(Fx::events.along*((flight.sonicRun?flight.runSpeed:cfg.SuperSpeed.SpeedBoost)*rate()));
        else if(flight.air&&!flight.landed)sweep(flight.velocity*rate());
        else if(!flight.air&&frame.height<1.4f&&!flight.charging&&!landingState(flight.current)&&
                (input.x||input.y)&&!call(IS_PED_IN_ANY_VEHICLE,frame.hero,0)){
            V actual=vector(GET_ENTITY_VELOCITY,frame.hero);actual.z=0;
            // GTA may zero walking speed against a parked vehicle.
            V intent=frame.right*input.x+course(frame.rotation.z)*input.y;
            if(actual.length()<1.45f)actual=intent.normal()*clamp(intent.length(),0,1)*1.45f;
            sweep(actual);
        }
    }
} impacts;
}
