{
    int frequencies[]={30,60,120};
    float incoming[]={5,17.9f,18,18.1f,90};
    for(int fps:frequencies){
        int ms=(1000+fps/2)/fps;
        for(float down:incoming){
            takeoff();
            if(down==90)superFlight();
            altitude=cfg.Landing.ContactHeight;
            cameraPitch=0;flight.velocity={0,0,-down};
            int sounds=landingSounds,pushes=vehicleWaves;
            held[162]=true;step(ms);
            bool strong=down>=18;
            int index=strong?3:2;
            assert(Fx::fx.landings[index]==1);
            assert(Fx::fx.slam.pulse.live()==strong&&Fx::fx.cracks.live()&&Fx::fx.segments>0);
            if(down==90)assert(flight.current==S::LandingSuperBoost&&Fx::fx.slam.pulse.size==14);
            held[162]=held['W']=held[160]=false;
            for(int i=0;i<fps*3;i++)step(ms);
            assert(Fx::fx.landings[index]==1&&landingSounds-sounds==int(strong));
            assert(vehicleWaves-pushes==int(strong));
            stopAir();assert(!Fx::fx.landings[index]&&!Fx::fx.cracks.live());
        }
        takeoff();altitude=cfg.Landing.ContactHeight;surfaceStatus=1;
        held[162]=true;step(ms);assert(!flight.landed);
        held[162]=false;surfaceStatus=2;step(ms);
        assert(!Fx::fx.landings[2]&&!Fx::fx.landings[3]);stopAir();
        takeoff();altitude=cfg.Landing.ContactHeight;
        flight.velocity={0,500,0};held[162]=true;step(ms);
        assert(Fx::fx.landings[2]==1&&!Fx::fx.slam.pulse.live());
        held[162]=false;stopAir();
    }
    puts("PASS 30/60/120 FPS: Ctrl 5/17.9/18/18.1/90, one sound and impulse, cancellation and horizontal approach");
}
