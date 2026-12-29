#pragma once
namespace BW {
struct BodyImpacts {
    static constexpr Word applyForce=0xC5F68BE9613E2D18ULL;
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
        if(car){
            if(!f.FlyThroughDamage)return;
        }else if(!f.KnockPedsInFlight||!person(id)||call(IS_PED_A_PLAYER,id)||
                 call(IS_PED_IN_ANY_VEHICLE,id,0)||!living(id))return;
        V prior=vector(GET_ENTITY_VELOCITY,id);
        V relative=velocity-prior;
        V inward=normal.normal()*-1.f;
        if(inward.length()<.5f)return;
        float closing=relative.dot(inward);
        float threshold=car?f.ImpactSpeed:f.FlightKnockMinSpeed;
        if(closing<1||closing<clamp(threshold,0,500)||!firstContact(id))return;
        // Transfer mostly normal momentum with a small friction component.
        V tangent=relative-inward*closing;
        V direction=(inward+tangent.normal()*clamp(.15f*tangent.length()/closing,0,.25f)).normal();
        if(!car){
            float delta=clamp(.85f*closing,0,95);
            int ms=int(clamp(550+closing*12,650,2500));
            call(SET_PED_TO_RAGDOLL,id,ms,ms+250,0,0,0,0);
            move(id,prior+direction*delta+up*(.15f*delta*(1-float(fabs(direction.z)))));
            return;
        }
        V local=vector(GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS,id,point);
        // World impulse at a local offset. Leave mass and rotational inertia to GTA.
        // Limit momentum at extreme speeds and avoid a second velocity assignment.
        float impulse=clamp(470.f*closing,0,62000);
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
        if(speed<1||(!cfg.Flight.KnockPedsInFlight&&!cfg.Flight.FlyThroughDamage))return;
        V axis=velocity.normal();
        V side=cross(axis,fabs(axis.z)>.95f?frame.right:up).normal();
        V vertical=cross(side,axis);
        // Probe the next physics step plus the leading edge of the body.
        float seconds=real(GET_FRAME_TIME);
        if(seconds<=0)seconds=dt;
        V travel=axis*(.36f+clamp(speed*seconds,0,60));
        float width=clamp(cfg.Flight.FlightKnockRadius,.06f,.30f);
        V offsets[]={V{},side*width,side*(-width),vertical*(-.52f)};
        for(V offset:offsets){
            V from=frame.pos+offset;
            int ticket=call(PROBE,from,from+travel,mask,frame.hero,7),hit=0,id=0;
            Slots p{},normal{};
            if(call(_GET_RAYCAST_RESULT,ticket,&hit,&p,&normal,&id)==2&&hit&&id)
                strike(id,p.xyz(),normal.xyz(),velocity);
        }
    }
    void tick(){
        if(Fx::events.running)sweep(Fx::events.along*(cfg.SuperSpeed.SpeedBoost*rate()));
        else if(flight.air&&!flight.landed)sweep(flight.velocity*rate());
    }
} impacts;
}
