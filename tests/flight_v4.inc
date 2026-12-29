{
    v4Ready=true;
    held[32]=true;check("charge");held[32]=false;check("launch",200);step(900);
    auto liftV4=[&](){
        altitude=50;cameraYaw=cameraPitch=0;held[32]=true;step();
        check("Levitate_Entrance",250);held[32]=false;check("Levitate_Idle",1920);
    };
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
    turns("Levitate_Turn_Back","Levitate_Turn_Forward","Levitate_Idle");
    held['A']=true;check("Levitate_Turn_Left");held['A']=false;
    held['D']=true;check("Levitate_Turn_Right");held['D']=false;
    held['S']=true;check("Levitate_Backward");held['S']=false;
    held['W']=true;check("Levitate_Forward");check("hover_to_flight",220);check("Flying_Forward",1000);
    turns("Flying_Turn_Back","Flying_Turn_Forward","Flying_Forward");
    held['A']=true;check("Flying_Turn_Left");held['A']=false;
    held['D']=true;check("Flying_Turn_Right");held['D']=false;
    held['W']=false;check("Flying_Backward");step(1000);check("Levitate_Idle");
    auto fastV4=[&](){
        held[160]=true;check("hover_to_flight");check("Flying_Accelerate",850);
        check("Flying_Forward",650);check("Flying_Accelerate_Super",250);check("Flying_Forward_Super",650);
    };
    fastV4();
    turns("Flying_Turn_Back_Super","Flying_Turn_Forward_Super","Flying_Forward_Super");
    held['A']=true;check("Flying_Turn_Left_Super");held['A']=false;
    held['D']=true;check("Flying_Turn_Right_Super");held['D']=false;
    held['S']=true;check("Flying_Backward_Super");held['S']=held[160]=false;
    step(1000);check("Levitate_Idle");fastV4();
    altitude=500;held[162]=true;
    for(int i=0;i<180;i++)step();
    assert(flight.rotation.pitch< -89&&commandedVelocity.z< -254);
    altitude=1;check("Kneeling_Tired");held[162]=held[160]=false;
    assert(flight.current==S::LandingSuperBoost);
    check("Kneeling_Tired",749);check("custom_anim",1);step(400);
    assert(gravity&&!flight.air&&flight.current==S::Grounded);
    int total=0;for(bool used:v4Used)if(used)++total;
    assert(total==24);
    liftV4();altitude=1;held[162]=true;flight.velocity.z=-5;
    check("land");held[162]=false;step(1200);step();
    assert(gravity&&!flight.air);
    liftV4();altitude=1;held[162]=true;flight.velocity.z=-35;
    check("Kneeling_Tired");assert(flight.current==S::LandingHard);
    held[162]=false;check("custom_anim",750);step(400);
    assert(gravity&&!flight.air);
    v4Ready=false;altitude=1;
    puts("PASS all 24 V4 clips, six reversals, legacy jump, dive and knee recovery");
}
