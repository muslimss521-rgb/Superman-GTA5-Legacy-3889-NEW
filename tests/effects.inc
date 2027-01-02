{
    Fx::reset();flight={};frame.pos={};
    auto shippedEffects=cfg.Effects;
    assert(!cfg.Effects.BoostBodyCloud&&cfg.Effects.LegTrails);
    // Keep regression coverage for explicitly enabled legacy layers.
    cfg.Effects.BoostBodyCloud=true;cfg.Effects.LegTrails=false;cfg.Effects.CloudRing=false;
    cfg.Effects.ScreenFlightFx=0;
    V oldCam=frame.cam,oldDir=frame.dir;
    frame.cam={0,-7,1};frame.dir={0,1,0};frame.actual={};frame.right={1,0,0};altitude=1;
    int before=particles,shots=bullets,expl=explosions,anim=plays;
    packReady=true;Fx::events.launch=true;Fx::tick();Fx::tick();
    assert(particles==before+1&&Fx::fx.launch.pulse.live());
    now+=500;Fx::tick();flight.air=true;flight.current=State::HoverIdle;
    fxGrass=true;Fx::tick();assert(is(selectedAsset,Fx::pack)&&is(lastParticle,"bw_gust"));
    fxGrass=false;fxWater=true;now+=330;Fx::tick();Fx::tick();
    assert(is(selectedAsset,Fx::pack)&&is(lastParticle,"bw_splash"));
    fxWater=false;now+=500;Fx::tick();Fx::tick();assert(is(selectedAsset,Fx::pack)&&is(lastParticle,"bw_gust"));
    frame.actual={0,42,0};flight.current=State::FlightNormal;altitude=20;
    assert(cfg.Effects.HandTrailAlpha==.68f&&cfg.Effects.FootTrailAlpha==1);
    cfg.Effects.HandTrailAlpha=0; // feet-only profile
    assert(cfg.Effects.FootTrailOuterAlpha==.55f&&cfg.Effects.FootTrailInnerAlpha==1.f);
    assert(cfg.Effects.FootTrailInnerScale==.5f);
    auto bothLayers=[](){
        auto& t=Fx::fx.trails;
        assert(t[0].id==13&&t[1].id==14&&t[2].id==21&&t[3].id==22);
        assert(!t[4].id&&!t[5].id);
        for(int side=0;side<2;side++){
            assert(footScale[side]>0&&fabs(innerScale[side]-.5f*footScale[side])<.001f);
            assert(trailOpacity[21+side]>0&&fabs(trailOpacity[13+side]-.55f*trailOpacity[21+side])<.001f);
        }
    };
    assert(cfg.Effects.BoostTrailAlpha==.55f&&cfg.Effects.AirTrailPedBone);
    int base=lines;input.y=1;Fx::tick();assert(lines==base&&!Fx::fx.trails[0].id&&!Fx::fx.trails[1].id);
    input.x=1;Fx::tick();assert(!Fx::fx.bend);input.x=0;
    frame.actual={30,30,0};Fx::tick();assert(!Fx::fx.bend&&lines==base);
    input.y=0;flight.current=State::Boost;frame.actual={0,42,0};Fx::tick();assert(Fx::fx.bend>0);
    assert(Fx::fx.trails[0].id==13&&Fx::fx.trails[1].id==14&&trailOpacity[13]>0);
    bothLayers();
    assert(Fx::fx.condensation.id==23&&cloudStarts==cloudStops+1);
    expiredLoop=23;now+=16;Fx::tick();assert(!expiredLoop&&Fx::fx.condensation.id==23);
    cfg.Effects.CloudAlpha=0;Fx::tick();assert(!Fx::fx.condensation.id);
    cfg.Effects.CloudAlpha=.48f;Fx::tick();assert(Fx::fx.condensation.id==23);
    Fx::reset();packReady=false;assert(cloudStarts==cloudStops);
    puts("PASS BW60 independent back cloud, restart after lost handle and cleanup");
    int initialFeet=packFeet,initialPed=pedCalls,initialWhite=whiteTrails;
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
    assert(Fx::fx.custom&&packFeet==initialFeet+4&&footStops==priorStops&&!triangles);
    cfg.Effects.BoostTrailAlpha=0;
    cfg.Effects.DebugFx=true;
    flight.current=State::SuperBoost;frame.actual={0,400,0};
    frame.eye=frame.pos+V{0,.68f,.12f};
    triangles=screenRects=0;now+=16;Fx::tick();
    assert(strstr(trailStatus,"Trails 4/4  Feet 2/2")&&strstr(trailDetail,"Outer 13/14  Inner 21/22  Hands 0/0"));
    cfg.Effects.DebugFx=false;
    auto together=[](){
        assert(Fx::fx.ring.id==15&&Fx::fx.echo.id==16&&Fx::fx.slowWave.id==18);
        for(int i:{1,3}){
            assert(waveStart[i]==waveStart[0]);
            assert((wavePosition[i]-wavePosition[0]).length()<.001f);
        }
    };
    together();
    assert(waveStart[0]==now&&waveScale[1]==1&&waveScale[3]==1&&!triangles);
    assert((Fx::fx.sonic.origin-frame.eye).length()<.001f);
    bothLayers();
    assert(cfg.Effects.VaporOpacity==.78f);
    for(int id:{21,22})assert(trailOpacity[id]>.72f&&trailOpacity[id]<=.78f);
    assert(trailOpacity[15]==.78f&&trailOpacity[23]>.31f&&trailOpacity[23]<.38f);
    float oldFoot=trailOpacity[21],oldMist=trailOpacity[23];
    now+=120;Fx::tick();together();assert(!screenRects);
    assert(oldFoot!=trailOpacity[21]&&oldMist!=trailOpacity[23]&&trailOpacity[15]<.78f);
    assert(!Screen::last.mist&&!Screen::last.ring&&!Screen::last.foot[0].inner);
    puts("PASS BW62 vapor opacity, evolving native mist and heel density, independent lenses");
    now+=129;Fx::tick();together();assert(waveScale[1]>1&&waveScale[1]==waveScale[3]);
    ++now;Fx::tick();assert(!Fx::fx.echo.id&&Fx::fx.slowWave.id);
    for(int i=0;i<6;i++){
        frame.pos.y+=6.4f;frame.eye.y+=6.4f;frame.cam.y+=6.4f;now+=16;Fx::tick();
        if(Fx::fx.sonic.origin.y>=frame.cam.y)assert(trailOpacity[15]>.63f&&trailOpacity[15]<=.78f);
    }
    assert(Fx::fx.ring.id&&Fx::fx.sonic.origin.y<frame.cam.y&&!screenRects);
    assert((Fx::fx.sonic.origin-frame.pos).y < -3.5f);
    now+=4;Fx::tick();assert(!Fx::fx.ring.id&&Fx::fx.slowWave.id);
    now+=399;Fx::tick();assert(Fx::fx.slowWave.id);
    ++now;Fx::tick();assert(!Fx::fx.slowWave.id);
    cfg.Effects.ScreenFlightFx=1;
    puts("PASS same-frame ring and refraction starts with 350/250/750 ms lifetimes");
    frame.pos={};frame.eye={};frame.cam={0,-7,1};Fx::fx.lastPos={};
    for(int i:{0,1,3})assert(packStarts[i]==1&&packStops[i]==1);
    assert(packFeet==initialFeet+4&&mistStarts==beforeMist&&pedCalls==initialPed+4&&whiteTrails==initialWhite+4&&!triangles);
    assert(Fx::fx.lastAlpha==1.f);
    ankleWidth=.29f;now+=16;Fx::tick();
    bothLayers();assert(packFeet==initialFeet+4&&pedCalls==initialPed+4);
    puts("PASS persistent bone attachments without manual foot offsets");
    int priorEntity=entityCalls;
    rejectPed=true;Fx::stopTrails();now+=16;Fx::tick();
    assert(pedCalls==initialPed+8&&entityCalls==priorEntity+4&&whiteTrails==initialWhite+8);
    assert(Fx::fx.trails[0].id==13&&Fx::fx.trails[1].id==14);
    rejectPed=false;
    Fx::fadeTrails();now+=90;Fx::fadeTrails();
    bothLayers();assert(trailOpacity[21]==.5f*Fx::limbAlpha(2)&&trailOpacity[22]==.5f*Fx::limbAlpha(3));
    now+=90;Fx::fadeTrails();
    for(auto& trail:Fx::fx.trails)assert(!trail.id);
    puts("PASS two white layers per foot, diagnostics, bone fallback, shared fade and no airborne polygons");
    {
        int started=footStarts,stopped=footStops;
        auto options=cfg.Effects;
        cfg.Effects.BoostTrailAlpha=.55f;
        duplicateLeftFoot=true;
        Fx::boost(300,false);
        assert(footStarts==started+3&&footStops==stopped&&!Fx::fx.trails[2].id);
        assert(Fx::fx.failedStarts==1&&footScale[0]==4.f&&innerScale[1]==2.f);
        duplicateLeftFoot=false;
        now+=49;Fx::boost(300,false);assert(footStarts==started+3);
        now++;Fx::boost(300,false);bothLayers();
        assert(footStarts==started+4&&footStops==stopped&&trailOpacity[21]==.55f*Fx::limbAlpha(2));
        Fx::boost(750,true);bothLayers();
        assert(footStarts==started+4&&innerScale[0]==3.f&&trailOpacity[21]==Fx::limbAlpha(2));
        expiredLoop=22;Fx::boost(750,true);bothLayers();
        assert(footStarts==started+5&&footStops==stopped+1);
        assert(!Fx::fx.lostFeet[0]&&Fx::fx.lostFeet[1]==1);
        cfg.Effects.FootTrailInnerScale=.25f;
        cfg.Effects.FootTrailAlpha=.5f;Fx::boost(750,true);
        assert(footScale[0]==6.f&&innerScale[0]==1.5f&&trailOpacity[22]==Fx::limbAlpha(3));
        cfg.Effects.FootTrailInnerAlpha=0;Fx::boost(750,true);
        assert(footStops==stopped+3&&attached[13]&&attached[14]&&!attached[21]&&!attached[22]);
        cfg.Effects.FootTrailAlpha=0;cfg.Effects.HandTrailAlpha=.7f;Fx::boost(750,true);
        assert(!attached[13]&&!attached[14]&&attached[19]&&attached[20]);
        Fx::stopTrails();assert(footStarts==footStops);
        cfg.Effects=options;
        puts("PASS independent inner retry, duplicate handle guard, mode change, optional hands and layer controls");
    }
    fxWater=true;waterLevel=-1;altitude=10;
    now+=16;Fx::tick();now+=16;Fx::tick();assert(packStarts[2]==1);
    altitude=.6f;now+=16;Fx::tick();assert(packStops[2]==1);
    fxWater=false;altitude=20;Fx::reset();
    assert(footStarts==footStops);
    packAccept=false;triangles=0;now+=16;Fx::tick();now+=95;Fx::tick();
    assert(!Fx::fx.ring.id&&!Fx::fx.trails[0].id&&!triangles);
    assert(Fx::fx.failedStarts&&mistStarts==beforeMist);
    assert(strstr(trailStatus,"YPT loaded  Trails 0/4")&&strstr(trailStatus,"Ring 0  Lens 2/2  DX11"));
    assert(Screen::last.ring>0&&Screen::last.fast>0&&Screen::last.slow>0);
    assert(Screen::last.foot[0].inner>0&&Screen::last.foot[1].outer>0);
    assert(!screenRects&&!triangles);
    puts("PASS BW61 all game handles rejected, same-frame mask fallback without GTA primitives");
    Fx::reset();packAccept=true;cfg.Effects.ScreenFlightFx=0;
    cfg.Effects.AirDistortion=false;
    now+=16;Fx::tick();now+=100;Fx::tick();
    assert(Fx::fx.ring.id&&!Fx::fx.echo.id&&!Fx::fx.slowWave.id&&packStarts[1]==1&&packStarts[3]==1);
    Fx::reset();assert(packStops[0]==packStarts[0]&&footStarts==footStops);
    cfg.Effects.AirDistortion=true;
    flight.current=State::Boost;frame.actual={0,300,0};triangles=0;
    now+=16;Fx::tick();assert(!Fx::fx.trails[0].id&&!Fx::fx.trails[1].id);
    flight.current=State::SuperBoost;frame.actual={0,750,0};
    now+=16;Fx::tick();int stableFeet=footStarts;
    bothLayers();assert(footScale[0]==6.f&&innerScale[0]==3.f);
    for(int i=0;i<20;i++){now+=25;frame.pos.y+=18.75f;Fx::tick();}
    assert(!triangles&&footStarts==stableFeet&&!Fx::fx.ring.id);
    flight.current=State::BoostExit;now+=25;Fx::tick();
    for(int i=0;i<16;i++){now+=25;Fx::tick();}
    assert(footStops==footStarts);
    frame.pos={};Fx::reset();
    puts("PASS BW48 default boost to 2700 km/h, stable emitters at 40 FPS and fade");
    {
        auto saved=frame;
        auto options=cfg.Effects;
        cfg.Effects.BoostTrailAlpha=.55f;
        for(bool super:{false,true}){
            Fx::reset();
            flight.current=super?State::SuperBoost:State::Boost;
            float target=super?750.f:300.f,physical=524.f/3.6f;
            frame.pos={};frame.actual=frame.dir*physical;
            now+=16;Fx::tick();
            int starts=footStarts,stops=footStops;
            // Hold the reported speed at the simulated cap while the true
            // distance alternates between short and long corrected frames.
            for(int fps:{30,144,60,90,120,30,30,30}){
                dt=1.f/fps;now+=Time(1000.f/fps+.5f);
                frame.pos=frame.pos+frame.dir*(target*dt);
                Fx::tick(frame.dir*((target-physical)*dt));
                assert(!Fx::fx.fading&&footStarts==starts&&footStops==stops);
                bothLayers();for(float scale:footScale)assert(fabs(scale-Fx::trailScale(target))<.001f);
            }
            // Position still advances during a short velocity read dropout.
            frame.actual={};
            for(int i=0;i<4;i++){
                now+=33;frame.pos=frame.pos+frame.dir*(target*dt);Fx::tick();
                assert(!Fx::fx.fading&&footStarts==starts&&footStops==stops);
                bothLayers();for(float scale:footScale)assert(fabs(scale-Fx::trailScale(target))<.001f);
            }
            // An unrelated relocation must break the trail even on an assisted frame.
            frame.actual=frame.dir*physical;
            now+=33;frame.pos.x+=500;Fx::tick(frame.dir*((target-physical)*dt));
            assert(footStops==stops+4&&footStarts==starts+4);
            Fx::reset();assert(footStarts==footStops);
        }
        frame=saved;cfg.Effects=options;
        puts("PASS corrected foot trails at 1080/2700 km/h, mixed FPS, velocity loss and teleport reset");
    }
    for(int fps:{30,40,51,60,120,144})for(float range:{2.f,5.3f,7.f,12.f}){
        Fx::reset();dt=1.f/fps;flight.current=State::SuperBoost;
        frame.pos={};frame.dir={0,1,0};float velocity=fps==30?350.f:fps==51?703.33f:750.f;
        bool passed=false;float previous=0;
        for(int i=0;i*1000/fps<350;i++){
            now+=Time((i+1)*1000/fps-i*1000/fps);
            frame.pos.y+=velocity*dt;
            frame.cam=frame.pos-frame.dir*range;
            frame.eye=frame.pos+frame.dir*.65f;
            frame.actual=i==3?V{}:frame.dir*velocity;
            Fx::tick();
            assert(Fx::fx.ring.id&&Fx::fx.fronts==1&&!Fx::fx.fading);
            float depth=(Fx::fx.sonic.origin-frame.cam).dot(frame.dir);
            assert(ringScale>=previous&&ringScale<=2.801f);
            if(i==0){together();assert(waveStart[0]==now&&fabs(ringScale-1.45f)<.001f);}
            if(Fx::fx.echo.id)together();
            assert((wavePosition[3]-wavePosition[0]).length()<.001f);
            previous=ringScale;
            if(depth<0){passed=true;assert(ringScale>2.79f);}else assert(!passed&&trailOpacity[15]>.63f&&trailOpacity[15]<=.78f);
        }
        assert(passed);
        now+=90;Fx::tick();assert(!Fx::fx.ring.id);
    }
    puts("PASS translucent ring reaches the camera at 30-144 FPS, 2-12 m");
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
    cfg.Effects.ScreenFlightFx=1;
    packReady=false;flight.air=true;flight.current=State::SuperBoost;
    Fx::fx.preload.set(500);now+=16;Fx::tick();
    assert(!Fx::fx.custom&&!Fx::fx.ring.id&&!Fx::fx.trails[0].id&&mistStarts==beforeMist);
    assert(Screen::last.ring>0&&Screen::last.fast>0&&Screen::last.slow>0);
    packReady=true;now+=310;Fx::tick();
    assert(!Fx::fx.ring.id&&!Fx::fx.echo.id&&!Fx::fx.slowWave.id);
    assert(Screen::last.ring>0&&!Screen::last.fast&&Screen::last.slow>0);
    for(int i=0;i<4;i++){now+=100;Fx::tick();}
    now+=39;Fx::tick();assert(!Screen::last.ring&&Screen::last.slow>0);
    ++now;Fx::tick();assert(!Screen::last.live());
    cfg.Effects.ScreenFlightFx=0;
    puts("PASS late YPT readiness cannot replay a front behind the camera");
    Fx::reset();assert(mistStarts==mistStops);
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
        const auto cameraConfig=cfg.Camera;
        auto& cam=Fx::fx.chase;
        hitWorld=false;dt=.016f;float savedY=input.y;input.y=1;
        frame.aim({});frame.eye={0,0,.8f};
        float gameplayRange=4;
        auto cameraStep=[&](float speed){
            frame.actual=frame.dir*speed;
            frame.cam={-.4f,-gameplayRange,.4f};
            cam.update();
        };
        auto settle=[&](float speed){
            for(int i=0;i<270;i++)cameraStep(speed);
        };
        settle(0);
        assert(cam.id&&fabs(frame.cam.z-(.8f-.152f*float(tan(50*rad*.5f))))<.002f);
        assert(!chaseBlur&&!cam.vibration&&fabs(chaseFov-50)<.01f);
        flight.current=State::FlightNormal;settle(40);
        assert(fabs(chaseFov-51)<.01f&&fabs(cam.range-4.1f)<.01f&&fabs(cam.vibration-.0015f)<.00001f);
        flight.current=State::Boost;settle(40);
        assert(fabs(chaseFov-51)<.01f&&chaseBlur<.0001f);
        settle(200);assert(fabs(chaseFov-52.23077f)<.01f);
        gameplayRange=10;settle(300);
        assert(fabs(chaseFov-61.3333f)<.01f&&fabs(frame.cam.y+6.5f)<.01f&&chaseBlur>0);
        assert(fabs(cam.lift-.58585f)<.001f&&fabs(frame.cam.x-.34689f)<.001f);
        frame.eye={0,.72f,-.5f};
        settle(300);
        assert(fabs(cam.lift-.58585f)<.001f&&fabs(frame.cam.x-.34689f)<.001f);
        float boostBlur=chaseBlur;
        flight.current=State::SuperBoost;settle(300);
        assert(fabs(chaseFov-61.3333f)<.01f&&fabs(chaseBlur-boostBlur)<.0001f);
        settle(450);
        assert(fabs(chaseFov-74.5f)<.01f&&chaseBlur>boostBlur&&chaseBlur<.28f);
        input.down[HeatVision]=true;gameplayRange=23;settle(750);
        assert(cam.id&&fabs(chaseFov-80)<.01f&&fabs(frame.cam.y+7.4f)<.01f);
        assert(fabs(cam.lift-.94382f)<.001f&&fabs(frame.cam.x-.55884f)<.001f);
        assert(fabs(chaseBlur-.28f)<.0001f&&fabs(cam.vibration-.009f)<.00001f);
        cameraStep(0);
        assert(fabs(chaseFov-80)<.01f&&fabs(frame.cam.y+7.4f)<.01f);
        input.down[HeatVision]=false;
        // Express the offset in frame heights, relative to the reticle.
        // Look almost straight up and down and cross the yaw seam.
        for(float pitch:{-87.f,0.f,87.f})for(float yaw:{-179.f,179.f,67.f}){
            for(int n=0;n<65;++n){
                frame.aim({pitch,0,yaw});
                cameraStep(750);
            }
            V offset=frame.cam-frame.pos;
            assert(fabs(offset.dot(frame.dir)+7.4f)<.001f&&offset.dot(frame.right)>.55f);
            for(float ratio:{1.33333f,1.77778f,2.4f}){
                Fx::FlightView shot{ratio,.5f/float(tan(chaseFov*rad*.5f))};
                float x=0,y=0;
                assert(shot.point(frame.pos,x,y));
                assert(fabs((.5f-x)*ratio-.045f)<.0002f&&fabs(y-.576f)<.001f);
            }
        }
        cfg.Camera.FastFrameSide=0;cfg.Camera.FastFrameDrop=0;
        for(int n=0;n<120;++n){frame.aim({});cameraStep(750);}
        assert(fabs(frame.cam.x)<.001f&&fabs(cam.lift-1)<.001f);
        cfg.Camera=cameraConfig;settle(750);
        puts("PASS BW64 right shoulder framing at 4:3, 16:9 and ultrawide through steep pitch and yaw wrap");
        V cameraDelta=frame.cam-frame.pos;
        V correction=frame.dir*13.8f;
        frame.pos=frame.pos+correction;
        cam.syncMotion(correction);
        assert((frame.cam-frame.pos-cameraDelta).length()<.001f);
        frame.pos=frame.pos-correction;
        cam.syncMotion(correction*(-1.f));
        for(int fps:{30,60,90,120,144}){
            dt=1.f/fps;
            flight.current=State::SuperBoost;
            for(int i=0;i<fps/6;i++)cameraStep(600);
            float partial=chaseFov,partialRange=cam.range;
            flight.current=State::BoostExit;cameraStep(520);
            assert(chaseFov<=partial&&cam.range<=partialRange);
            flight.current=State::SuperBoost;
            for(int i=0;i<4*fps;i++)cameraStep(3000);
            assert(chaseFov<=80&&chaseFov>79.99f&&fabs(cam.range-10.f)<.001f);
            cameraStep(0);assert(cam.speed==3000);
            for(int i=0;i<fps/5;i++)cameraStep(0);
            assert(!cam.speed&&chaseFov<79&&chaseBlur<.15f);
            for(int i=0;i<4*fps;i++)cameraStep(750);
            flight.current=State::BoostExit;
            for(int i=0;i<5*fps;i++){
                float viewBefore=chaseFov,rangeBefore=cam.range,blurBefore=chaseBlur;
                cameraStep(i<fps/2?750*(1-2.f*i/fps):0);
                assert(chaseFov<=viewBefore+.0001f&&cam.range<=rangeBefore+.0001f&&chaseBlur<=blurBefore+.0001f);
            }
            assert(fabs(chaseFov-50)<.01f&&fabs(cam.range-3.8f)<.001f&&chaseBlur<.0001f&&cam.vibration<.00001f);
        }
        dt=.016f;flight.current=State::SuperBoost;
        cfg.Camera.Vibration=cfg.Camera.SpeedFovGain=cfg.Camera.BoostBlur=0;
        settle(750);
        assert(fabs(chaseFov-55)<.01f&&chaseBlur<.0001f&&cam.vibration<.00001f);
        cfg.Camera=cameraConfig;
        input.down[Telescope]=true;cam.update();assert(!cam.id&&!cam.speed&&!cam.view);
        input.down[Telescope]=false;input.y=savedY;hitWorld=true;frame=saved;flight.current=State::Grounded;
        puts("PASS measured camera FOV, distance, shake, blur, dropout, braking at 30-144 FPS, aim and telescope");
    }
    packReady=true;Fx::loadVapor();assert(Fx::fx.custom);
    Fx::superboost(true,up,350);
    Fx::superboost(true,up,340);Fx::superboost(true,up,350);
    assert(Fx::fx.fronts==1);
    now+=910;Fx::superboost(true,up,310);Fx::superboost(true,up,350);
    assert(Fx::fx.fronts==2);
    now+=230;Fx::superboost(true,up,400);
    assert((Fx::fx.sonic.origin-frame.pos).dot(up)<0);
    now+=90;Fx::superboost(true,up,400);
    V detached=Fx::fx.sonic.origin;
    frame.pos.y+=12;now+=20;Fx::superboost(true,up,400);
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
        together();assert(waveStart[0]==now&&!triangles&&Fx::fx.wind==2);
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
        assert(is(selectedAsset,Fx::pack)&&is(lastParticle,"bw_gust"));
        waterLevel=-1;now+=110;update();assert(Fx::fx.spray.id==17);
        assert(!Fx::fx.landings[3]);fxWater=false;
    }
    packReady=false;Fx::reset();flight.current=State::FlightNormal;input.y=1;
    assert(cfg.Effects.WaterMaxHeight==5.f&&cfg.Effects.WaterMinSpeed==12.f);
    fxWater=true;waterLevel=-5;altitude=10;frame.actual={0,11,0};dt=.016f;
    triangles=0;
    for(int i=0;i<8;i++){now+=16;frame.pos=frame.pos+frame.actual*dt;Fx::tick();}
    assert(!triangles&&!Fx::fx.wakePower&&!Fx::fx.spray.id);
    frame.actual={0,12,0};now+=16;Fx::tick();
    assert(Fx::fx.wakePower>0&&!Fx::fx.spray.id);
    float low=Fx::fx.wakePower;
    flight.current=State::SuperBoost;frame.actual={0,310,0};now+=16;frame.pos=frame.pos+frame.actual*dt;Fx::tick();
    assert(Fx::fx.wakePower>low);
    float peak=Fx::fx.wakePower;
    frame.actual={0,200,0};now+=16;Fx::tick();assert(Fx::fx.wakePower==peak);
    assert(fabs(peak-.1f)<.001f);
    waterLevel=-5.001f;now+=16;Fx::tick();assert(!Fx::fx.wakePower);
    waterLevel=-2;now+=16;Fx::tick();
    int pressureBefore=waterEdits;
    now+=16;frame.pos.y+=12;Fx::tick();
    assert(waterEdits==pressureBefore+3&&Fx::fx.wakePower>peak);
    assert(lastWaterHeight<waterLevel&&lastWaterHeight>waterLevel-.2f);
    waterLevel=-.5f;now+=16;Fx::tick();assert(Fx::fx.wakePower>peak);
    waterLevel=-5;
    pressureBefore=waterEdits;
    altitude=.6f;now+=16;Fx::tick();assert(!Fx::fx.wakePower&&pressureBefore==waterEdits);
    altitude=12;waterLevel=-8;now+=16;Fx::tick();assert(!Fx::fx.wakePower);
    packReady=true;waterLevel=2;now+=200;Fx::crossing(true,false);
    assert(Fx::fx.submerged&&is(lastParticle,"bw_splash"));
    waterLevel=-2;now+=200;Fx::crossing(true,false);
    assert(!Fx::fx.submerged&&is(selectedAsset,Fx::pack));
    Fx::reset();frame.pos={};flight.current=State::HoverIdle;input.y=0;
    frame.actual={};waterLevel=-5.01f;before=particles;now+=300;Fx::tick();
    assert(particles==before);
    waterLevel=-5.f;now+=16;Fx::tick();
    assert(particles==before+1&&is(lastParticle,"bw_splash")&&!Fx::fx.spray.id);
    input.y=1;
    for(float speed:{40.f,300.f,750.f}){
        flight.current=speed<100?State::FlightNormal:speed<500?State::Boost:State::SuperBoost;
        frame.actual={0,speed,0};
        int startsBefore=packStarts[2],endsBefore=packStops[2];
        waterLevel=-5.001f;now+=16;Fx::tick();assert(!Fx::fx.spray.id);
        waterLevel=-5;now+=16;Fx::tick();
        assert(Fx::fx.spray.id==17&&Fx::fx.wakePower>0&&packStarts[2]==startsBefore+1);
        assert(fabs(wavePosition[2].z+4.945f)<.001f);
        float atEdge=Fx::fx.wakePower,power=atEdge,scale=waveScale[2],alpha=trailOpacity[17];
        float depth=waterLevel-lastWaterHeight,radius=lastWaterRadius;
        for(float gap:{4.f,3.f,2.f,1.f,.45f,0.f}){
            waterLevel=-gap;now+=16;Fx::tick();
            assert(Fx::fx.wakePower>power&&packStarts[2]==startsBefore+1);
            assert(waveScale[2]>scale&&trailOpacity[17]>alpha);
            assert(waterLevel-lastWaterHeight>depth&&lastWaterRadius>radius);
            assert(fabs(waterLevel-lastWaterHeight-.26f*Fx::fx.wakePower)<.00001f);
            power=Fx::fx.wakePower;scale=waveScale[2];alpha=trailOpacity[17];
            depth=waterLevel-lastWaterHeight;radius=lastWaterRadius;
        }
        assert(fabs(power-10*atEdge)<.0001f);
        waterLevel=-5.001f;now+=16;Fx::tick();
        assert(!Fx::fx.spray.id&&!Fx::fx.wakePower&&packStops[2]==endsBefore+1);
    }
    assert(!Fx::waterProximity(-.001f)&&!Fx::waterProximity(5.001f));
    assert(fabs(Fx::waterProximity(2.5f)-.55f)<.0001f);
    cfg.Effects.WaterDepression=0;
    pressureBefore=waterEdits;waterLevel=-2;now+=16;Fx::tick();
    assert(waterEdits==pressureBefore&&Fx::fx.spray.id);
    cfg.Effects.WaterDepression=.26f;
    // Sample the actual crest for the threshold, but displace water relative
    // to the still surface so the resulting depression cannot accumulate.
    waterLevel=-5.4f;waveOffset=.5f;now+=16;Fx::tick();
    assert(Fx::fx.wakePower>0&&fabs(Fx::fx.lastGap-4.9f)<.001f&&lastWaterHeight<waterLevel);
    waveOffset=0;now+=16;Fx::tick();assert(!Fx::fx.wakePower);
    waterLevel=-5;cfg.Effects.WaterMaxHeight=0;now+=16;Fx::tick();
    assert(!Fx::fx.wakePower&&!Fx::fx.spray.id);
    cfg.Effects.WaterMaxHeight=5;
    packReady=false;fxWater=false;input.y=0;frame.pos={};
    puts("PASS BW69 wave surface cutoff at 5.000 m, no wake at 5.001 m, hover, cruise, boosts, bridge and submersion");
    Fx::reset();triangles=peakOpacity=0;
    Fx::superboost(true,up,400);
    assert(!Fx::fx.ring.id&&!triangles);
    now+=80;Fx::superboost(true,up,400);assert(!triangles);triangles=0;
    Fx::reset();packReady=true;Fx::loadVapor();
    cfg.Effects.RingDelayMs=30;
    Fx::superboost(true,up,400);
    assert(!triangles&&!Fx::fx.ring.id&&!Fx::fx.echo.id&&!Fx::fx.slowWave.id);
    now+=29;Fx::superboost(true,up,400);
    assert(!Fx::fx.ring.id&&!Fx::fx.echo.id&&!Fx::fx.slowWave.id);
    rejectWave=0;
    ++now;Fx::superboost(true,up,400);
    assert(!Fx::fx.ring.id&&Fx::fx.echo.id&&Fx::fx.slowWave.id);
    assert(waveStart[1]==now&&waveStart[3]==now);
    Fx::screenFlight(true);
    assert(!Screen::last.live());
    rejectWave=-1;
    now+=50;Fx::superboost(true,up,400);
    assert(waveStart[0]==now&&waveStart[1]+50==now&&waveStart[3]+50==now);
    assert(Fx::fx.waveClock.start==now-50);
    Fx::superboost(false,up,100);Fx::screenFlight(true);
    assert(Fx::fx.ring.id&&Fx::fx.echo.id&&Fx::fx.slowWave.id&&!Screen::last.live());
    now+=410;Fx::superboost(false,up,100);
    assert(!Fx::fx.ring.id&&!Fx::fx.echo.id&&Fx::fx.slowWave.id&&packStarts[0]==packStops[0]);
    now+=340;Fx::superboost(false,up,100);
    assert(!Fx::fx.slowWave.id);
    cfg.Effects.RingDelayMs=0;
    puts("PASS BW61 rejected ring never blocks either refraction, no duplicate on recovery");
    {
        auto saved=frame;
        Fx::reset();Fx::loadVapor();
        frame.dir={0,1,0};frame.cam={.48f,-5.3f,-.2f};
        V turn={.5f,.8660254f,0};frame.eye=turn*.65f;
        Fx::fx.chase.id=27;Fx::fx.chase.view=80;
        rejectWave=1;Fx::superboost(true,turn,750);
        assert(Fx::fx.ring.id&&!Fx::fx.echo.id&&Fx::fx.slowWave.id);
        rejectWave=-1;
        int rings=packStarts[0],slowStarts=packStarts[3];
        now+=50;Fx::superboost(true,turn,750);
        assert(Fx::fx.echo.id&&packStarts[0]==rings&&packStarts[3]==slowStarts);
        assert((wavePosition[0]-wavePosition[1]).length()<.001f);
        now+=200;Fx::superboost(true,turn,750);
        assert(!Fx::fx.echo.id&&Fx::fx.ring.id&&Fx::fx.slowWave.id);
        now+=45;Fx::superboost(true,turn,750);
        V atCamera=Fx::fx.sonic.origin-frame.cam;
        assert(atCamera.y<0&&fabs(atCamera.x)<.001f&&fabs(atCamera.z)<.001f);
        assert((wavePosition[0]-wavePosition[3]).length()<.001f);
        assert(fabs(waveScale[3]-1.25f*tan(40*rad)/tan(27.5f*rad))<.001f);
        Fx::clearWave();
        assert(!Fx::fx.waveClock.started&&!Fx::fx.ring.id&&!Fx::fx.echo.id&&!Fx::fx.slowWave.id);
        frame=saved;
        puts("PASS missing layer recovers on the original timeline, turn and wide FOV stay centred");
    }
    {
        auto saved=frame;
        auto options=cfg.Effects;
        auto state=flight.current;
        bool oldFlightTest=isFlightTest;
        float oldDt=dt;
        isFlightTest=true;
        packReady=packAccept=true;flight.current=State::SuperBoost;
        frame.dir={0,1,0};frame.right={1,0,0};frame.vertical=up;
        frame.pos={0,0,40};frame.actual={0,710,0};
        cfg.Effects.BoostTrailAlpha=.55f;
        for(int fps:{30,47,60,120}){
            Fx::reset();dt=1.f/fps;
            cfg.Effects.ScreenFlightFx=1;
            packAccept=false;
            Fx::fx.chase.id=27;Fx::fx.chase.view=80;
            Time start=now;
            for(int i=0;i<fps;++i){
                now=start+i*1000/fps;
                frame.pos.y+=710*dt;frame.cam=frame.pos+V{.48f,-5.3f,-.2f};
                boneLag=i%2==0?0:450.f*dt;
                Fx::tick({0,boneLag,0});
                boneLag=0;
                auto& p=Screen::last;
                assert(p.foot[0].x<p.foot[1].x&&p.foot[0].dx<p.foot[1].dx);
                assert(p.foot[0].inner>.72f&&p.foot[0].inner<=.78f&&p.foot[1].outer>0);
                assert(p.mist>.31f&&p.mist<.38f&&p.mistRadius>.05f&&p.mistX<.5f);
                assert(p.ring<=.78f);
                assert((p.ring>0)==(now-start<350));
                assert((p.fast>0)==(now-start<250));
                assert((p.slow>0)==(now-start<750));
            }
            packAccept=true;now+=60;Fx::tick();
            assert(!Screen::last.foot[0].inner);
            // The cloud has an independent 250 ms retry window.
            assert(bool(Fx::fx.condensation.id)!=(Screen::last.mist>0));
            now+=200;Fx::tick();
            assert(Fx::fx.condensation.id&&!Screen::last.live());
            cfg.Effects.ScreenFlightFx=2;now+=16;Fx::tick();
            assert(!Fx::fx.trails[0].id&&Screen::last.foot[0].inner>0);
            assert(!Fx::fx.condensation.id&&Screen::last.mist>0);
            flight.current=State::BoostExit;now+=16;Fx::tick();now+=90;Fx::tick();
            assert(fabs(Screen::last.foot[0].inner-.5f*Fx::limbAlpha(2))<.001f);
            now+=91;Fx::tick();assert(!Screen::last.live());
            flight.current=State::SuperBoost;
        }
        Fx::reset();packReady=false;cfg.Effects.VaporOpacity=0;
        now+=16;Fx::tick();
        assert(Screen::last.fast>0&&Screen::last.slow>0);
        assert(!Screen::last.ring&&!Screen::last.mist&&!Screen::last.foot[0].inner);
        cfg.Effects.VaporOpacity=.78f;
        Fx::reset();cfg.Effects.ScreenFlightFx=0;
        now+=16;Fx::tick();assert(!Screen::last.live());
        cfg.Effects.ScreenFlightFx=1;cfg.Effects.AirDistortion=false;
        now+=16;Fx::tick();assert(Screen::last.ring>0&&!Screen::last.fast&&!Screen::last.slow);
        Screen::supported=false;now+=16;Fx::tick();assert(!Screen::last.live());
        Screen::supported=true;now+=16;Fx::tick();assert(Screen::last.live());
        assert(Screen::fresh(29,0xfffffff0u)&&!Screen::fresh(150,0xfffffff0u));
        Fx::reset();assert(!Screen::last.live());
        packReady=allowWorld=true;packAccept=Screen::supported=false;
        cfg.Effects.AirDistortion=true;
        now+=16;Fx::tick();assert(worldFxLoops==7&&worldFxUpdates==7&&!Screen::last.live());
        frame.cam.y+=5;frame.pos.y+=5;
        now+=16;Fx::tick();assert(worldFxLoops==7&&worldFxUpdates==14);
        Fx::reset();assert(worldFxEnds==7);
        packReady=allowWorld=false;packAccept=Screen::supported=true;
        puts("PASS BW61 missing callback, same dictionary at moving world positions, cleanup");
        frame=saved;cfg.Effects=options;flight.current=state;isFlightTest=oldFlightTest;dt=oldDt;
        puts("PASS BW61 2556 km/h, 30/47/60/120 FPS, delayed foot samples, fade, clocks, recovery and reset");
    }
    packReady=false;frame.cam=oldCam;frame.dir=oldDir;
    flight={};altitude=1;frame.actual={};Fx::reset();
    auto floor=Fx::below(frame.pos,3);
    auto hit=[&](Fx::Landing kind,float speed){
        Fx::events.contact={kind,floor,speed,up*(-speed)};Fx::tick();
    };
    packReady=true;
    int dustCount=customDust,soilCount=soilHits,oldMarks=roadMade;
    hit(Fx::Landing::Soft,2);
    assert(customDust==dustCount+1&&roadMade==oldMarks&&soilHits==soilCount);
    hit(Fx::Landing::Hard,110);
    assert(customDust==dustCount+2&&roadMade==oldMarks+1&&soilHits==soilCount);
    assert(roadLive==1&&roadWidth==5.f&&roadSeconds==20.f);
    Fx::reset();packReady=false;assert(!roadLive);
    puts("PASS BW60 custom dust on X and hard impact, road damage only on hard impact");
    int soil=soilHits;hit(Fx::Landing::Hard,110);assert(soilHits==soil+1);
    assert(Fx::fx.slam.pulse.live()&&liveProps()==1&&props[0].model==701);
    assert(Fx::fx.slam.pulse.size==14);
    now+=5000;Fx::tick();assert(!liveProps());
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
    // Isolate the dust fallback. Persistent cracks have a separate lifetime.
    cfg.Effects.LandingCrackMs=0;
    for(auto mode:{Fx::Landing::Hard,Fx::Landing::Normal,Fx::Landing::Soft}){
        Fx::reset();particleOK=false;triangles=0;
        hit(mode,40);
        assert(triangles>=352&&Fx::fx.cloud.live()&&!Fx::fx.slam.pulse.live());
        now+=120;triangles=0;Fx::tick();assert(triangles>=352);
        now+=5000;triangles=0;Fx::tick();assert(!triangles&&!Fx::fx.cloud.live());
    }
    particleOK=true;cfg.Effects.LandingCrackMs=shippedEffects.LandingCrackMs;
    puts("PASS independent landing geometry on rejected particle native, expiry and reset");
    surfaceStatus=1;assert(!Fx::below(frame.pos,3).valid);surfaceStatus=2;
    Fx::reset();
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
    assert(!liveProps()&&Fx::fx.slam.pulse.live());supportObject=0;
    for(int i=0;i<4;i++){
        fxGrass=i==0;surfaceMaterial=i==1?0:1001;supportObject=i==2?33:0;
        fxWater=i==3;waterLevel=-.6f;
        floor=Fx::solidBelow(frame.pos,3);
        Fx::Landing modes[]={Fx::Landing::Soft,Fx::Landing::Normal,Fx::Landing::Hard};
        for(auto mode:modes){
            Fx::reset();before=particles;soil=soilHits;hit(mode,mode==Fx::Landing::Hard?90:2);
            assert(particles>before&&soilHits==soil);
            assert(liveProps()==int(i==0&&mode==Fx::Landing::Hard));
            if(liveProps())assert(props[0].model==703);
            if(fxWater)assert(is(lastParticle,"water_splash_ped_wade"));
        }
    }
    Fx::reset();flight.air=true;flight.current=State::LandingPrepare;
    flight.ground={};before=particles;Fx::tick();Fx::tick();
    assert(particles==before+1&&Fx::fx.ripple.live()&&flight.air&&!Fx::fx.landings[3]);
    Fx::reset();waterLevel=-cfg.Landing.ContactHeight-.3f;waveOffset=.4f;
    before=particles;now+=16;Fx::tick();
    assert(Fx::fx.waterContact&&fabs(Fx::fx.ripple.origin.z-waterLevel-waveOffset-.025f)<.001f);
    waveOffset=0;waterLevel=.3f;now+=240;Fx::tick();
    assert(particles==before+1&&Fx::fx.submerged&&!liveProps()&&!roadLive);
    puts("PASS BW69 wave crest touchdown makes one splash, no duplicate crossing or dry mark");
    flight={};fxWater=false;
    puts("PASS contact effects on vehicle, grass, unknown surface, solid object and water");
    Fx::reset();cfg.Effects={};
    Fx::events.launch=true;Fx::events.running=true;
    base=lines;before=particles;hit(Fx::Landing::Soft,2);
    assert(lines==base&&particles==before&&!Fx::fx.prints[0].live());
    assert(shots==bullets&&expl==explosions&&anim==plays);
    cfg.Effects=shippedEffects;
    puts("PASS surface selection, bridge, wake, particle pressure waves, brake, expiry, reset, no extra shots or explosions");
}
