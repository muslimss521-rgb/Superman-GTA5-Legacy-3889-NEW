{
    Fx::reset();flight={};frame.pos={};
    V oldCam=frame.cam,oldDir=frame.dir;
    frame.cam={0,-7,1};frame.dir={0,1,0};frame.actual={};frame.right={1,0,0};altitude=1;
    int before=particles,shots=bullets,expl=explosions,anim=plays;
    packReady=true;Fx::events.launch=true;Fx::tick();Fx::tick();
    assert(particles==before+1&&Fx::fx.launch.pulse.live());
    now+=500;Fx::tick();flight.air=true;flight.current=State::HoverIdle;
    fxGrass=true;Fx::tick();assert(is(selectedAsset,Fx::pack)&&is(lastParticle,"thunderclap_dust"));
    fxGrass=false;fxWater=true;now+=330;Fx::tick();Fx::tick();
    assert(is(selectedAsset,Fx::pack)&&is(lastParticle,"water_rev"));
    fxWater=false;now+=500;Fx::tick();Fx::tick();assert(is(selectedAsset,Fx::pack)&&is(lastParticle,"thunderclap_dust"));
    frame.actual={0,42,0};flight.current=State::FlightNormal;altitude=20;
    assert(cfg.Effects.BoostTrailAlpha==0&&cfg.Effects.AirTrailPedBone);
    int base=lines;input.y=1;Fx::tick();assert(lines==base&&!Fx::fx.trails[0].id&&!Fx::fx.trails[1].id);
    input.x=1;Fx::tick();assert(!Fx::fx.bend);input.x=0;
    frame.actual={30,30,0};Fx::tick();assert(!Fx::fx.bend&&lines==base);
    input.y=0;flight.current=State::Boost;frame.actual={0,42,0};Fx::tick();assert(Fx::fx.bend>0);
    assert(!Fx::fx.trails[0].id&&!Fx::fx.trails[1].id);
    Fx::reset();packReady=false;cfg.Effects.BoostTrailAlpha=.32f;
    Fx::tick();assert(Fx::fx.wind==1&&!Fx::fx.trails[0].id);
    Fx::reset();triangles=0;
    for(int i=0;i<6;i++){now+=1001;Fx::tick();}
    assert(!triangles&&!Fx::fx.trails[0].id&&!Fx::fx.trails[1].id&&Fx::fx.requestedPack);
    isFlightTest=true;int beforeMist=mistStarts;
    assert(is(Fx::pack,"blackwhitefx"));
    assert(Fx::trailScale(0)==1&&fabs(Fx::trailScale(250)-3.5f)<.001f&&Fx::trailScale(600)==6.f);
    Fx::tick();assert(!Fx::fx.custom);
    int priorStops=footStops;
    packReady=true;now+=1001;triangles=0;Fx::tick();
    assert(Fx::fx.custom&&packFeet==4&&footStops==priorStops&&!triangles);
    cfg.Effects.BoostTrailAlpha=0;
    flight.current=State::SuperBoost;frame.actual={0,400,0};
    frame.eye=frame.pos+V{0,.68f,.12f};
    triangles=screenRects=0;now+=16;Fx::tick();
    assert(packStarts[0]==1&&!packStarts[1]&&!triangles);
    assert((Fx::fx.sonic.origin-frame.eye).length()<.001f);
    assert(trailOpacity[13]==.90f&&trailOpacity[14]==.90f&&trailOpacity[19]==.75f&&trailOpacity[20]==.75f);
    now+=30;Fx::tick();assert(packStarts[1]==1&&packStarts[0]==1);
    now+=60;Fx::tick();assert(packStarts[0]==1&&!packStarts[3]);
    now+=30;Fx::tick();assert(!screenRects);
    now+=29;Fx::tick();assert(!packStarts[3]);
    now+=1;Fx::tick();assert(packStarts[3]==1&&!triangles);
    for(int i=0;i<15;i++){
        frame.pos.y+=6.4f;frame.eye.y+=6.4f;frame.cam.y+=6.4f;now+=16;Fx::tick();
        if(Fx::fx.sonic.origin.y>=frame.cam.y)assert(trailOpacity[15]==1.f);
    }
    assert(Fx::fx.ring.id&&Fx::fx.sonic.origin.y<frame.cam.y&&!screenRects);
    assert((Fx::fx.sonic.origin-frame.pos).y < -3.5f);
    now+=10;Fx::tick();assert(!Fx::fx.ring.id);
    frame.pos={};frame.eye={};frame.cam={0,-7,1};Fx::fx.lastPos={};
    for(int i:{0,1,3})assert(packStarts[i]==1&&packStops[i]==1);
    assert(packFeet==4&&mistStarts==beforeMist&&pedCalls==2&&whiteTrails==4&&!triangles);
    assert(Fx::fx.lastAlpha==1.f);
    assert(ankleOffset[0]<-.15f&&ankleOffset[1]>.15f);
    ankleWidth=.29f;now+=16;Fx::tick();
    assert(ankleOffset[0]<-.28f&&ankleOffset[1]>.28f&&packFeet==4);
    puts("PASS distinct moving ankle offsets without restarting air_trail");
    int priorEntity=entityCalls;
    rejectPed=true;Fx::stopTrails();now+=16;Fx::tick();
    assert(pedCalls==6&&entityCalls==priorEntity+4&&whiteTrails==8);
    assert(Fx::fx.trails[0].id==13&&Fx::fx.trails[1].id==14);
    rejectPed=false;
    Fx::fadeTrails();now+=90;Fx::fadeTrails();
    assert(trailOpacity[13]==.45f&&trailOpacity[20]==.375f);
    now+=90;Fx::fadeTrails();
    for(auto& trail:Fx::fx.trails)assert(!trail.id);
    puts("PASS four white native trails, ped rejection fallback and zero airborne polygons");
    fxWater=true;waterLevel=-1;altitude=10;
    now+=16;Fx::tick();now+=16;Fx::tick();assert(packStarts[2]==1);
    altitude=.6f;now+=16;Fx::tick();assert(packStops[2]==1);
    fxWater=false;altitude=20;Fx::reset();
    assert(footStarts==footStops);
    packAccept=false;triangles=0;now+=16;Fx::tick();now+=95;Fx::tick();
    assert(!Fx::fx.ring.id&&!Fx::fx.trails[0].id&&!triangles);
    assert(Fx::fx.failedStarts&&mistStarts==beforeMist);
    puts("PASS no substitute particles when YPT starts are rejected");
    Fx::reset();packAccept=true;
    cfg.Effects.AirDistortion=false;
    now+=16;Fx::tick();now+=100;Fx::tick();
    assert(Fx::fx.ring.id&&!Fx::fx.echo.id&&packStarts[1]==1);
    Fx::reset();assert(packStops[0]==packStarts[0]&&footStarts==footStops);
    cfg.Effects.AirDistortion=true;
    flight.current=State::Boost;frame.actual={0,300,0};triangles=0;
    now+=16;Fx::tick();assert(!Fx::fx.trails[0].id&&!Fx::fx.trails[1].id);
    flight.current=State::SuperBoost;frame.actual={0,750,0};
    now+=16;Fx::tick();int stableFeet=footStarts;
    assert(Fx::fx.trails[0].id==13&&Fx::fx.trails[1].id==14);
    for(int i=0;i<20;i++){now+=25;frame.pos.y+=18.75f;Fx::tick();}
    assert(!triangles&&footStarts==stableFeet&&!Fx::fx.ring.id);
    flight.current=State::BoostExit;now+=25;Fx::tick();
    for(int i=0;i<16;i++){now+=25;Fx::tick();}
    assert(footStops==footStarts);
    frame.pos={};Fx::reset();
    puts("PASS BW48 default boost to 2700 km/h, stable emitters at 40 FPS and fade");
    for(int fps:{30,40,60,120,144})for(float range:{2.f,5.3f,7.f,12.f}){
        Fx::reset();dt=1.f/fps;flight.current=State::SuperBoost;
        frame.pos={};frame.dir={0,1,0};float velocity=fps==30?350.f:750.f;
        bool passed=false;
        for(int i=0;i*1000/fps<400;i++){
            now+=Time((i+1)*1000/fps-i*1000/fps);
            frame.pos.y+=velocity*dt;
            frame.cam=frame.pos-frame.dir*range;
            frame.eye=frame.pos+frame.dir*.65f;
            frame.actual=i==3?V{}:frame.dir*velocity;
            Fx::tick();
            assert(Fx::fx.ring.id&&Fx::fx.fronts==1&&!Fx::fx.fading);
            float depth=(Fx::fx.sonic.origin-frame.cam).dot(frame.dir);
            if(depth<0){passed=true;assert(ringScale>1.79f&&distortionScale>1.99f);}else assert(!passed&&trailOpacity[15]==1.f);
        }
        assert(passed);
        now+=90;Fx::tick();assert(!Fx::fx.ring.id);
    }
    puts("PASS ring stays opaque through camera crossing at 30-144 FPS, 2-12 m");
    Fx::reset();dt=.016f;frame.pos={};frame.cam={0,-5,0};frame.eye={};frame.actual={0,400,0};
    now+=16;Fx::tick();int beforeRing=packStarts[0],beforeFeet=footStarts;
    expiredLoop=13;now+=16;Fx::tick();
    assert(footStarts==beforeFeet+1&&Fx::fx.lostFeet[0]==1&&!Fx::fx.lostFeet[1]);
    expiredLoop=15;now+=16;Fx::tick();
    now+=18;Fx::tick();
    assert(packStarts[0]==beforeRing+1&&footStarts==beforeFeet+1&&Fx::fx.fronts==1);
    packReady=false;Fx::fx.preload={};frame.actual={};
    for(int i=0;i<9;i++){now+=25;Fx::tick();}
    assert(Fx::fx.custom&&!Fx::fx.fading&&footStarts==beforeFeet+1&&Fx::fx.trails[0].id);
    packReady=true;now+=16;Fx::tick();assert(!Fx::fx.packGrace.running&&footStarts==beforeFeet+1);
    frame.actual={0,400,0};
    puts("PASS 225 ms missing velocity and streaming dropout without emitter resets");
    flight.current=State::BoostExit;now+=20;Fx::tick();assert(Fx::fx.ring.id);
    now+=20;flight.air=false;Fx::tick();assert(!Fx::fx.ring.id);
    Fx::reset();assert(footStarts==footStops);
    puts("PASS expired trail and ring recovery, release and landing cleanup");
    packReady=false;flight.air=true;flight.current=State::SuperBoost;
    Fx::fx.preload.set(500);now+=16;Fx::tick();
    assert(!Fx::fx.custom&&!Fx::fx.ring.id&&!Fx::fx.trails[0].id&&mistStarts==beforeMist);
    Fx::reset();packReady=true;assert(mistStarts==mistStops);
    puts("PASS no external fallback when pack is missing");
    isFlightTest=false;flight={};altitude=1;frame.actual={};
    Fx::events.contact={Fx::Landing::Hard,Fx::solidBelow(frame.pos,3),100,up*(-100)};
    int breaks=groundBreaks,waves=shockwaves;
    now+=16;Fx::tick();assert(groundBreaks==breaks+1&&shockwaves==waves+1);
    Fx::reset();flight.air=true;packReady=false;
    puts("PASS blackwhitefx handover, dynamic trails, single sonic effect, distortion, water and fallback");
    assert(mistStarts==mistStops);
    Fx::fx.budget.begin();triangles=0;
    {
        auto saved=frame;
        hitWorld=false;dt=.016f;
        frame.vertical=up;frame.eye={0,0,.8f};
        auto settle=[&](bool fast,bool super,float distance){
            frame.actual=frame.dir*(super?750.f:fast?300.f:0.f);
            for(int i=0;i<270;i++){
                frame.cam={-.4f,-distance,.4f};
                Fx::fx.chase.update(fast,super);
            }
        };
        settle(false,false,4);
        assert(Fx::fx.chase.id&&fabs(frame.cam.z-(.8f-.152f*float(tan(50*rad*.5f))))<.002f);
        settle(true,false,10);
        assert(fabs(chaseFov-53)<.01f&&fabs(frame.cam.y+4.8f)<.01f&&chaseBlur>0);
        input.down[HeatVision]=true;settle(true,true,23);
        assert(Fx::fx.chase.id&&fabs(chaseFov-55)<.01f&&fabs(frame.cam.y+5.3f)<.01f);
        frame.actual={};Fx::fx.chase.update(true,true);
        assert(fabs(frame.cam.y+5.3f)<.01f);
        input.down[HeatVision]=false;
        input.down[Telescope]=true;Fx::fx.chase.update(false,false);assert(!Fx::fx.chase.id);
        input.down[Telescope]=false;hitWorld=true;frame=saved;
        puts("PASS hover eye framing, mode-dependent ranges, laser alignment and telescope handoff");
    }
    packReady=true;Fx::loadVapor();assert(Fx::fx.custom);
    Fx::superboost(true,up,350);
    Fx::superboost(true,up,340);Fx::superboost(true,up,350);
    assert(Fx::fx.fronts==1);
    now+=410;Fx::superboost(true,up,310);Fx::superboost(true,up,350);
    assert(Fx::fx.fronts==2);
    now+=230;Fx::superboost(true,up,400);
    assert((Fx::fx.sonic.origin-frame.pos).dot(up)<0);
    now+=90;Fx::superboost(true,up,400);
    V detached=Fx::fx.sonic.origin;
    frame.pos.y+=12;now+=40;Fx::superboost(true,up,400);
    assert((Fx::fx.sonic.origin-detached).length()>1);
    frame.pos.y-=12;
    puts("PASS moving pressure front and stable superboost framing");
    puts("PASS no persistent steam, camera handoff and Mach rearm");
    int ratesFx[]={30,60,90,120,144};
    for(int fps:ratesFx){
        Fx::reset();dt=1.f/fps;
        auto update=[&](){now+=Time(1000/fps);Fx::tick();};
        flight.current=State::SuperBoost;frame.actual=up*342;update();assert(!Fx::fx.fronts);
        int rings=packStarts[0],feet=footStarts,ends=packStops[0];
        frame.actual=up*343;
        triangles=peakOpacity=0;update();
        assert(!triangles&&!Fx::fx.echo.id&&Fx::fx.wind==2&&Fx::fx.ring.id==15);
        Time emitted=Fx::fx.sonic.start;
        for(int i=0;i<fps/6;i++){
            frame.pos=frame.pos+frame.actual*dt;update();
            assert((Fx::fx.sonic.origin-frame.pos).length()<10);
        }
        assert(Fx::fx.echo.id&&now-emitted>=80);
        assert(Fx::fx.trails[0].id&&Fx::fx.trails[1].id);
        for(int i=0;i<fps*3;i++)update();
        assert(Fx::fx.fronts==1&&Fx::fx.sonic.start==emitted&&!Fx::fx.sonic.live());
        assert(packStarts[0]==rings+1&&footStarts==feet&&packStops[0]==ends+1);
        frame.pos={};Fx::fx.lastPos={};
        flight.current=State::BoostExit;update();assert(Fx::fx.brake.live()&&footStarts>footStops);
        flight.current=State::Brake;update();flight.current=State::AirStop;
        for(int i=0;i<fps;i++)update();
        assert(footStarts==footStops&&flight.air&&Fx::fx.stops==1&&!Fx::fx.brake.live());
        flight.current=State::FlightNormal;frame.actual={0,50,0};input.y=1;
        altitude=1.5f;before=particles;update();assert(particles==before);
        input.y=0;flight.current=State::Boost;frame.actual={0,165,0};
        altitude=1.5f;fxWater=true;waterLevel=-2;update();
        assert(is(selectedAsset,Fx::pack)&&is(lastParticle,"thunderclap_dust"));
        waterLevel=-1;now+=110;update();assert(Fx::fx.spray.id==17);
        assert(!Fx::fx.landings[3]);fxWater=false;
    }
    packReady=false;Fx::reset();flight.current=State::FlightNormal;input.y=1;
    fxWater=true;waterLevel=-1;altitude=10;frame.actual={0,45,0};dt=.016f;
    triangles=0;
    for(int i=0;i<8;i++){now+=16;frame.pos=frame.pos+frame.actual*dt;Fx::tick();}
    assert(!triangles&&Fx::fx.wakePower>0&&!Fx::fx.spray.id);
    float low=Fx::fx.wakePower;
    flight.current=State::SuperBoost;frame.actual={0,310,0};now+=16;frame.pos=frame.pos+frame.actual*dt;Fx::tick();
    assert(Fx::fx.wakePower>low);
    altitude=.6f;now+=16;Fx::tick();assert(!Fx::fx.wakePower);
    altitude=12;waterLevel=-8;now+=16;Fx::tick();assert(!Fx::fx.wakePower);
    packReady=true;waterLevel=2;now+=200;Fx::crossing(true,false);
    assert(Fx::fx.submerged&&is(lastParticle,"water_rev"));
    waterLevel=-2;now+=200;Fx::crossing(true,false);
    assert(!Fx::fx.submerged&&is(selectedAsset,Fx::pack));
    packReady=false;fxWater=false;input.y=0;frame.pos={};
    puts("PASS water wake on W, speed scaling, bridge and altitude cutoff");
    Fx::reset();triangles=peakOpacity=0;
    Fx::superboost(true,up,400);
    assert(!Fx::fx.ring.id&&!triangles);
    now+=80;Fx::superboost(true,up,400);assert(!triangles);triangles=0;
    Fx::reset();packReady=true;Fx::loadVapor();Fx::superboost(true,up,400);
    assert(!triangles);
    now+=29;Fx::superboost(true,up,400);assert(!Fx::fx.echo.id);
    ++now;Fx::superboost(true,up,400);assert(Fx::fx.echo.id);
    assert(Fx::fx.ring.id);Fx::superboost(false,up,100);
    assert(Fx::fx.ring.id);
    now+=410;Fx::superboost(false,up,100);
    assert(!Fx::fx.ring.id&&packStarts[0]==packStops[0]);
    packReady=false;frame.cam=oldCam;frame.dir=oldDir;
    flight={};altitude=1;frame.actual={};Fx::reset();
    auto floor=Fx::below(frame.pos,3);
    auto hit=[&](Fx::Landing kind,float speed){
        Fx::events.contact={kind,floor,speed,up*(-speed)};Fx::tick();
    };
    int soil=soilHits;hit(Fx::Landing::Hard,110);assert(soilHits==soil+1);
    assert(Fx::fx.slam.pulse.live()&&Fx::fx.cracks.live()&&Fx::fx.segments>0);
    assert(Fx::fx.slam.pulse.size==14);
    now+=5000;Fx::tick();assert(!Fx::fx.cracks.live());
    before=particles;hit(Fx::Landing::Soft,2);Fx::tick();
    assert(particles==before+2&&soilHits==soil+2&&!Fx::fx.slam.pulse.live());
    altitude=.4f;Fx::events.running=true;Fx::events.along={0,1,0};Fx::tick();
    assert(Fx::fx.prints[0].live()&&is(lastParticle,"ped_foot_dusty"));
    Timer sparks{};before=particles;
    Fx::hotMetal({},1,sparks);Fx::hotMetal({},1,sparks);
    assert(particles==before+1&&is(lastParticle,"sp_foundry_sparks"));
    Fx::reset();assets=false;before=particles;hit(Fx::Landing::Hard,90);
    assert(Fx::fx.cloud.live());
    assets=true;now+=120;Fx::tick();assert(particles==before&&!Fx::fx.slam.pulse.live());
    for(auto mode:{Fx::Landing::Hard,Fx::Landing::Normal,Fx::Landing::Soft}){
        Fx::reset();particleOK=false;triangles=0;
        hit(mode,40);
        assert(triangles>=352&&Fx::fx.cloud.live()&&!Fx::fx.slam.pulse.live());
        now+=120;triangles=0;Fx::tick();assert(triangles>=352);
        now+=5000;triangles=0;Fx::tick();assert(!triangles&&!Fx::fx.cloud.live());
    }
    particleOK=true;
    puts("PASS independent landing geometry on rejected particle native, expiry and reset");
    surfaceStatus=1;assert(!Fx::below(frame.pos,3).valid);surfaceStatus=2;
    Fx::reset();auto options=cfg.Effects;
    cfg.Effects.MaxParticleBurstsPerSecond=6;cfg.Effects.MaxParticleBurstsPerFrame=2;
    Fx::Budget budget{};before=particles;
    for(int f=0;f<10;f++){
        now+=50;budget.begin();
        for(int i=0;i<20;i++)budget.emit("ent_dst_dust",{},1,true);
        assert(budget.used<=2);
    }
    assert(particles==before+6);
    now+=1001;budget.begin();assert(budget.count==0);
    supportObject=22;altitude=1;Fx::reset();
    floor=Fx::below(frame.pos,3);hit(Fx::Landing::Hard,90);
    assert(!Fx::fx.cracks.live()&&Fx::fx.slam.pulse.live());supportObject=0;
    for(int i=0;i<4;i++){
        fxGrass=i==0;surfaceMaterial=i==1?0:1001;supportObject=i==2?33:0;
        fxWater=i==3;waterLevel=-.6f;
        floor=Fx::solidBelow(frame.pos,3);
        Fx::Landing modes[]={Fx::Landing::Soft,Fx::Landing::Normal,Fx::Landing::Hard};
        for(auto mode:modes){
            Fx::reset();before=particles;soil=soilHits;hit(mode,mode==Fx::Landing::Hard?90:2);
            assert(particles>before&&soilHits==soil);
            assert(Fx::fx.cracks.live()==(!fxWater&&mode!=Fx::Landing::Soft));
            if(Fx::fx.cracks.live())assert(Fx::fx.segments>0);
            if(fxWater)assert(is(lastParticle,"water_splash_ped_wade"));
        }
    }
    Fx::reset();flight.air=true;flight.current=State::LandingPrepare;
    flight.ground={};before=particles;Fx::tick();Fx::tick();
    assert(particles==before+1&&Fx::fx.ripple.live()&&flight.air&&!Fx::fx.landings[3]);
    flight={};fxWater=false;
    puts("PASS contact effects on vehicle, grass, unknown surface, solid object and water");
    Fx::reset();cfg.Effects={};
    Fx::events.launch=true;Fx::events.running=true;
    base=lines;before=particles;hit(Fx::Landing::Soft,2);
    assert(lines==base&&particles==before&&!Fx::fx.prints[0].live());
    assert(shots==bullets&&expl==explosions&&anim==plays);
    cfg.Effects=options;
    puts("PASS surface selection, bridge, wake, particle pressure waves, brake, expiry, reset, no extra shots or explosions");
}
