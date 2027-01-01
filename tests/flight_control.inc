{
    assert(fabs(cfg.Flight.CruiseSpeed*flight.speedScale()-40)<.01f);
    assert(cfg.Hover.BackwardMps==14&&cfg.Hover.SideMps==12&&cfg.Hover.UpMps==10);
    assert(cfg.Hover.TakeoffHeight==1&&cfg.Hover.SteadyIdle);
    movingSim=true;
    for(int fps:{30,47,60,90,120,144})for(bool modern:{false,true}){
        v4Ready=modern;altitude=cfg.Landing.ContactHeight;
        simPos=measured={};cameraPitch=cameraYaw=0;
        int ms=(1000+fps/2)/fps;
        held[32]=true;step(ms);step(250);
        assert(flight.air&&flight.current==S::TakeOff&&!gravity&&commandedVelocity.length()==0);
        float peak=0;int playsAtRest=0,poses=idleSamples;
        for(int i=1;i<=5*fps;++i){
            float before=simPos.z;
            // Keep Space down across both the end of the ramp and the clip.
            step(i*1000/fps-(i-1)*1000/fps);
            assert(simPos.z>=before-.0001f&&simPos.z<=1.001f);
            assert(commandedVelocity.z>=-.0001f&&commandedVelocity.z<=1.50f);
            assert(!commandedVelocity.x&&!commandedVelocity.y);
            if(commandedVelocity.z>peak)peak=commandedVelocity.z;
            if(i==fps/2)assert(simPos.z>.30f&&simPos.z<.48f);
            if(i==fps*2)playsAtRest=plays;
            if(i>fps*2){
                assert(flight.current==S::HoverIdle&&flight.holding&&fabs(simPos.z-1)<.003f);
                assert(commandedVelocity.length()==0&&playsAtRest==plays&&animations.main.progress==0);
            }
        }
        assert(peak>1.25f&&idleSamples-poses>fps*2);
        held[32]=false;step(ms);held[32]=true;step(ms);
        assert(commandedVelocity.z>0&&commandedVelocity.z<2);
        for(int i=0;i<fps;++i)step(ms);
        assert(commandedVelocity.z>9&&commandedVelocity.z<=10);
        held[32]=false;step(ms);
        float hold=simPos.z;
        for(int i=0;i<fps;i++)step(ms);
        assert(fabs(simPos.z-hold)<.001f);
        if(modern){
            held['D']=true;
            for(int i=0;i<fps*2;i++)step(ms);
            assert(commandedVelocity.x>11.8f&&commandedVelocity.x<=12);
            held['D']=false;held['A']=true;step(ms);
            assert(commandedVelocity.x>8);
            for(int i=0;i<fps*2;i++)step(ms);
            assert(commandedVelocity.x< -11.8f);
            held['A']=false;held['W']=true;
            for(int i=0;i<fps*4;i++)step(ms);
            assert(commandedVelocity.y>39.8f&&commandedVelocity.y<=40.01f);
            cameraYaw=110;
            for(int i=0;i<fps*2;i++){
                float previous=flight.rotation.yaw;
                step(ms);
                assert(fabs(wrap(flight.rotation.yaw-previous))<137*dt+.001f);
            }
            assert(fabs(flight.rotation.yaw-110)<.1f);
            cameraYaw=0;
            for(int i=0;i<fps*2;i++)step(ms);
            held[160]=true;step(ms);held[160]=false;step(ms);held[160]=true;
            for(int i=0;i<fps*4;i++)step(ms);
            assert(flight.fast&&commandedVelocity.y>740&&Fx::fx.chase.id);
            held['W']=held[160]=false;held['S']=true;
            int builds=createdCameras,warps=corrections;
            bool reversed=false;
            for(int i=0;i<fps*4;++i){
                // Simulate one invalid gameplay-camera frame and a yaw flip.
                V offset=frame.cam-frame.pos;
                cameraDrop=i==1;cameraYaw=i==1?179.f:0.f;
                step(ms);
                assert(createdCameras==builds&&Fx::fx.chase.id&&corrections==warps);
                assert((frame.cam-frame.pos-offset).length()<.38f);
                assert(fabs(frame.rotation.z)<.01f);
                assert(commandedVelocity.y>=-14.01f);
                if(i<fps/2)assert(flight.current==S::Brake&&commandedVelocity.y>=0);
                if(commandedVelocity.y<0)reversed=true;
                if(reversed)assert(commandedVelocity.y<0);
            }
            assert(reversed&&flight.current==S::HoverBackward&&commandedVelocity.y< -13.9f);
            held['S']=false;held['W']=true;step(ms);
            assert(commandedVelocity.y< -10);
            held['W']=false;
        }
        stopAir();
    }
    v4Ready=false;altitude=1;simPos=measured={};movingSim=false;
    puts("PASS BW62 at 30/47/60/90/120/144 FPS: 1 m launch, held Space, fresh climb and stable idle in both dictionaries");
    puts("PASS BW62 directional limits, smooth strafe and course, SuperBoost to S through zero with continuous camera");
}
