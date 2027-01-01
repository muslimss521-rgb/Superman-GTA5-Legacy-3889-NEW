{
    // Use real key edges, the shipped settings, and measured motion. No
    // injected state changes between lift, acceleration, pulse and brake.
    bool readyBefore=packReady,oldFlightTest=isFlightTest;
    v4Ready=movingSim=isFlightTest=true;packReady=false;
    for(int fps:{30,60,144}){
        press(121);press(121);
        assert(enabled&&cfg.Boost.Toggle&&cfg.AnimationBlending.GroundTakeOff==360);
        int ms=(1000+fps/2)/fps;
        auto advance=[&](int count){for(int i=0;i<count;++i)step(ms);};
        auto tap=[&](int key){held[key]=true;step(ms);held[key]=false;step(ms);};
        cameraPitch=cameraYaw=0;simPos=measured={};altitude=cfg.Landing.ContactHeight;
        int original=plays;
        held[32]=true;step(ms);
        interrupted=true;step(140);step(ms);
        assert(gravity&&!flight.air&&simPos.z==0&&plays==original+1);
        held[32]=interrupted=false;
        step(ms);assert(flight.air&&flight.age()==0&&flight.current==S::TakeOff);
        step(ms);
        assert((frame.cam-frame.pos-V{0,-4,.4f}).length()<.0001f);
        assert(Fx::fx.chase.blending&&fabs(chaseFov-55)<.001f);
        advance(fps);
        assert(flight.current==S::HoverIdle&&plays==original+1&&fabs(simPos.z-1)<.01f);
        assert(!Fx::fx.chase.blending);
        altitude=50;
        int seek=resumes;
        held[160]=true;step(ms);
        assert(is(lastAnim,"Flying_Accelerate")&&fabs(phaseOffset-20.f/72.f)<.00001f);
        assert(animations.main.length==3000&&resumes==seek+1);
        held[160]=false;advance(fps*2);
        assert(!held['W']&&flight.current==S::Boost&&flight.boost.active&&commandedVelocity.y>298);
        assert(plays==original+2&&resumes==seek+1&&Fx::fx.chase.range>6);
        tap(160);advance(fps);
        assert(!flight.boost.active&&flight.current==S::HoverIdle);
        // A task which appears one frame late still seeks exactly once.
        interrupted=true;held[160]=true;step(ms);
        assert(flight.current==S::BoostStart&&resumes==seek+1);
        interrupted=false;held[160]=false;step(ms);
        assert(resumes==seek+2&&fabs(phaseOffset-20.f/72.f)<.00001f);
        tap(160);
        assert(flight.fast&&is(lastAnim,"Flying_Accelerate_Super")&&!phaseOffset);
        advance(3*fps);
        assert(commandedVelocity.y>749&&flight.current==S::SuperBoost&&Fx::fx.fronts==1);
        Time ramp=flight.superStart;
        int starts=plays;
        for(int repeat=0;repeat<2;++repeat){
            int sounds=sonicSounds;
            held[160]=true;
            for(int i=0;i<2*fps;++i){
                step(ms);
                assert(flight.fast&&flight.superStart==ramp&&commandedVelocity.y>749&&plays==starts);
                if(i==0||i*ms<cfg.SuperBoost.HoldMs)assert(Fx::fx.fronts==unsigned(1+repeat));
                else{
                    assert(Fx::fx.fronts==unsigned(2+repeat));
                    if((i-1)*ms<cfg.SuperBoost.HoldMs){
                        assert(Screen::last.ring>0&&Screen::last.fast>0&&Screen::last.slow>0);
                    }
                }
            }
            assert(sonicSounds==sounds+1);
            held[160]=false;step(ms);
            assert(flight.fast&&flight.boost.active&&commandedVelocity.y>749);
        }
        // A release recorded just after 850 ms counts even between ticks.
        held[160]=true;step(ms);
        for(int i=0;i<8;i++)step(100);
        step(45);held[160]=false;step(10);
        assert(Fx::fx.fronts==4&&flight.superStart==ramp&&commandedVelocity.y>749);
        // A single S does not downshift. The second stops even with W down.
        held['W']=true;tap('S');
        assert(flight.fast&&commandedVelocity.y>749);
        held['S']=true;step(ms);
        assert(flight.current==S::Brake&&!flight.fast&&!flight.boost.active);
        held['W']=false;
        for(int i=0;i<2*fps;++i){step(ms);assert(commandedVelocity.y>=0);}
        assert(flight.current==S::HoverIdle&&commandedVelocity.length()<.05f);
        held['S']=false;step(ms);
        tap(160);tap(160);advance(fps);
        assert(flight.fast);
        tap(160);advance(fps);
        assert(!powered(flight.current)&&!flight.boost.active);
        tap(160);advance(fps);assert(flight.current==S::Boost);
        float speed=commandedVelocity.y;
        tap(160);assert(commandedVelocity.y>=speed);tap(160);
        assert(flight.fast&&commandedVelocity.y>=speed);
        stopAir();assert(!flight.boost.active&&!flight.boost.hold.running);
    }
    puts("PASS BW67 lift waits for the task, camera starts at gameplay view, 20/72 on fresh Boost only");
    puts("PASS BW67 Shift toggle, double Shift, double S with W, 2 held pulses with both lenses, sound and no speed loss at 30/60/144 FPS");
    v4Ready=movingSim=false;isFlightTest=oldFlightTest;packReady=readyBefore;
    altitude=1;simPos=measured={};cfg.Boost.Toggle=true;
}
