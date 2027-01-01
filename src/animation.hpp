#pragma once
namespace BW {
enum class Layer { None, Eyes, Power, Carry, Combat };
struct AnimationBlending {
    static float speed(int ms){
        return clamp(1000.f*cfg.AnimationBlending.SpeedScale/clamp(float(ms),60,2000),.5f,12.f);
    }
};
struct AnimationRecovery {
    Timer confirm,retry,stable,stall,load;
    int attempts,count,restarts;
    float resume;
    bool restoring;
    void resetWatch(){
        confirm=stable=stall={};restoring=false;
    }
};
struct AnimationManager {
    struct Track {
        char dict[128],name[128];
        Time start;
        int length,blend;
        float progress,entryPhase;
        bool playing,loop,flightClip;
        Layer owner;
        bool same(Text d,Text a)const{return *name&&is(dict,d)&&is(name,a);}
        bool active()const{return *name&&call(IS_ENTITY_PLAYING_ANIM,frame.hero,dict,name,3);}
        int age()const{return int(now-start);}
    } main,upper;
    AnimationRecovery watch;
    bool failed,missing;
    char unavailable[128];
    Timer upperRetry;
    static void issue(int actor,Text dict,Text name,int duration,int flags,int blend,int out){
        call(TASK_PLAY_ANIM,actor,dict,name,AnimationBlending::speed(blend),
             -AnimationBlending::speed(out),duration,flags,1.f,0,0,0);
    }
    void release(Track& t,int ms){
        if(*t.name&&exists(frame.hero))call(STOP_ANIM_TASK,frame.hero,t.dict,t.name,-AnimationBlending::speed(ms));
        t={};
    }
    void stop(){
        release(main,cfg.AnimationBlending.LandingGround);
        watch={};failed=missing=false;
    }
    void clearUpper(Layer owner=Layer::None){
        if(owner==Layer::None||upper.owner==owner)release(upper,cfg.AnimationBlending.SecondaryMs);
    }
    void secondary(Layer owner,Text d,Text a,int ms=-1){
        if(main.owner==Layer::Combat||!*a||!loaded(d))return;
        if(upper.same(d,a)&&upper.owner==owner){
            if(ms>0?upper.age()<ms:(upper.active()||upperRetry.busy()))return;
        }
        if(real(GET_ANIM_DURATION,d,a)<=0)return;
        upperRetry.set(cfg.AnimationRecovery.RetryMs);
        save(upper.dict,d);save(upper.name,a);upper.owner=owner;upper.start=now;upper.length=ms;
        int blend=cfg.AnimationBlending.SecondaryMs;
        issue(frame.hero,d,a,ms,ms<0?49:48,blend,blend);
    }
    void spec(Layer owner,Text s,int ms=-1){
        auto c=clip(s);secondary(owner,c.dict,c.name,ms);
    }
    void pair(int victim,Text d,Text a,Text other,int ms){
        clearUpper();
        save(main.dict,d);save(main.name,a);main.owner=Layer::Combat;main.start=now;main.length=ms;
        int blend=cfg.AnimationBlending.DefaultMs;
        issue(frame.hero,d,a,ms,0,blend,blend);
        issue(victim,d,other,ms,0,blend,blend);
    }
    void endPair(int victim,Text d,Text other){
        if(main.owner==Layer::Combat)stop();
        if(exists(victim))call(STOP_ANIM_TASK,victim,d,other,-5.f);
    }
    void seekEntry(){
        // Some builds accept the task on the following game tick. Never
        // seek the outgoing task or keep pinning a clip that is playing.
        if(main.entryPhase<=0)return;
        call(SET_ENTITY_ANIM_CURRENT_TIME,frame.hero,main.dict,main.name,main.entryPhase);
        main.progress=main.entryPhase;main.entryPhase=0;
    }
    void launch(int blend,bool reclaim=false){
        main.start=now;main.blend=blend;main.playing=false;
        // Hold the final sample of one-shots until the next task blends over it.
        constexpr int forceStart=131072; // AF_FORCE_START only on confirmed loss to falling
        constexpr int notInterruptable=8; // AF_NOT_INTERRUPTABLE, primary air tasks only
        int flags=(main.loop?1:2)|(main.flightClip?notInterruptable:0)|(reclaim?forceStart:0);
        issue(frame.hero,main.dict,main.name,-1,flags,blend,cfg.AnimationBlending.DefaultMs);
        watch.resetWatch();
    }
    bool request(Text d,Text a,bool loop,bool flightClip,int blend,float entryPhase=0){
        if(main.same(d,a)&&main.loop==loop&&main.flightClip==flightClip){watch.load={};missing=false;return true;}
        if(!loaded(d)){
            missing=false;
            if(!watch.load.running){watch.load.set(cfg.AnimationRecovery.LoadTimeoutMs);logLine("Waiting for dictionary",d);}
            if(!watch.load.busy())failed=true;
            return false;
        }
        float length=real(GET_ANIM_DURATION,d,a);
        if(!(length>0&&length<120)){
            if(!is(unavailable,a)){logLine("Missing clip",a);save(unavailable,a);}
            missing=true;return false;
        }
        missing=false;watch.load={};main={};save(main.dict,d);save(main.name,a);
        main.length=int(length*1000+.5f);main.loop=loop;main.flightClip=flightClip;
        main.entryPhase=entryPhase;
        launch(blend);
        if(main.entryPhase>0&&main.active())seekEntry();
        return true;
    }
    bool done()const{
        return !main.loop&&*main.name&&(main.progress>=cfg.Animation.EndPhase||
            main.age()>=main.length+(main.playing?cfg.Animation.TimeoutMs:0));
    }
    void update(bool air,bool idle){
        if(!*main.name||main.owner==Layer::Combat||failed)return;
        auto& r=cfg.AnimationRecovery;
        bool ready=loaded(main.dict);
        main.playing=ready&&main.active();
        bool stuck=false;
        if(main.playing){
            float phase=clamp(real(GET_ENTITY_ANIM_CURRENT_TIME,frame.hero,main.dict,main.name),0,1);
            if(main.entryPhase>0){
                seekEntry();phase=main.progress;watch.restoring=false;
            }else if(watch.restoring){
                if(r.ResumePhase&&watch.resume>0&&watch.resume<1){
                    call(SET_ENTITY_ANIM_CURRENT_TIME,frame.hero,main.dict,main.name,watch.resume);
                    phase=watch.resume;
                }
                watch.restoring=false;
            }
            // Only the original fallback dictionary still needs this option.
            // Levitate_Idle runs through all frames, including during lift.
            bool fixed=idle&&cfg.Hover.SteadyIdle&&main.loop&&
                       is(main.dict,"gtaxdev@flight")&&is(main.name,"hover");
            if(fixed){
                phase=0;
                call(SET_ENTITY_ANIM_CURRENT_TIME,frame.hero,main.dict,main.name,phase);
            }
            if(fixed||!watch.stall.running||fabs(phase-main.progress)>.00001f)watch.stall.set(r.StallMs);
            main.progress=phase;stuck=!watch.stall.busy();
        }
        if(done()||main.age()<cfg.Animation.StartGraceMs)return;
        // GTA can still report free fall while the scripted clip advances.
        if(main.playing&&!stuck){
            watch.confirm={};
            if(!watch.stable.running)watch.stable.set(r.StableMs);
            if(!watch.stable.busy())watch.attempts=0;
            return;
        }
        watch.stable={};
        bool falling=air&&(call(IS_PED_IN_PARACHUTE_FREE_FALL,frame.hero)||call(IS_PED_FALLING,frame.hero));
        if(!watch.confirm.running){
            // A missing task AND a fall signal allow earlier confirmation.
            // Retain startup grace, the retry cooldown and the finite retry budget.
            bool takeover=ready&&!main.playing&&falling;
            watch.confirm.set(takeover&&r.ConfirmMs>50?50:r.ConfirmMs);return;
        }
        if(watch.confirm.busy()||watch.retry.busy())return;
        if(watch.attempts>=r.MaxAttempts){failed=true;logLine("Recovery exhausted",main.name);return;}
        ++watch.attempts;++watch.count;watch.retry.set(r.RetryMs);
        logLine(!ready?"Dictionary unloaded":falling?"Freefall":stuck?"Phase stalled":"Clip interrupted",main.name);
        if(!ready||real(GET_ANIM_DURATION,main.dict,main.name)<=0)return;
        if(falling)call(SET_ENTITY_HAS_GRAVITY,frame.hero,0);
        watch.resume=main.progress;launch(main.blend,falling);
        watch.restoring=true;++watch.restarts;
    }
} animations;
}
