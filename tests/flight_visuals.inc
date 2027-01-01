{
    auto saved=frame;
    auto options=cfg.Effects;
    bool oldReady=packReady,oldAccept=packAccept,oldHit=hitWorld,oldFlightTest=isFlightTest;
    auto savedFlight=flight;
    Fx::reset();flight={};flight.air=true;
    packReady=packAccept=legPose=isFlightTest=true;hitWorld=false;
    frame.pos={0,0,120};frame.eye=frame.pos+V{0,.74f,-.2f};frame.aim({});
    int clouds=cloudStarts;
    assert(cfg.Effects.LegTrails&&!cfg.Effects.BoostBodyCloud);
    for(bool super:{false,true}){
        Fx::reset();
        flight.current=super?State::SuperBoost:State::Boost;
        frame.actual={0,super?750.f:300.f,0};
        frame.cam=frame.pos+V{0,super?-8.05f:-5.3f,1};
        Fx::fx.chase.id=27;Fx::fx.chase.view=super?80.f:61.3333f;
        Fx::FlightView view{1.7f,.5f/float(tan(Fx::fx.chase.view*rad*.5f))};
        for(int bank:{-1,0,1}){
            // Deliberately unequal knees. The strips must not be a canned V.
            V ray[2];
            for(int i=0;i<2;++i){
                ankles[i]=frame.pos+V{i?.16f:-.16f,-.83f,i?.06f:0.f};
                ray[i]=V{(i?.11f:.06f)*bank,-.415f,i?-.014f:.009f};
                knees[i]=ankles[i]-ray[i];
            }
            boneLag=bank?8.f:0;
            now+=17;Fx::tick({0,boneLag,0});
            boneLag=0;
            const auto& packet=Screen::last;
            assert(Fx::fx.projectedFeet==2);
            if(super)assert(strstr(trailStatus,"Trails DX11 2/2"));
            assert(!packet.mist&&!Fx::fx.mistAlpha&&!Fx::fx.condensation.id&&cloudStarts==clouds);
            if(super)assert(Fx::fx.ring.id&&Fx::fx.echo.id&&Fx::fx.slowWave.id);
            for(int i=0;i<2;++i){
                const auto& f=packet.foot[i];
                assert(!Fx::fx.trails[i].id&&!Fx::fx.trails[i+2].id&&f.inner>0&&f.outer>0);
                float hx=0,hy=0,nx=0,ny=0;
                assert(view.point(ankles[i],hx,hy)&&view.point(ankles[i]+ray[i],nx,ny));
                assert(fabs(f.x-hx)+fabs(f.y-hy)<.00001f);
                assert(fabs((nx-hx)*f.dy-(ny-hy)*f.dx)<.000005f);
                assert((nx-hx)*f.dx+(ny-hy)*f.dy>0);
                float x=f.x+f.dx,y=f.y+f.dy;
                assert(x>=-.0001f&&x<=1.0001f&&y>=-.0001f&&y<=1.0001f);
                assert(x<.001f||x>.999f||y<.001f||y>.999f);
                assert(fabs(f.dx)+fabs(f.dy)>.29f);
            }
        }
        // A missing calf uses the flight path. A missing renderer retains
        // physical emitters without bringing back the old body cloud.
        knees[0]=knees[1]=frame.pos+up*30;
        now+=16;Fx::tick();
        assert(Screen::last.foot[0].dy>0&&Screen::last.foot[1].dy>0);
        Screen::supported=false;now+=16;Fx::tick();
        assert(!Screen::last.live()&&Fx::fx.trails[0].id&&Fx::fx.trails[1].id);
        assert(!Fx::fx.condensation.id&&cloudStarts==clouds);
        Screen::supported=true;cfg.Effects.ScreenFlightFx=2;now+=16;Fx::tick();
        assert(Screen::last.foot[0].inner&&!Screen::last.mist&&cloudStarts==clouds);
        cfg.Effects=options;
    }
    Fx::reset();legPose=false;frame=saved;flight=savedFlight;
    packReady=oldReady;packAccept=oldAccept;hitWorld=oldHit;isFlightTest=oldFlightTest;
    puts("PASS BW63 two independent projected calf axes, clipping, stale bones, callback loss and no body cloud");
}
