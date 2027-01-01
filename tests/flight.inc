    using S=State;
    auto check=[](Text name,int delay=120){
        step(delay);
        if(!is(lastAnim,name))fprintf(stderr,"expected %s got %s (%s)\n",name,lastAnim,title(flight.current));
        assert(is(lastAnim,name));
    };
    auto takeoff=[&](){
        altitude=15;held[32]=true;step();check("takeoff",250);
        assert(flight.air&&!gravity);held[32]=false;check("hover",1500);
    };
    auto stopAir=[](){press(121);assert(gravity&&!enabled);press(121);assert(enabled);cfg.Boost.Toggle=false;};
    loadedDict=false;held[32]=true;step();step(250);assert(!flight.air&&gravity);
    loadedDict=true;check("takeoff");held[32]=false;check("hover",1500);
    assert(flight.current==S::HoverIdle&&flight.blend==300);
    int basePlays=plays;
    for(int i=0;i<600;++i)step();
    assert(plays==basePlays&&flight.velocity.length()==0);
    held['A']=true;check("hover_left");held['A']=false;
    held['D']=true;check("hover_right");held['D']=false;
    held[32]=true;check("hover_up");held[32]=false;
    held[162]=true;check("hover_down");held[162]=false;
    held['S']=true;check("hover_back");
    for(float angle:{45.f,-45.f}){
        cameraPitch=angle;
        for(int i=0;i<90;i++)step();
        assert(flight.velocity.y<0&&flight.velocity.z*angle<0&&is(lastAnim,"hover_back"));
    }
    cameraPitch=0;held['S']=false;
    held['W']=true;check("hover_forward");check("hover_to_flight",220);check("flight",1000);
    held['A']=true;check("flight_left");held['A']=false;
    held['D']=true;check("flight_right");held['D']=false;
    held[32]=true;check("flight_climb");held[32]=false;
    held[162]=true;check("flight_dive");held[162]=false;
    held['W']=false;check("flight_brake");step(1000);check("hover");
    held[160]=true;check("hover",1200);held[160]=false;step();
    held['W']=held[160]=true;check("hover_to_flight");check("boost_in",850);check("boost",1000);
    check("boost",4000);assert(!flight.fast);
    held['A']=true;check("boost_left");held['A']=false;
    held['D']=true;check("boost_right");held['D']=false;
    held[32]=true;check("boost_climb");held[32]=false;
    held[162]=true;check("boost_dive");held[162]=false;
    held['W']=false;held['S']=true;check("boost_brake");held['S']=false;held['W']=true;
    step(1000);check("hover_to_flight");check("boost_in",850);held[160]=held['W']=false;check("boost_out");
    check("flight_brake",1000);step(1000);check("hover");
    auto superFlight=[&](){
        held['W']=held[160]=true;check("hover_to_flight");held[160]=false;step(40);
        held[160]=true;check("superboost_in",80);check("superboost",1000);assert(flight.fast);for(int i=0;i<60;++i)step();
    };
    superFlight();
    held['A']=true;check("superboost_left");held['A']=false;
    held['D']=true;check("superboost_right");held['D']=false;
    held[32]=true;check("superboost_climb");held[32]=false;
    held[162]=true;check("superboost_dive");held[162]=false;
    held['W']=false;held['S']=true;check("superboost_brake");held['S']=false;held[160]=false;
    step(1000);check("hover");superFlight();
    held['W']=true;step();held[160]=false;check("superboost_out");
    check("boost_out",1000);check("flight",1000);
    assert(flight.air&&!flight.fast&&flight.current==S::FlightNormal);
    held['W']=false;step();step(1000);check("hover");
    superFlight();int waves=explosions;
    collided=true;check("superboost");step(1000);
    assert(explosions==waves&&flight.fast&&flight.velocity.length()>200);collided=false;
    altitude=1;flight.velocity={0,230,-26};step();
    assert(flight.fast&&flight.velocity.y>225&&!landingState(flight.current));
    flight.velocity={0,0,-130};step();
    assert(flight.fast&&!landingState(flight.current));
    flight.velocity={0,30,-220};step();
    assert(flight.fast&&!landingState(flight.current));
    altitude=500;cameraPitch=-90;
    for(int i=0;i<130;++i)step();
    assert(flight.fast&&flight.current==S::SuperBoost);
    held[162]=true;
    for(int i=0;i<180;i++)step();
    assert(flight.velocity.z< -380&&flight.rotation.pitch< -25);
    altitude=30;step();
    assert(flight.current==S::LandingPrepare&&flight.velocity.z< -380);
    altitude=3;step();
    assert(flight.current==S::LandingPrepare&&flight.ground.approach>380&&fabs(commandedVelocity.z*dt+3-cfg.Landing.ContactHeight)<.001f);
    altitude=1.08f;check("superboost_to_land");held['W']=held[160]=held[162]=false;
    assert(explosions==waves&&flight.landing.busy()&&flight.air&&!gravity);
    cameraPitch=0;held['W']=true;check("recover",1400);held['W']=false;step(1200);
    assert(gravity&&!flight.air&&flight.current==S::Grounded);
    puts("PASS legacy flight, named transitions, delayed load and super landing");
    takeoff();stopAir();altitude=1;
    // Simulated floor normals must reject walls. Prepare before contact and
    // retain exclusive control through both hard and soft landing clips.
    for(int hard=0;hard<2;hard++){
        takeoff();held[162]=true;
        surfaceNormal=0;altitude=1;cameraPitch=-90;
        flight.velocity={0,0,hard?-32.f:-5.f};step(100);
        assert(flight.current==S::LandingPrepare);
        surfaceNormal=1;altitude=hard?7:2;step();
        assert(flight.current==S::LandingPrepare&&fabs(flight.velocity.length()-(hard?32.f:5.f))<.01f);
        altitude=1;check("land");held[162]=false;
        assert(flight.current==(hard?S::LandingHard:S::LandingSoft));
        held[160]=true;held[32]=true;step(100);
        assert(landingState(flight.current)&&!gravity);
        held[32]=held[160]=false;step(1020);step();
        assert(gravity&&!flight.air&&explosions==waves);
    }
    cameraPitch=0;takeoff();
    int steady=plays;
    for(int mode=0;mode<5;mode++){
        press(97+mode);held['R']=true;
        for(int i=0;i<60;i++)step();
        assert(vision.active&&flight.air&&flight.current==S::HoverIdle&&plays==steady);
        held['R']=false;step();
    }
    held['W']=true;step();step(250);step(1000);
    assert(flight.current==S::FlightNormal);
    steady=plays;
    cameraPitch=90;
    for(int i=0;i<160;i++)step();
    assert(flight.velocity.z>38&&flight.velocity.z<=40.01f&&is(lastAnim,"flight_climb"));
    altitude=60;cameraPitch=-90;
    for(int i=0;i<160;i++)step();
    assert(flight.velocity.z< -38&&flight.velocity.z>=-40.01f&&is(lastAnim,"flight_dive"));
    cameraPitch=0;cameraYaw=179;
    for(int i=0;i<110;i++)step();
    float yaw=flight.rotation.yaw;
    cameraYaw=-179;step();
    assert(fabs(wrap(flight.rotation.yaw-yaw))<4);
    cameraYaw=0;step();
    assert(fabs(wrap(flight.rotation.yaw-yaw))<14);
    for(int i=0;i<80;i++){held['A']=i%2;held['D']=!held['A'];step(8);}
    assert(plays-steady<14);
    held['W']=held['A']=held['D']=false;stopAir();
    puts("PASS surface normals, predictive landing, controls locked, vertical flight, yaw wrap, rapid input and all airborne beams");
    takeoff();steady=plays;step(320);
    interrupted=true;step(20);interrupted=false;step(60);
    assert(plays==steady);
    interrupted=true;step(100);step(170);assert(plays==steady+1);
    interrupted=false;step(50);assert(idleSamples&&flight.air&&animations.main.progress==0);
    for(int i=0;i<250;i++)step();
    assert(animations.watch.attempts==0);
    falling=true;
    for(int i=0;i<400;++i)step();
    assert(plays==steady+1&&flight.air&&!gravity&&forcedStarts==0);
    interrupted=true;gravity=1;step();step(32);
    assert(plays==steady+1);
    step(18);
    assert(plays==steady+2&&forcedStarts==1&&!gravity);
    interrupted=false;step();
    for(int i=0;i<220;++i)step();
    assert(flight.air&&plays==steady+2&&animations.watch.attempts==0);
    falling=false;
    puts("PASS scoped parachute guard, lingering freefall, confirmed takeover and return to hover");
    // Intentionally held idle must survive a stationary phase. A moving
    // loop still exercises genuine stall recovery.
    assert(animations.main.progress==0);
    held['A']=true;check("hover_left");steady=plays;
    stall=true;step(300);step(1150);step(170);stall=false;step();
    assert(plays==steady+1&&resumes);held['A']=false;
    stopAir();takeoff();
    // Alternate ordinary flight and hover while the engine reports brief losses.
    for(int i=0;i<6;++i){
        held['W']=true;check("hover_forward");check("hover_to_flight",220);check("flight",1000);
        step(300);steady=plays;falling=interrupted=true;step();step(16);
        falling=interrupted=false;step(50);
        assert(plays==steady&&flight.air&&!gravity);
        held['W']=false;check("flight_brake");step(1000);check("hover");
        assert(!animations.watch.attempts);
    }
    puts("PASS repeated short freefall signals through flight, braking and hover");
    steady=plays;interrupted=true;
    for(int i=0;i<100&&flight.air;i++)step(50);
    assert(!flight.air&&gravity&&plays==steady+cfg.AnimationRecovery.MaxAttempts);
    interrupted=false;step();takeoff();
    loadedDict=false;
    for(int i=0;i<60&&flight.air;i++)step(100);
    assert(!flight.air&&gravity);
    loadedDict=true;step();takeoff();
    model++;step();assert(!enabled&&gravity&&!Fx::fx.sampled&&!Fx::fx.sonic.live());press(121);cfg.Boost.Toggle=false;
    takeoff();dead=true;step();assert(!enabled&&gravity&&!Fx::fx.sampled&&!Fx::fx.sonic.live());dead=false;step();press(121);cfg.Boost.Toggle=false;
    takeoff();player=2;step();assert(!enabled&&gravity&&!Fx::fx.sampled&&!Fx::fx.sonic.live());player=1;step();press(121);cfg.Boost.Toggle=false;
    puts("PASS interruption debounce, phase recovery, stalled playback, freefall, retry limit, unloaded dictionary, death, respawn, ped/model replacement");
    takeoff();
    missingClip=true;held['D']=true;step(150);step();
    assert(flight.air&&is(lastAnim,"hover"));stopAir();
    missingClip=false;held['D']=false;step();takeoff();
    held[162]=true;altitude=2;step();
    assert(flight.current==S::LandingPrepare);
    step(cfg.Landing.ApproachTimeoutMs+1);assert(flight.air&&!gravity);
    held[162]=false;step();assert(!landingState(flight.current));stopAir();
    takeoff();altitude=1;held['W']=true;
    for(int i=0;i<200;++i)step();
    assert(flight.current==S::FlightNormal&&fabs(flight.velocity.y-40)<.1f);
    cameraPitch=-80;
    for(int i=0;i<60;++i)step();
    assert(flight.air&&!landingState(flight.current));
    held['W']=false;stopAir();cameraPitch=0;
    puts("PASS low pass, manual landing cancellation and no automatic dive landing");
    int rates[]={30,60,90,120,144};
    for(int fps:rates){
        takeoff();superFlight();altitude=500;
        for(int i=0;i<100;i++)step();
        held[162]=true;cameraPitch=-90;
        int ms=(1000+fps/2)/fps;
        for(int i=0;i<fps*3;i++)step(ms);
        assert(commandedVelocity.z< -254);
        altitude=44;
        for(int i=0;i<fps&&flight.current==S::LandingPrepare;i++){
            float gap=altitude-cfg.Landing.ContactHeight;
            step(ms);
            if(gap>382.5f*dt+.03f)assert(commandedVelocity.z< -380);
            altitude+=commandedVelocity.z*dt;
            assert(altitude>=cfg.Landing.ContactHeight-.001f);
        }
        assert(flight.current==S::LandingSuperBoost&&commandedVelocity.z==0);
        held['W']=held[162]=held[160]=false;stopAir();
        cameraPitch=0;takeoff();steady=plays;
        cfg.Debug.Enabled=true;
        int previous=0;
        for(int i=1;i<=fps*60;i++){
            int t=i*1000/fps;step(t-previous);previous=t;
        }
        cfg.Debug.Enabled=false;
        assert(plays==steady&&flight.air&&flight.velocity.length()==0);
        FlightPhysics sim{};FlightRotation rot{};rot.start();frame.rotation.z=90;
        for(int i=0;i<fps;i++){
            dt=1.f/fps;sim.integrate({0,45,0},.06f,false);rot.update(S::FlightNormal,0,0);
        }
        assert(fabs(sim.velocity.y-45*(1-pow(.94,60)))<.001&&fabs(rot.yaw-90)<1);
        for(int i=0;i<fps;i++)sim.integrate({},.12f,false);
        assert(sim.velocity.length()<.05f);
        stopAir();
    }
    altitude=1;
    puts("PASS 60 s continuous hover per rate, acceleration, yaw and stopping at 30/60/90/120/144 FPS");
