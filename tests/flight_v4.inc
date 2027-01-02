{
    for(int fps:rates){
        dt=1.f/fps;
        float heading=0,guide=0;
        for(int i=0;i<fps;i++){
            float prev=heading;
            heading=smoothCourse(heading,guide,90,275,12.6f);
            float change=heading-prev;
            assert(change>=0&&change<=275*dt+.001f);
            if(!i)assert(change<.6f*275*dt);
        }
        assert(fabs(heading-90)<.05f);
    }
    v4Ready=true;
    int groundPlays=plays;
    held[32]=true;step();assert(flight.current==S::Charge&&plays==groundPlays);
    held[32]=false;check("launch",90);step(900);
    auto liftV4=[&](){
        altitude=50;cameraYaw=cameraPitch=0;held[32]=true;step();
        check("Levitate_Idle",140);
        int startPlays=plays;
        assert(animations.main.loop&&flight.current==S::TakeOff);
        held[32]=false;check("Levitate_Idle",750);
        assert(flight.current==S::HoverIdle&&plays==startPlays);
        step(770);
    };
    for(int fps:rates){
        Fx::reset();
        liftV4();step(500);
        int ms=(1000+fps/2)/fps;
        altitude=10;held['X']=true;step(ms);
        assert(flight.current==S::SoftDescent&&flight.air&&!gravity&&commandedVelocity.z<0);
        held['X']=false;step(ms);
        assert(!Fx::fx.landings[1]);assert(flight.current==S::HoverIdle&&flight.air&&!gravity&&commandedVelocity.length()==0);
        held['X']=true;altitude=cfg.Landing.ContactHeight+.08f;step(ms);
        held['X']=false;step(ms);
        assert(!Fx::fx.landings[1]);assert(flight.current==S::HoverIdle&&flight.air&&!gravity&&commandedVelocity.z==0);
        altitude=12;cameraPitch=-48;cameraYaw=64;
        int playsBefore=plays,wavesBefore=explosions;
        held['X']=true;float peak=0;bool slowed=false;
        for(int i=0;i<4*fps&&flight.air;i++){
            step(ms);
            assert(!commandedVelocity.x&&!commandedVelocity.y);
            float down=-commandedVelocity.z;
            if(down>peak)peak=down;
            if(peak>6.9f&&down>0&&down<3)slowed=true;
            altitude-=down*dt;
            assert(altitude>=cfg.Landing.ContactHeight-.001f);
        }
        assert(peak>6.9f&&peak<=7.001f&&slowed);
        assert(!flight.air&&gravity&&flight.current==S::SoftTouchdown);assert(Fx::fx.landings[1]==1);
        assert(plays==playsBefore+1&&is(lastAnim,"land")&&wavesBefore==explosions);
        assert(animations.main.same(originalDict,"land"));
        if(fps==60)held['X']=false;
        for(int i=0;i<2*fps;i++)step(ms);
        assert(!flight.air&&gravity&&flight.current==S::Grounded&&plays==playsBefore+1);
        held['X']=false;step();
    }
    puts("PASS hold X to descend, release to hover, feet landing and gravity at contact at 30-144 FPS");
    auto turns=[&](Text back,Text forward,Text base){
        step(160);
        cameraYaw=-170;check(back,16);
        int before=plays;
        for(int i=0;i<85;++i)step();
        assert(plays==before);
        for(int i=0;i<45;++i)step();
        assert(is(lastAnim,base)&&fabs(flight.rotation.rootYaw)<.01f);
        cameraYaw=0;check(forward,16);
        for(int i=0;i<130;++i)step();
        assert(is(lastAnim,base)&&fabs(flight.rotation.rootYaw)<.01f);
    };
    liftV4();
    cameraPitch=-35;for(int i=0;i<60;++i)step();
    assert(flight.rotation.pitch< -15&&flight.velocity.length()==0);
    cameraPitch=0;
    held[160]=true;step();held[160]=false;step(60);held[160]=true;step(70);
    check("Levitate_Idle",2000);assert(!flight.fast&&!powered(flight.current));
    held[160]=false;step();
    cameraYaw=20;check("Levitate_Turn_Left");cameraYaw=0;check("Levitate_Turn_Right");
    check("Levitate_Idle",260);
    turns("Levitate_Turn_Back","Levitate_Turn_Forward","Levitate_Idle");
    held['A']=true;check("Levitate_Turn_Left");held['A']=false;
    held['D']=true;check("Levitate_Turn_Right");held['D']=false;
    held['S']=true;check("Levitate_Backward");
    int backPlays=plays;
    for(int fps:rates){
        int ms=(1000+fps/2)/fps;
        for(float angle:{45.f,-45.f,85.f,-85.f,2.f}){
            cameraPitch=angle;
            for(int i=0;i<fps*3;i++)step(ms);
            assert(is(lastAnim,"Levitate_Backward")&&plays==backPlays);
            assert(commandedVelocity.y<0&&fabs(commandedVelocity.length()-14)<.1f);
            if(angle==2.f)assert(flight.holding&&fabs(commandedVelocity.z)<.01f);
            else{
                assert(!flight.holding&&commandedVelocity.z*angle<0);
                assert(fabs(commandedVelocity.z+14*sine(angle*rad))<.1f);
                assert(fabs(flight.rotation.pitch-clamp(.95f*angle,-48,48))<.1f);
            }
        }
    }
    cameraPitch=-45;held['D']=true;
    for(int i=0;i<80;i++)step();
    assert(commandedVelocity.x>0&&commandedVelocity.y<0&&commandedVelocity.z>0);
    held['D']=false;cameraPitch=45;altitude=cfg.Landing.ContactHeight;
    for(int i=0;i<45;i++)step();
    assert(flight.air&&!flight.landed&&flight.current==S::HoverBackward&&commandedVelocity.z==0);
    altitude=50;held[32]=true;step();
    assert(commandedVelocity.z>0);
    held[32]=false;held['S']=false;cameraPitch=0;
    for(int i=0;i<140;i++)step();
    assert(flight.holding&&flight.velocity.length()==0);
    puts("PASS reverse pitch, level hold, strafe, Space override and stable V4 clip at 30-144 FPS");
    held['W']=true;check("Levitate_Forward");int wPlays=plays;
    for(int i=0;i<220;++i)step();
    assert(plays==wPlays&&flight.current==S::FlightNormal&&fabs(commandedVelocity.y-40)<.1f);
    float angles[]={-85.f,85.f,0.f};
    for(float angle:angles){
        cameraPitch=angle;
        for(int i=0;i<90;++i)step();
        assert(is(lastAnim,"Levitate_Forward")&&plays==wPlays);
        if(angle)assert(fabs(flight.rotation.pitch-clamp(.95f*angle,-48,48))<.1f);
    }
    cameraYaw=-170;check("Levitate_Turn_Right",16);
    assert(flight.rotation.yaw<0&&flight.rotation.yaw> -10);
    assert(commandedVelocity.normal().dot(course(flight.rotation.yaw))>.999f);
    cameraYaw=0;check("Levitate_Turn_Left",120);check("Levitate_Forward",240);
    auto steer=[&](Text left,Text right,Text base){
        cameraYaw=25;check(left,16);step(110);
        cameraYaw=0;check(right,16);check(base,230);
    };
    steer("Levitate_Turn_Left","Levitate_Turn_Right","Levitate_Forward");
    held['A']=true;check("Levitate_Turn_Left");for(int i=0;i<48;i++)step();assert(commandedVelocity.x< -27.9f);held['A']=false;
    held['D']=true;check("Levitate_Turn_Right");for(int i=0;i<65;i++)step();assert(commandedVelocity.x>27.9f);held['D']=false;
    held[32]=true;step(100);check("Flying_Forward",150);held[32]=false;check("Levitate_Forward",300);
    auto fastV4=[&](){
        held['W']=held[160]=true;check("Flying_Accelerate");
        float entrySpeed=flight.velocity.length();
        held[160]=false;check("Flying_Backward",60);
        assert(flight.velocity.length()+.01f>=entrySpeed);
        held[160]=true;
        check("Flying_Accelerate_Super",80);int superPlays=plays;
        check("Flying_Accelerate_Super",1900);assert(plays==superPlays&&flight.fast);
    };
    auto release=[&](bool keepW){
        held[160]=false;held['W']=keepW;check("Flying_Backward",16);
        int start=plays;
        for(int i=0;i<20;i++)step();
        assert(start==plays&&!flight.fast);
        if(keepW)assert(commandedVelocity.y>44);
        check(keepW?"Levitate_Forward":"Levitate_Idle",40);
        assert(plays==start+1);
    };
    held[160]=true;check("Flying_Accelerate");int boostPlays=plays;
    for(int i=0;i<300;i++)step();
    held['X']=true;step();held['X']=false;step();
    assert(!flight.fast&&flight.current==S::Boost&&plays==boostPlays);
    assert(fabs(commandedVelocity.length()*3.6f-1080.f)<.1f);
    assert(simLimit>1080/3.6f&&fabs(frame.speedKmh-1080)<.1f);
    fixedCap=524/3.6f;step();step();assert(fabs(frame.speedKmh-524)<.1f);fixedCap=0;
    auto cappedTravel=[&](float kmh){
        fixedCap=524/3.6f;movingSim=true;
        int anim=plays;
        for(int fps:rates){
            int ms=(1000+fps/2)/fps;
            for(int i=0;i<fps;i++)step(ms);
            int before=corrections;
            V start=simPos;
            for(int i=0;i<fps;i++)step(ms);
            float actual=(simPos-start).length()*3600/(ms*fps);
            assert(corrections>before&&fabs(actual-kmh)<2&&fabs(frame.speedKmh-kmh)<2);
            assert(plays==anim);
            if(flight.air){
                assert(Fx::fx.chase.id&&fabs(Fx::fx.chase.speed*3.6f-frame.speedKmh)<.1f);
                assert(fabs(chaseFov-(kmh>1080?80.f:61.3333f))<.2f);
                int pause=corrections;
                interrupted=true;step(ms);interrupted=false;
                assert(corrections==pause&&!flight.motion.tracking&&plays==anim);
                for(int i=0;i<fps/3;i++)step(ms);
                assert(corrections>pause&&plays==anim);
            }
            ::blocked=true;before=corrections;
            for(int i=0;i<fps/3;i++)step(ms);
            assert(corrections==before);::blocked=false;
        }
        cfg.Flight.SpeedAssist=false;
        int before=corrections;
        for(int i=0;i<30;i++)step();
        assert(corrections==before&&fabs(frame.speedKmh-524)<.1f);
        if(flight.air)assert(fabs(Fx::fx.chase.speed*3.6f-524)<.1f);
        cfg.Flight.SpeedAssist=true;
        fixedCap=0;
        for(int i=0;i<40;i++)step();
        assert(corrections==before&&plays==anim);
        movingSim=false;simPos={};step();
    };
    cappedTravel(1080);
    turns("Flying_Turn_Back","Flying_Turn_Forward","Flying_Accelerate");
    held[160]=false;step(40);held[160]=true;check("Flying_Accelerate",70);
    held['W']=false;check("Flying_Backward",30);assert(!powered(flight.current));
    held['W']=true;held[160]=false;step(30);held[160]=true;
    check("Flying_Accelerate",50);step(220);release(false);
    held['W']=true;step(250);step(250);
    held[160]=true;check("Flying_Accelerate");step(cfg.AnimationBlending.FlightBoost);
    steer("Flying_Turn_Left","Flying_Turn_Right","Flying_Accelerate");
    release(true);
    fastV4();release(true);
    fastV4();held['W']=false;check("Flying_Backward",30);assert(!flight.fast);
    held[160]=false;check("Levitate_Idle",400);held['W']=true;step(260);
    held[160]=true;check("Flying_Accelerate");held[160]=false;check("Flying_Backward",50);
    held[160]=true;check("Flying_Accelerate_Super",100);step(300);
    assert(flight.fast);release(false);
    fastV4();
    turns("Flying_Turn_Back_Super","Flying_Turn_Forward_Super","Flying_Accelerate_Super");
    steer("Flying_Turn_Left_Super","Flying_Turn_Right_Super","Flying_Accelerate_Super");
    for(int i=0;i<100;i++)step();
    int beforeHit=plays;
    surfaceNormal=0;collided=true;
    for(int i=0;i<90;i++)step();
    assert(flight.fast&&plays==beforeHit&&fabs(commandedVelocity.y*3.6f-2700)<.1f);
    assert(simLimit>500&&fabs(frame.speedKmh-2700)<.1f);
    surfaceNormal=1;collided=false;
    fixedCap=524/3.6f;step();step();
    assert(flight.fast&&fabs(frame.speedKmh-524)<.1f&&commandedVelocity.length()>499);
    fixedCap=0;
    cappedTravel(2700);
    {
        float oldDt=dt;
        for(int fps:rates){
            dt=1.f/fps;
            assert(flight.hyperTarget(750,.44f,true)==750);
            for(int i=0;i<fps*10;i++)flight.hyperTarget(750,1,true);
            assert(flight.hyperTarget(750,1,true)==3000);
            assert(flight.hyperTarget(750,1,false)==750&&!flight.climbSeconds);
        }
        dt=oldDt;
    }
    puts("PASS vertical ramp, threshold and release at 30-144 FPS");
    {
        Time saved=flight.superStart;
        flight.superStart=now;
        assert(flight.superTarget()==1620);
        flight.superStart=now-449;assert(flight.superTarget()==1620);
        flight.superStart=now-450;assert(flight.superTarget()==2160);
        flight.superStart=now-900;assert(flight.superTarget()==2700);
        cfg.SuperBoost.SpeedKmh=8000;
        flight.superStart=now-6000;assert(flight.superTarget()==7200);
        for(int i=0;i<180;i++)step();
        cappedTravel(7200);
        cfg.SuperBoost.SpeedKmh=2700;flight.superStart=saved;
        for(int i=0;i<180;i++)step();
    }
    puts("PASS timed speed steps and 7200 km/h ceiling");
    puts("PASS capped physics: measured boost and superboost travel, stable clips, obstacle and assist off");
    held['W']=false;held['S']=true;check("Flying_Backward_Super");
    cameraPitch=55;held[160]=false;
    for(int i=0;i<100;i++)step();
    assert(is(lastAnim,"Levitate_Backward")&&commandedVelocity.z< -8&&commandedVelocity.y<0&&commandedVelocity.length()<=14.01f);
    cameraPitch=0;held['S']=false;
    step(1000);check("Levitate_Idle");fastV4();
    altitude=500;cameraPitch=-30;cameraYaw=45;
    float entrySpeed=flight.velocity.length();held[162]=true;step();
    assert(flight.current==S::LandingPrepare&&fabs(commandedVelocity.length()-entrySpeed)<.1f);
    assert(commandedVelocity.dot(frame.dir.normal())>entrySpeed-.1f);
    cameraPitch=-90;
    for(int i=0;i<180;i++)step();
    assert(flight.rotation.pitch< -89&&commandedVelocity.z< -entrySpeed+.1f);
    auto verifyLanding=[&](S expected,Text pose){
        int before=plays;
        altitude=1;check(pose);held['W']=held[162]=held[160]=false;
        assert(flight.current==expected&&animations.main.same(v4Dict,pose));
        assert(!animations.main.loop&&animations.main.length==750&&plays==before+1);
        check(pose,749);assert(flight.current==expected);
        step(1);assert(gravity&&!flight.air&&flight.current==S::Grounded);
        step(400);assert(plays==before+1);
    };
    assert(is(lastAnim,"Flying_Forward_Super"));
    verifyLanding(S::LandingSuperBoost,"Landing_Fist");
    assert(simLimit==150.f);
    int total=0;for(bool used:v4Used)if(used)++total;
    assert(total==22);
    liftV4();held[162]=true;flight.velocity.z=-5;
    verifyLanding(S::LandingSoft,"Landing_Fist");
    liftV4();cameraPitch=-90;held[162]=true;flight.velocity.z=-35;
    verifyLanding(S::LandingHard,"Landing_Fist");
    cfg.Boost.Toggle=true;
    for(int mode=0;mode<3;++mode){
        liftV4();
        if(mode==0)held['W']=true;
        if(mode>=1)press(160);
        if(mode==2)press(160);
        for(int i=0;i<150;++i)step();
        assert(flight.current==(mode==0?S::FlightNormal:mode==1?S::Boost:S::SuperBoost));
        cameraPitch=-90;held[162]=true;
        check(mode==0?"Levitate_Forward":mode==1?"Flying_Forward":"Flying_Forward_Super");
        assert(flight.current==S::LandingPrepare);
        verifyLanding(mode==2?S::LandingSuperBoost:S::LandingHard,"Landing_Fist");
        assert(!flight.fast&&!flight.boost.active);
    }
    cfg.Boost.Toggle=false;
    #include "landing_impact.inc"
    missingFist=true;
    liftV4();held[162]=true;flight.velocity.z=-5;
    verifyLanding(S::LandingSoft,"Kneeling_Tired");
    missingFist=false;
    flight.landed=false;flight.fall=40;
    verifyLanding(S::LandingHard,"Kneeling_Tired");
    puts("PASS BW70 Ctrl Landing_Fist from hover, cruise, boost and superboost, old V4 and jump fallback");
    v4Ready=false;altitude=1;cameraPitch=75;cameraYaw=90;
    held['W']=held[160]=true;step();
    assert(commandedVelocity.normal().dot(course(runHeading))>.999f);
    assert(fabs(runHeading-90)>10);
    for(int i=0;i<64;i++)step();
    assert(fabs(runHeading-90)<.01f&&commandedVelocity.x< -33);
    held['A']=true;step();
    assert(commandedVelocity.normal().dot(course(runHeading))>.999f);
    assert(fabs(runHeading-135)>10);
    for(int i=0;i<64;i++)step();
    assert(fabs(runHeading-135)<.01f&&commandedVelocity.y< -23);
    held['A']=false;held['D']=true;step();
    assert(commandedVelocity.normal().dot(course(runHeading))>.999f);
    assert(fabs(runHeading-45)>10);
    for(int i=0;i<64;i++)step();
    assert(fabs(runHeading-45)<.01f&&commandedVelocity.y>23);
    held['W']=held['D']=held[160]=false;cameraPitch=cameraYaw=0;step();
    held['W']=true;press(160);step(260);held[160]=true;step();
    assert(flight.sprinting&&!flight.sonicRun);
    held[160]=false;held['W']=false;step();
    held['W']=true;press(160);held['W']=false;step();
    held['W']=held[160]=true;step();assert(!flight.sonicRun);
    held[160]=false;step(45);held[160]=true;step();
    assert(flight.sonicRun&&!flight.air);
    for(int i=0;i<100;i++)step();
    assert(fabs(commandedVelocity.length()-400)<.1f);
    cappedTravel(1440);
    fixedCap=524/3.6f;movingSim=true;surfaceStatus=1;
    int beforeEdge=corrections;
    for(int i=0;i<40;i++)step();
    assert(corrections==beforeEdge);
    surfaceStatus=2;fixedCap=0;movingSim=false;simPos={};
    held[160]=false;step();assert(!flight.sonicRun&&!flight.sprinting&&simLimit==150.f);
    held['W']=false;step();
    puts("PASS sonic run: double Shift, W continuity, timeout, measured 1440 km/h, missing support, release");
    puts("PASS rapid W turns, directional sprint, Ctrl trajectory, soft and hard impacts");
    puts("PASS W cruise, Shift release with/without W, double Shift, camera steering and uninterrupted wall contact");
    puts("PASS 22 primary V4 clips, six reversals, legacy jump, dive and landing recovery");
}
