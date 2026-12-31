{
    assert(configure("BlackWhite.ini"));
    frame.hero=player;frame.pos={};flight={};carry.id=0;slow=false;
    int blasts=explosions,hits=carDents,falls=ragdolls;
    auto heroSpeed=commandedVelocity;
    flight.air=true;flight.velocity={0,40,0};impactTarget=22;
    impacts.tick();
    assert(impulses==1&&carDents==hits+1&&impulse.y>0);
    assert(dent.x==-.92f&&dent.y==1.3f&&dent.z==.24f&&(dent-lever).length()==0);
    float low=impulse.y,damage=dentPower;
    for(int i=0;i<120;i++){now+=16;impacts.tick();}
    assert(impulses==1);
    now+=1000;flight.velocity.y=100;impacts.tick();
    assert(impulses==2&&impulse.y>low&&dentPower>damage);
    now+=1000;targetVelocity.y=110;impacts.tick();
    targetVelocity.y=90;impacts.tick();
    assert(impulses==2);
    targetVelocity={};impactTarget=0;impacts.tick();
    impactTarget=22;carry.id=22;impacts.tick();carry.id=0;
    assert(impulses==2);
    int baseline=pedLoss;
    impactTarget=12;impacts.tick();
    assert(pedLoss==baseline+200);
    now+=1000;flight.current=State::SuperBoost;impacts.tick();
    assert(pedLoss==baseline+600);
    ++falls;flight.current=State::Grounded;
    assert(ragdolls==falls+1&&pedVelocity.y>0&&pedVelocity.z>0);
    now+=1000;flight.air=false;Fx::events.running=true;Fx::events.along={0,1,0};
    float fast=pedVelocity.y;impacts.tick();
    assert(ragdolls==falls+2&&pedVelocity.y<fast);
    Fx::events={};impactTarget=22;now+=1000;
    impacts.strike(22,{7,8,0},{.8f,-.6f,0},{0,100,0});
    assert(impulses==3&&impulse.x<0&&impulse.y>0&&impulse.length()<47000);
    frame.height=1;input.y=1;input.x=0;frame.rotation={};frame.right={1,0,0};
    flight={};dt=1.f/60;int dentsBefore=carDents;
    impacts.tick();assert(!softHits);
    touchingTarget=true;impacts.tick();
    assert(softHits==1&&impulse.y>0&&impulse.y<.3f);
    float walk=impulse.y;
    impacts.sweep({0,6,0});assert(softHits==2&&impulse.y>walk&&carDents==dentsBefore);
    impactTarget=33;impacts.sweep({0,55,0});assert(softHits==3&&impulse.y>20);
    impactTarget=0;touchingTarget=false;input.y=0;
    eyeColor=4;vision.tick(true,0,true);assert(eyeColor==28);
    vision.stop();assert(eyeColor==4);
    int rates[]={30,60,90,120,144};for(int fps:rates){
        dt=1.f/fps;impacts.sweep({0,300,0});
        assert(fabs(probeDistance-(.36f+300*dt))<.001f);
        touchingTarget=true;impactTarget=22;targetVelocity={};
        float heading=0;
        for(int i=0;i<fps;i++){
            heading+=steeringStep(90-heading,190,7);
            int before=softHits;
            impacts.sweep({0,1.45f,0});
            if(softHits!=before)targetVelocity.y+=impulse.y;
        }
        assert(fabs(heading-89.75f)<.15f);
        assert(targetVelocity.y>1.36f&&targetVelocity.y<=1.45f);
        targetVelocity={};impactTarget=0;touchingTarget=false;
    }
    assert(explosions==blasts&&(commandedVelocity-heroSpeed).length()==0);
    puts("PASS contact sweep, sprint, relative speed, glancing hit, local dent, cooldown, wall, no hero braking");
}
