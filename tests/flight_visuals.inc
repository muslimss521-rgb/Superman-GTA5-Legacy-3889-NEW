{
    auto saved=frame;
    auto options=cfg.Effects;
    bool oldReady=packReady,oldAccept=packAccept,oldHit=hitWorld,oldFlightTest=isFlightTest;
    auto savedFlight=flight;
    Fx::reset();flight={};flight.air=true;
    packReady=packAccept=legPose=isFlightTest=true;hitWorld=false;
    frame.pos={0,0,120};frame.eye=frame.pos+V{0,.74f,-.2f};frame.aim({});
    int clouds=cloudStarts;
    bool oldHands=simulateHand;
    simulateHand=true;
    assert(cfg.Effects.HandTrailAlpha==.68f);
    assert(cfg.Effects.LegTrails&&cfg.Effects.CloudRing&&!cfg.Effects.BoostBodyCloud);
    for(bool super:{false,true}){
        Fx::reset();
        flight.current=super?State::SuperBoost:State::Boost;
        frame.actual={0,super?750.f:300.f,0};
        frame.cam=frame.pos+(super?V{.55884f,-7.4f,.94382f}:V{.34689f,-6.5f,.58585f});
        Fx::fx.chase.id=27;Fx::fx.chase.view=super?80.f:61.3333f;
        Fx::FlightView view{1.7f,.5f/float(tan(Fx::fx.chase.view*rad*.5f))};
        for(int bank:{-1,0,1})for(int dive:{-1,0,1}){
            // Preserve a stale +Y velocity, and bend each lower leg in a
            // different direction. Only the current body rotation should steer.
            flight.rotation.yaw=bank*34.f;
            flight.rotation.pitch=-dive*39.f;
            flight.rotation.roll=bank*26.f;
            Frame pose{};
            pose.aim({flight.rotation.pitch,0,flight.rotation.yaw});
            V ray=pose.dir*(-1.f);
            V spread=pose.right*cosine(flight.rotation.roll*rad)+pose.vertical*sine(flight.rotation.roll*rad);
            for(int i=0;i<2;++i){
                ankles[i]=frame.pos+ray*.83f+spread*(i?.125f:-.125f);
                knees[i]=ankles[i]-V{i?.22f:-.24f,-.39f,.21f};
            }
            leftHand=frame.pos-ray*.08f-spread*.44f;
            rightHand=frame.pos-ray*.08f+spread*.44f;
            boneLag=bank?8.f:0;
            now+=17;Fx::tick({0,boneLag,0});
            boneLag=0;
            const auto& packet=Screen::last;
            assert(Fx::fx.projectedHands==2);
            assert(Fx::fx.projectedFeet==2&&(Fx::fx.trailAxis+ray).length()<.00001f);
            assert(!packet.mist&&!Fx::fx.mistAlpha&&!Fx::fx.condensation.id&&cloudStarts==clouds);
            if(super){
                assert(strstr(trailStatus,"Trails DX11 2/2  Ring DX11"));
                assert(!Fx::fx.ring.id&&packet.ring&&!Fx::fx.echo.id&&!Fx::fx.slowWave.id);
                assert(packet.fast>0&&packet.slow>0);
            }else assert(!packet.ring&&!Fx::fx.waveClock.started);
            for(int i=0;i<2;++i){
                const auto& f=packet.foot[i];
                const auto& hand=packet.hand[i];
                V wrist=i?rightHand:leftHand;
                float px=0,py=0,qx=0,qy=0;
                assert(view.point(wrist,px,py)&&view.point(wrist+ray*.5f,qx,qy));
                assert(fabs(hand.x-px)+fabs(hand.y-py)<.00001f);
                assert(fabs((qx-px)*hand.dy-(qy-py)*hand.dx)<.000005f);
                assert((qx-px)*hand.dx+(qy-py)*hand.dy>0);
                assert(!Fx::fx.trails[i+4].id&&hand.outer>0&&hand.width<f.width);
                assert(!Fx::fx.trails[i].id&&!Fx::fx.trails[i+2].id&&f.inner>0&&f.outer>0);
                float hx=0,hy=0,nx=0,ny=0;
                assert(view.point(ankles[i],hx,hy)&&view.point(ankles[i]+ray*.5f,nx,ny));
                assert(fabs(f.x-hx)+fabs(f.y-hy)<.00001f);
                assert(fabs((nx-hx)*f.dy-(ny-hy)*f.dx)<.000005f);
                assert((nx-hx)*f.dx+(ny-hy)*f.dy>0);
                if(!bank&&!dive)assert(f.dx<0&&f.dy>0);
                float x=f.x+f.dx,y=f.y+f.dy;
                assert(x<0||x>1||y<0||y>1);
                float ex=f.x+f.dx/1.4f,ey=f.y+f.dy/1.4f;
                assert(ex>=-.0001f&&ex<=1.0001f&&ey>=-.0001f&&ey<=1.0001f);
                assert(ex<.001f||ex>.999f||ey<.001f||ey>.999f);
                assert(fabs(f.dx)+fabs(f.dy)>.29f);
            }
        }
        // Native sources resume on callback loss. Recovery swaps back to
        // the embedded cloud and lenses without restarting the pulse.
        Time start=Fx::fx.waveClock.start;
        Screen::supported=false;now+=16;Fx::tick();
        assert(!Screen::last.live()&&Fx::fx.trails[0].id&&Fx::fx.trails[1].id);
        assert(!Fx::fx.condensation.id&&cloudStarts==clouds);
        assert(Fx::fx.trails[4].id==19&&Fx::fx.trails[5].id==20);
        if(super)assert(Fx::fx.ring.id&&Fx::fx.echo.id&&Fx::fx.slowWave.id);
        Screen::supported=true;now+=16;Fx::tick();
        assert(Screen::last.foot[0].inner&&!Screen::last.mist&&cloudStarts==clouds);
        if(super){
            assert(!Fx::fx.ring.id&&Screen::last.ring&&Fx::fx.waveClock.start==start&&Fx::fx.fronts==1);
            assert(!Fx::fx.echo.id&&!Fx::fx.slowWave.id&&Screen::last.fast&&Screen::last.slow);
            float prior=Screen::last.radius;
            cfg.Effects.ScreenFlightFx=2;
            now+=16;Fx::tick();
            assert(Screen::last.fast&&Screen::last.slow&&Screen::last.radius>prior);
            assert(!Fx::fx.echo.id&&!Fx::fx.slowWave.id);
            now=start+350;Fx::tick();
            assert(!Screen::last.ring&&!Screen::last.fast&&Screen::last.slow);
        }
        cfg.Effects=options;
    }
    Fx::reset();legPose=false;simulateHand=oldHands;
    cfg.Effects.CloudRing=false;
    now+=17;Fx::tick();
    assert(Fx::fx.ring.id&&!Screen::last.ring&&Screen::last.fast>0&&Screen::last.slow>0);
    assert(!Fx::fx.echo.id&&!Fx::fx.slowWave.id);
    Fx::reset();cfg.Effects=options;
    cfg.Effects.SuperBoostConeMs=0;
    now+=17;Fx::tick();
    assert(!Screen::last.ring&&Screen::last.fast>0&&Screen::last.slow>0&&Fx::fx.projectedLenses==2);
    now+=251;Fx::tick();
    assert(!Screen::last.fast&&Screen::last.slow>0&&Fx::fx.projectedLenses==1);
    now+=500;Fx::tick();assert(!Fx::fx.projectedLenses);
    cfg.Effects=options;Fx::reset();
    puts("PASS BW68 both DX11 lenses follow their own clocks even when the ring lifetime is zero");
    // The projected water wake remains visible without the pack.
    frame.pos={0,0,0};frame.cam={.45f,-7.4f,.94f};frame.aim({});
    flight.current=State::SuperBoost;frame.actual={0,750,0};
    Fx::fx.chase.id=27;Fx::fx.chase.view=80;
    packReady=false;fxWater=true;altitude=20;
    float foam=0;
    for(float gap:{5.f,4.f,3.f,2.f,1.f,.5f,0.f}){
        waterLevel=-gap;now+=17;Fx::tick();
        assert(Screen::last.wake[0].outer>foam&&Screen::last.wake[1].outer>foam);
        assert(Screen::last.wake[0].dx<0&&Screen::last.wake[1].dx>0);
        foam=Screen::last.wake[0].outer;
    }
    waterLevel=-5.01f;now+=17;Fx::tick();
    assert(!Screen::last.wake[0].outer&&!Screen::last.wake[1].outer);
    fxWater=false;altitude=1;waterLevel=-.5f;
    puts("PASS BW69 four separate bones, native hand fallback and stronger twin foam crests from 5m to surface");
    Fx::reset();frame=saved;flight=savedFlight;
    packReady=oldReady;packAccept=oldAccept;hitWorld=oldHit;isFlightTest=oldFlightTest;
    puts("PASS BW64 heel anchoring, longitudinal wakes in banks, climbs and dives, single cloud ring and DX11 recovery");
}
