{
    // Use actual B key edges, the clip's impact time and the normal Fx::tick ordering.
    altitude=1;packReady=true;simulateHand=true;
    rightHand={.36f,.61f,-.9f};leftHand={-.25f,.2f,.15f};
    Fx::reset();step();
    assert(groundRequests==4&&Fx::fx.ground.available==4);
    int made=propCreates,bursts=groundBreaks,shock=shockwaves,impulseCount=vehicleWaves;
    held['B']=true;step();held['B']=false;
    assert(powers.queued==GroundPound);
    step(379);assert(propCreates==made&&vehicleWaves==impulseCount);
    step(1);
    assert(propCreates==made+1&&liveProps()==1&&vehicleWaves==impulseCount+1);
    assert(groundBreaks==bursts+1&&shockwaves==shock+1);
    assert((lastGround-lastWave).length()<.001f&&fabs(lastGround.z+.983f)<.001f);
    assert(fabs(lastGround.x-rightHand.x)<.001f&&fabs(lastGround.y-rightHand.y)<.001f);
    assert(props[0].model==701&&props[0].noCollision&&props[0].fixed&&Fx::groundProp(401));
    assert(roadLive==1&&fabs(roadCentre.x-rightHand.x)<.001f);
    V start=props[0].pos;
    step(3600);assert(props[0].opacity==255&&props[0].pos.z==start.z);
    step(500);assert(props[0].opacity>0&&props[0].opacity<255&&props[0].pos.z<start.z);
    step(400);assert(!liveProps()&&groundBreaks==bursts+1&&vehicleWaves==impulseCount+1);
    assert(roadLive==1);step(15499);assert(roadLive==1);step(1);assert(!roadLive);
    puts("PASS B: impact at 380 ms under the fist, single pulse, no collision, smooth sink and removal");

    auto stamp=[](unsigned material){
        surfaceMaterial=material;
        Fx::events.punch=Fx::punchContact();
        Fx::tick();
    };
    rightHand.z=.2f;leftHand.z=-1.05f;
    for(int i=1;i<=4;i++){
        Fx::reset();stamp(1000+i);
        assert(liveProps()==1&&props[0].model==700+i);
        assert(roadLive==int(i==1||i==2));
        assert(fabs(props[0].pos.x-leftHand.x)<.001f&&fabs(props[0].pos.y-leftHand.y)<.001f);
        assert(fabs(lastGround.x-leftHand.x)<.001f);
    }
    Fx::reset();grade=.3f;stamp(1002);
    float* q=props[0].q;
    assert(liveProps()==1&&fabs(2*q[1]*q[3]+grade/sqrt(1+grade*grade))<.001);
    float z=-altitude+grade*leftHand.x;
    assert(fabs(props[0].pos.z-z)<.05f);
    Fx::reset();grade=0;missingEdge=true;stamp(1001);assert(!liveProps());missingEdge=false;
    for(int object:{22,33}){
        supportObject=object;stamp(1001);assert(!liveProps());
    }
    supportObject=0;stamp(1005);assert(!liveProps());stamp(0);assert(!liveProps());
    surfaceStatus=1;bursts=groundBreaks;stamp(1001);
    assert(!liveProps()&&groundBreaks==bursts);surfaceStatus=2;
    altitude=12;assert(!Fx::punchContact().valid);
    fxWater=true;waterLevel=-.6f;shock=shockwaves;Fx::reset();stamp(1004);
    assert(!liveProps()&&groundBreaks==bursts&&shockwaves==shock);
    assert(is(lastParticle,"bw_splash")&&Fx::fx.ripple.live()&&!Fx::fx.slam.pulse.live());
    altitude=1;waterLevel=2;Fx::reset();stamp(1001);
    assert(!liveProps()&&groundBreaks==bursts&&!Fx::fx.slam.pulse.live());
    waterLevel=-1.6f;Fx::reset();stamp(1001);
    assert(liveProps()==1&&!Fx::fx.ripple.live()); // bridge above water
    fxWater=false;waterLevel=-.5f;
    puts("PASS B: left hand, asphalt/stone/earth/sand, slope, cliff, props, air, water and bridge");

    Fx::reset();groundInstalled=false;bursts=groundBreaks;stamp(1004);
    assert(!groundRequests&&!liveProps()&&groundBreaks==bursts+1);
    stamp(1001);assert(roadLive==1&&!liveProps());
    stamp(1001);assert(roadLive==1);
    Fx::reset();cfg.Effects.RoadDecalMs=0;stamp(1001);assert(!roadLive);
    cfg.Effects.RoadDecalMs=20000;
    Fx::reset();groundInstalled=true;groundLoaded=false;stamp(1001);
    assert(groundRequests==4&&!liveProps());groundLoaded=true;now+=200;Fx::tick();
    assert(liveProps()==1);
    Fx::reset();groundLoaded=false;stamp(1003);now+=650;groundLoaded=true;Fx::tick();
    assert(!liveProps());Fx::reset();cfg.Effects.CrackMs=0;stamp(1004);
    assert(!groundRequests&&!liveProps());cfg.Effects.CrackMs=4500;
    Fx::reset();packReady=false;bursts=groundBreaks;stamp(1002);
    assert(liveProps()==1&&groundBreaks==bursts);
    // Refresh a nearby stamp, then exercise the bounded pool and rollover.
    stamp(1002);assert(liveProps()==1);
    Fx::reset();Time oldNow=now;now=0xffffff10;
    for(int i=0;i<5;i++){
        now+=100;
        Fx::events.punch={{i*4.f,0,-1},up,1001,0,true,false};
        Fx::tick();assert(liveProps()==(i<4?i+1:4));
    }
    assert(props[0].pos.x==16);
    for(int i=5;i<14;i++){
        now+=100;
        Fx::events.punch={{i*4.f,0,-1},up,1001,0,true,false};Fx::tick();
    }
    assert(roadLive==12);
    press(121);assert(!enabled&&!groundRequests&&!liveProps());
    assert(!roadLive&&roadMade==roadCleared);
    puts("PASS BW60 20 second road decals, slope, material mask, no YDR dependency, pool and F10");
    now=oldNow;press(121);assert(enabled);
    assert(!liveProps()&&propCreates==propDeletes);
    simulateHand=false;surfaceMaterial=1001;altitude=15;
    puts("PASS optional models, YPT fallback, streaming timeout, CrackMs=0, bounded pool and F10 cleanup");
}
