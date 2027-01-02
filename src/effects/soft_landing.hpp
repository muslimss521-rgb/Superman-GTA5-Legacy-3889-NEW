#pragma once
namespace BW::Fx {
// A water crossing only creates spray. It never supplies a floor to the
// controller, changes gravity or requests a landing animation.
void waterEntry(){
    bool soft=flight.current==State::SoftDescent;
    if(!flight.air||(!soft&&flight.current!=State::LandingPrepare)){
        fx.waterContact=false;return;
    }
    if(fx.waterContact||(soft?!cfg.Effects.SoftLanding:!cfg.Effects.HardLanding))return;
    float height=cfg.Landing.ContactHeight;
    V pos=frame.pos;
    float z=0;
    if(!waveAt(pos,z)||pos.z-height>z+.03f)return;
    if(flight.ground.valid&&flight.ground.support.at.z>=z)return;
    if(pos.z<z&&(!fx.sampled||fx.lastPos.z-height<z))return;
    fx.waterContact=true;
    V p={pos.x,pos.y,z+.025f};
    float strength=soft?clamp(cfg.Effects.SoftDustScale,0,.35f):clamp(.65f-flight.ground.incoming.z*.009f,.65f,2);
    landingBurst(Kind::Water,p,strength);
    fx.ripple.set(p,up,soft?.8f:strength*3,500);
}
void touchdown(){
    updateImpact();
    const auto& c=events.contact;
    if(c.kind==Landing::None){waterEntry();return;}
    if(!c.support.valid)return;
    ++fx.landings[int(c.kind)];
    Surface s=visible(c.support,frame.pos,cfg.Landing.ContactHeight+.12f);
    if(!s.valid||(s.water&&fx.waterContact))return;
    bool soft=c.kind==Landing::Soft;
    if(Impact::installed()&&!soft&&!s.water)return;
    if(soft?!cfg.Effects.SoftLanding:!cfg.Effects.HardLanding)return;
    if(!fx.custom&&!s.water&&fixedSupport(s.object)&&(s.match("tarmac")||s.match("tarmac_painted")||s.match("tarmac_pothole"))){
        float size=soft?cfg.Effects.SoftDustScale:cfg.Effects.HardDustScale*(.55f+clamp(c.speed/140.f,0,.8f));
        fx.budget.emit("scr_burial_dirt",s.at,size,true,burial);
    }
    // Use the unshifted ground hit. The effect particle is deliberately
    // lifted by visible(), while the crack follows the actual surface.
    if(!s.water&&kind(s)!=Kind::Metal)fx.cracks.place(c.support,c.kind,c.speed);
    if(c.kind==Landing::Hard){
        hardLanding(s,c);
        return;
    }
    if(!soft&&!s.water)fx.ground.stamp(s,GroundBreaks::material(s),0);
    V p=s.at+radial(s.normal,0)*.12f;
    Kind k=kind(s);
    if(!landingBurst(k,p,soft?clamp(cfg.Effects.SoftDustScale,0,.35f):.74f))
        startCloud(s,soft,0);
    if(s.water)fx.ripple.set(s.at,up,soft?.8f:2.f,480);
    if(soft)return;
    landingBurst(k,s.at-radial(s.normal,0)*.35f,.48f);
}
}
