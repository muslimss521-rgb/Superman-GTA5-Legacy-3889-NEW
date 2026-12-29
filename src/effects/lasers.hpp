#pragma once
namespace BW::Fx {
void hotMetal(V p,float heat,Timer& sparks){
    call(DRAW_LIGHT_WITH_RANGE,p+up*.08f,255,90,8,1.8f,2.f+heat*3.f);
    if(!cfg.Effects.Lasers)return;
    if(sparks.every(125))spark("core","sp_foundry_sparks",p,.18f+.3f*heat);
    halo(p,.035f+heat*.10f,255,210,90,205);
}
void drawBeam(Mesh& model,bool hit,V a,V b,const Beam& l,int alpha){
    V d=b-a;float len=d.length();
    if(len<.05f)return;
    V axis=d.normal();
    V right=cross(axis,fabs(axis.z)>.95f?V{0,1,0}:up).normal();
    V vertical=cross(right,axis);
    model.place(l.BeamModel,a,axis,len/clamp(l.BeamLength,.1f,1000),1);
    int rings=int(clamp(l.Layers,1,16)),spokes=int(clamp(l.Spokes,3,32));
    auto ring=[&](float radius,int count,float t,int r,int g,int blue,int opacity){
        for(int i=0;i<count;i++){
            float angle=6.2831853f*i/count+.4f*t;
            V v=(right*cosine(angle)+vertical*sine(angle))*radius;
            line(a+v,b+v,r,g,blue,opacity);
        }
    };
    for(int j=1;j<=rings;++j){
        float t=float(j)/rings;
        auto shade=[&](int c){return int(255*(1-t)+c*t);};
        ring(l.Spread*t,j==1?(spokes>=8?spokes/2:3):spokes,t,
             shade(l.ColorR),shade(l.ColorG),shade(l.ColorB),int(alpha*(1-.65f*t)));
    }
    if(l.CoreWidth>0)ring(l.CoreWidth,8,0,255,255,255,alpha);
    line(a,b,255,255,255,alpha);
    if(cfg.Effects.Lasers&&l.Glow){
        float pulse=.85f+.15f*sine((now%500)*.01256637f);
        halo(a,.09f*pulse,l.ColorR,l.ColorG,l.ColorB,alpha/2);
        line(a,a+axis*clamp(len,0,.4f),255,246,225,int(alpha*pulse));
    }
    if(!l.Glow||l.GlowAlpha<=0)return;
    int n=int(clamp(len/clamp(l.GlowStep,.01f,1000),0,120));
    for(int i=0;i<=n;++i){
        float t=n?float(i)/n:0;
        halo(a+d*t,l.GlowScale*(.75f+.25f*sine(t*9)),l.ColorR,l.ColorG,l.ColorB,l.GlowAlpha*alpha/255);
    }
    halo(a,l.MuzzleGlowScale,l.ColorR,l.ColorG,l.ColorB,int(alpha*.9f));
    if(hit)halo(b,l.ImpactGlowScale,l.ColorR,l.ColorG,l.ColorB,int(clamp(alpha*1.2f,0,170)));
}
}
