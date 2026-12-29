#pragma once
namespace BW::Fx {
void fractures(){
    auto& c=fx.cracks;
    if(!c.live())return;
    int alpha=int(215*clamp((1-c.phase())*4,0,1));
    for(int i=0;i<7;i++){
        V dir=radial(c.normal,i*.898f),side=cross(c.normal,dir);
        V p=c.origin;
        for(int j=1;j<=5;j++){
            V q=p+(dir*(.15f+.04f*sine(i+j))+side*(.08f*sine(13*i+4*j)))*c.size;
            line(p,q,29,25,24,alpha);
            if(j==3)line(q,q+(dir+side)*(.13f*c.size),40,36,32,alpha/2);
            p=q;
        }
    }
}
void hardLanding(){
    if(events.impact){
        Surface s=below(frame.pos,3);
        if(s.valid){
            float power=clamp(events.speed/90,.5f,1.8f);
            dust(s,1.5f*power);
            fx.slam.set(s.at,s.normal,6*power,480);
            if(!s.water){
                bool road=s.match("tarmac")||s.match("tarmac_painted")||s.match("tarmac_pothole")||
                          s.match("concrete")||s.match("concrete_pothole")||s.match("paving_slab");
                spark("core",road?"ent_brk_concrete":"ent_dst_rocks_small",s.at,power);
                if(road)fx.cracks.set(s.at,s.normal,2.4f*power,Time(clamp(cfg.Effects.CrackMs,0,15000)));
            }
        }
    }
    fractures();wavefront(fx.slam);
}
}
