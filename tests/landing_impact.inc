{
    Fx::reset();
    Impact::Session landing("Superman.ini");
    auto& impact=landing.plugin;
    auto& p=landProbe;
    int reads=Wake::profileReads,oldSounds=landingSounds,oldWaves=vehicleWaves,bangs=explosions;
    assert(impact.Config().Enabled&&impact.Config().MinImpactSpeed==15.f);
    auto fall=[&](float down){
        p.inAir=true;frame.actual={500,0,-down};
        assert(!impact.Update(frame.hero,false)&&impact.PeakSpeed()==down);
        frame.actual={0,0,-1};
        assert(!impact.Update(frame.hero,false)&&impact.PeakSpeed()==down);
        p.inAir=false;frame.actual={};
        bool landed=impact.Update(frame.hero,false);
        assert(!impact.PeakSpeed()&&!impact.Update(frame.hero,false));
        return landed;
    };
    altitude=1;
    assert(!fall(15)&&!p.decals);
    p.noGround=true;assert(!fall(50));p.noGround=false;
    p.wet=true;assert(!impact.TriggerGroundCrack(frame.hero,50));p.wet=false;
    p.unloaded=true;assert(fall(52.5f));
    assert(p.decals==1&&p.diameter==5.5f&&p.dust==0&&p.peds==1&&p.cars==1);
    auto hit=impact.LastHit();
    assert(hit.speed==52.5f&&hit.force==24&&hit.radius==13);
    assert(fabs(p.carPush-(1.f-sqrt(5.f)/13.f)*24.f*2.f/sqrt(5.f))<.001f);
    now+=80;p.unloaded=false;impact.TickEffects();impact.TickEffects();
    assert(p.dust==1&&p.sounds==1&&p.shakes==1);
    now+=59919;impact.TickEffects();assert(!p.cleared);
    ++now;impact.TickEffects();assert(p.cleared==1);
    puts("PASS BW72 peak descent, strict threshold, dry contact, delayed debris, 60s decal cleanup, distance and NPC filters");

    for(int fps:{30,60,120}){
        int ms=(1000+fps/2)/fps;
        int n=p.decals;
        altitude=4;p.inAir=true;measured={0,0,-40};step(ms);
        altitude=1;measured={0,0,-2};step(ms);
        assert(p.decals==n&&impact.PeakSpeed()==40.f);
        measured={};p.inAir=false;step(ms);
        assert(p.decals==n+1&&impact.LastHit().speed==40.f);
        step(800);step(700);
        assert(p.decals==n+1);
    }
    puts("PASS BW72 native airborne flag prevents early jump landing at 30/60/120 FPS");

    for(int mode=0;mode<3;++mode){
        liftV4();
        if(mode==1){held['W']=held[160]=true;check("Flying_Accelerate");}
        if(mode==2)fastV4();
        held[162]=true;altitude=1;flight.velocity={0,0,mode==0?-15.f:-90.f};
        p.reject=mode==2;
        int n=p.decals;
        step();
        assert(flight.air&&flight.landed&&is(lastAnim,"Landing_Fist"));
        assert(p.decals==n+(mode!=0));
        if(mode){
            assert(p.diameter==8&&p.peds==p.decals&&p.cars==p.decals);
            bool active=false;
            for(const auto& m:Fx::fx.cracks.marks)if(m.life==60000&&m.start==now)active=true;
            assert(active);
        }
        held['W']=held[160]=held[162]=false;step(749);step(1);step(400);
        assert(!flight.air&&p.decals==n+(mode!=0));
    }
    p.reject=false;
    liftV4();altitude=1;
    frame.actual={0,0,-99};assert(!impact.Update(frame.hero,true));
    int n=p.decals;
    held['X']=true;step();held['X']=false;step(1200);
    assert(!flight.air&&!impact.PeakSpeed()&&p.decals==n);
    assert(landingSounds==oldSounds&&vehicleWaves==oldWaves&&explosions==bangs);
    assert(Wake::profileReads==reads);
    held[162]=true;press(121);held[162]=false;step();
    assert(Wake::profileReads>reads&&enabled&&p.cleared==n-1);
    cfg.Boost.Toggle=false;
    Fx::reset();
    puts("PASS BW72 one Ctrl impact at contact, Landing_Fist, rejected decal, silent X, no old wave, Ctrl+F10");
}
