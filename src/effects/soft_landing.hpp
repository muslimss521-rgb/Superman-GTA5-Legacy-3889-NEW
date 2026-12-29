#pragma once
namespace BW::Fx {
void touchdown(){
    const auto& c=events.contact;
    if(c.kind==Landing::None||!c.support.valid)return;
    ++fx.landings[int(c.kind)];
    Surface s=visible(c.support,frame.pos,cfg.Landing.ContactHeight+.12f);
    if(c.kind==Landing::Hard){
        if(cfg.Effects.HardLanding)hardLanding(s,c);
        return;
    }
    bool soft=c.kind==Landing::Soft;
    if(soft?!cfg.Effects.SoftLanding:!cfg.Effects.HardLanding)return;
    V p=s.at+radial(s.normal,0)*.12f;
    if(soft){dust(kind(s),p,clamp(cfg.Effects.SoftDustScale,0,.35f),true);return;}
    Kind k=kind(s);
    dust(k,p,.74f,true);
    if(k==Kind::Road||k==Kind::Soil){
        dust(k,s.at-radial(s.normal,0)*.35f,.48f,true);
        crackGround(s,0);
    }
}
}
