{
    auto saved=frame;
    auto savedFlight=flight;
    auto opts=cfg.Effects;
    bool installed=groundInstalled,ready=packReady;
    Time oldTime=now;
    Fx::reset();flight={};groundInstalled=packReady=false;
    cfg.Effects.RoadDecalMs=cfg.Effects.CrackMs=0;
    assert(cfg.Effects.LandingCrackMs==20000);
    frame.pos={};frame.cam={0,-4,1.3f};frame.actual={};
    altitude=1;surfaceNormal=1;surfaceStatus=2;grade=.22f;
    supportObject=0;surfaceMaterial=1002;fxWater=fxGrass=missingEdge=false;
    using Mode=Fx::Landing;
    auto contact=[](Mode mode){
        auto s=Fx::solidBelow(frame.pos,3);
        assert(s.valid);
        float speed=mode==Mode::Hard?100.f:mode==Mode::Soft?2.f:10.f;
        Fx::events.contact={mode,s,speed,up*(-speed)};
        Fx::tick();
    };
    auto live=[](){
        int n=0;
        for(auto& m:Fx::fx.cracks.marks)if(m.life)++n;
        return n;
    };
    auto completeMark=[](){
        for(int i=1;i<6;++i){now+=40;Fx::tick();}
    };
    int shock=shockwaves;
    for(Mode mode:{Mode::Soft,Mode::Normal,Mode::Hard}){
        Fx::reset();now=0xffffff10u;
        triangles=0;contact(mode);
        assert(live()==1&&triangles>0&&!roadLive&&!liveProps());
        completeMark();
        for(auto& m:Fx::fx.cracks.marks)if(m.life){
            assert(m.count==(mode==Mode::Hard?47:mode==Mode::Normal?29:12));
            for(int i=0;i<m.count;++i){
                auto& cut=m.cuts[i];
                V p=(cut.c+cut.d)*.5f;
                assert(fabs((p-m.centre).dot(m.normal)-.013f)<.002f);
                assert((cut.c-cut.d).length()<(cut.a-cut.b).length());
            }
            V tip=m.cuts[0].c;
            frame.cam.x=5;now=m.start+15000;triangles=0;Fx::tick();
            assert(triangles>=4*m.count&&(m.cuts[0].c-tip).length()==0);
            now=m.start+19990;peakOpacity=0;Fx::tick();assert(peakOpacity>0&&peakOpacity<10);
            now+=10;triangles=0;Fx::tick();assert(!live()&&!triangles);
        }
    }
    assert(shockwaves==shock);
    puts("PASS BW65 soft, normal and hard cracks follow slopes without YDR, decal or YPT, fade and expire across timer wrap");

    surfaceMaterial=1004; // beach sand
    packReady=true;
    for(Mode mode:{Mode::Soft,Mode::Normal,Mode::Hard}){
        Fx::reset();int before=crackStarts;
        contact(mode);completeMark();
        int jets=crackStarts-before;
        assert(live()==1);
        for(auto& m:Fx::fx.cracks.marks)if(m.life)
            assert(m.count>0&&fabs((m.cuts[0].a-m.centre).dot(m.normal)-.042f)<.002f);
        // Hard impact reserves three of the four slots on the initial tick.
        assert(jets==(mode==Mode::Hard?9:mode==Mode::Normal?4:3));
        now+=800;Fx::tick();assert(crackStarts==before+jets);
    }
    int dryStarts=crackStarts;
    grade=0;surfaceMaterial=1003;missingEdge=true;
    Fx::reset();contact(Mode::Hard);completeMark();
    for(auto& m:Fx::fx.cracks.marks)if(m.life){
        assert(m.count>0&&m.count<47);
        for(int i=0;i<m.count;++i)assert((m.cuts[i].c.x+m.cuts[i].d.x)*.5f<=1.f);
    }
    assert(crackStarts>dryStarts);dryStarts=crackStarts;
    missingEdge=false;Fx::reset();
    fxWater=true;waterLevel=-.65f;contact(Mode::Hard);assert(!live());
    fxWater=false;supportObject=22;contact(Mode::Hard);assert(!live());
    supportObject=0;surfaceMaterial=1005;contact(Mode::Normal);assert(!live());
    surfaceMaterial=1001;cfg.Effects.LandingCrackMs=0;contact(Mode::Soft);assert(!live());
    assert(crackStarts==dryStarts);
    puts("PASS BW67 crack particles follow growing branches once, no jets on wet, moving or disabled surfaces");
    cfg.Effects.LandingCrackMs=20000;
    Fx::reset();surfaceMaterial=1002;supportObject=33;packReady=false;
    frame.aim({-24,0,0});frame.cam={0,-4,1.3f};
    contact(Mode::Hard);assert(!live()); // moving prop
    staticFloor=shortLoss=true;
    contact(Mode::Hard);completeMark();
    assert(!flight.air&&Screen::last.ground.count>0&&Screen::last.live()&&!Screen::last.flightLive());
    assert(Fx::fx.projectedCuts==int(Screen::last.ground.count));
    for(auto& m:Fx::fx.cracks.marks)if(m.life)assert(m.count==47);
    auto point=Screen::last.ground.vertices[0];
    frame.cam.x+=.6f;now+=20;Fx::tick();
    assert(fabs(point.x-Screen::last.ground.vertices[0].x)>.1f);
    blockMark=true;triangles=0;now+=100;Fx::tick();
    assert(!Screen::last.ground.count&&triangles);
    blockMark=false;now+=100;Fx::tick();assert(Screen::last.ground.count);
    Screen::supported=false;triangles=0;now+=20;Fx::tick();
    assert(!Screen::last.live()&&triangles);
    Screen::supported=true;now+=20;Fx::tick();assert(Screen::last.ground.count>0);
    now+=20001;Fx::tick();assert(!Screen::last.live());
    staticFloor=shortLoss=false;supportObject=0;surfaceMaterial=1001;packReady=true;
    Fx::reset();
    puts("PASS BW68 grounded cracks on static roads survive failed short probes, camera motion and DX11 loss");

    auto activeMark=[&]() -> Fx::LandingCracks::Mark& {
        assert(live()==1);
        for(auto& m:Fx::fx.cracks.marks)if(m.life)return m;
        abort();
    };
    // Test the actual drawn faces, including the raised inner edge and its
    // settling arc. No optional ground models or Direct3D pass are loaded.
    cfg.Effects.RoadDecalMs=20000;cfg.Effects.CrackMs=4500;
    Screen::supported=false;grade=.16f;
    for(unsigned material:{1001u,1002u}){
        Fx::reset();surfaceMaterial=material;
        supportObject=material==1001?0:33;staticFloor=true;
        now=0xffffff10u;
        contact(Mode::Hard);
        assert(!liveProps()&&roadLive==1&&roadWidth==5);
        auto& m=activeMark();
        assert(!m.slabCount);
        now+=55;highestFace=0;Fx::tick();
        assert(m.slabCount>=4&&m.slabCount<=7&&m.asphalt==(material==1001));
        float initial=highestFace;
        now=m.start+156;highestFace=0;Fx::tick();
        float peak=highestFace;
        assert(initial>.03f&&peak>initial&&peak>.25f&&peak<.5f);
        now=m.start+350;highestFace=0;Fx::tick();
        assert(highestFace>.1f&&highestFace<peak);
        now=m.start+4500;highestFace=0;Fx::tick();
        assert(!m.slabCount&&m.count==47&&highestFace<.03f&&roadLive==1);
        now=m.start+20000;triangles=0;Fx::tick();
        assert(!live()&&!roadLive&&!triangles);
    }
    puts("PASS BW69 built-in asphalt and concrete lift, settle and vanish independently of persistent cuts and decal");
    Fx::reset();surfaceMaterial=1001;grade=0;
    contact(Mode::Normal);completeMark();
    assert(activeMark().slabCount&&roadLive==1&&roadWidth<3);
    Fx::reset();contact(Mode::Soft);completeMark();
    assert(!activeMark().slabCount&&!roadLive&&live());
    Fx::reset();surfaceMaterial=1004;contact(Mode::Hard);completeMark();
    assert(!activeMark().slabCount&&!roadLive&&live());
    Fx::reset();surfaceMaterial=1002;groundInstalled=true;groundLoaded=false;
    contact(Mode::Hard);completeMark();
    assert(activeMark().slabCount&&!liveProps()&&roadLive);
    groundLoaded=true;now+=20;Fx::tick();
    assert(liveProps()==1&&!activeMark().slabCount&&roadLive==1);
    Fx::reset();groundInstalled=false;staticFloor=false;supportObject=0;
    Screen::supported=true;surfaceMaterial=1001;
    puts("PASS BW69 normal Ctrl, gentle X, sand and late optional model keep a single layer of raised paving");

    for(int i=0;i<5;++i){
        now+=50;frame.pos.x=i*4.f;contact(Mode::Hard);
        assert(live()==(i<3?i+1:3));
    }
    contact(Mode::Soft);assert(live()==3);
    frame.cam.x=90;now+=2000;triangles=0;Fx::tick();assert(!triangles);
    Fx::reset();assert(!live());
    puts("PASS BW65 bounded ground marks stop at ledges, skip water, metal and vehicles, no long distance draws");
    now=oldTime;frame=saved;flight=savedFlight;cfg.Effects=opts;
    groundInstalled=installed;packReady=ready;altitude=1;waterLevel=-.5f;
}
