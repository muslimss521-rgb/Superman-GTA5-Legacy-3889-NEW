#pragma once
namespace BW::Fx {
// Trigger once per SuperBoost. Both bands travel with the ped while forming.
void pressureBand(V center,V axis,float radius,float width,float fade){
    V prev=radial(axis,0);
    for(int i=1;i<=24;i++){
        V next=radial(axis,i*15*rad);
        auto band=[&](float w,int opacity){
            mistQuad(center+prev*(radius-w),center+next*(radius-w),
                     center+next*(radius+w),center+prev*(radius+w),int(opacity*fade));
        };
        band(width,100);band(width*.52f,166);
        prev=next;
    }
}
void superboost(bool active,V axis,float speed){
    if(active&&!fx.wasSuper&&speed>=343.f){
        fx.sonic.set(frame.pos,axis,7+3*clamp(speed/modeSpeed(true),0,1),520);
        fx.wasSuper=true;fx.attemptedBurner=false;++fx.fronts;
    }
    if(!active){fx.wasSuper=false;fx.sonic={};}
    // One short afterburner burst, independent of the sustained flight trails.
    if(!fx.sonic.live()||now-fx.sonic.start>=300)fx.burner.stop();
    else if(!fx.attemptedBurner&&call(HAS_NAMED_PTFX_ASSET_LOADED,pyro)){
        fx.attemptedBurner=true;
        call(SELECT_PARTICLE,pyro);
        fx.burner.id=call(loopOn,"veh_exhaust_afterburner_molotok",frame.hero,
            0.f,-.85f,0.f,0.f,0.f,0.f,.85f,0,0,0);
        if(fx.burner.id)call(loopColour,fx.burner.id,1.f,1.f,1.f,0);
    }
    if(fx.burner.id)call(loopAlpha,fx.burner.id,clamp((300.f-float(now-fx.sonic.start))/130.f,0,1));
    if(!fx.sonic.live())return;
    float t=fx.sonic.phase();
    // At 343 m/s a stationary ring falls 5.7 m behind in one 60 Hz frame.
    // Keep both bands in view during formation, then leave them in the world.
    float age=float(now-fx.sonic.start);
    if(age<180.f&&speed>1){
        fx.sonic.origin=frame.pos+axis*(.75f-age*.005f);
        fx.sonic.normal=axis;
    }
    V normal=fx.sonic.normal;
    float radius=1.15f+fx.sonic.size*t*(1.9f*t-.9f*t*t);
    pressureBand(fx.sonic.origin,normal,radius,.21f+.36f*t,1-t);
    pressureBand(fx.sonic.origin-normal*1.65f,normal,radius*.68f,.15f+.26f*t,.9f*(1-t));
    float duration=clamp(cfg.Effects.SuperBoostConeMs,0,380);
    if(!active||age>=duration||speed<1)return;
    float fade=sine(3.14159f*age/duration);
    V tip=frame.pos+axis*.35f,base=frame.pos-axis*(1.2f+.9f*fade);
    V a=base+radial(axis,0)*1.14f;
    for(int i=1;i<=16;i++){
        V b=base+radial(axis,i*22.5f*rad)*1.14f;
        int alpha=int(fade*(35+5*sine(i*3.7f)));
        call(drawPoly,tip,a,b,255,255,255,alpha);
        call(drawPoly,tip,b,a,255,255,255,alpha);
        a=b;
    }
}
}
