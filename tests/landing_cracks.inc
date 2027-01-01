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
