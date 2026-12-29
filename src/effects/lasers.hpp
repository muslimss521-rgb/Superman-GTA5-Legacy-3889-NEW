#pragma once
namespace BW::Fx {
struct RedEyes {
    static constexpr Word getColor=0x76BBA2CEE66D47E9ULL,setColor=0x50B56988B170AFDFULL;
    int owner,model,original;
    bool changed;
    void restore(){
        if(changed&&exists(owner)&&call(GET_ENTITY_MODEL,owner)==model&&call(getColor,owner)==28)
            call(setColor,owner,original);
        *this={};
    }
    void render(){
        if(!owner){
            owner=frame.hero;model=call(GET_ENTITY_MODEL,owner);
            original=call(getColor,owner);
            if(original>=0){
                call(setColor,owner,28);
                changed=call(getColor,owner)==28;
            }
        }
        if(changed)return;
        // Story peds may have fixed eye textures. Cover the irises only.
        constexpr int eyes[]={25260,27474};
        for(int eye:eyes)if(call(GET_PED_BONE_INDEX,owner,eye)>=0){
            V iris=vector(GET_PED_BONE_COORDS,owner,eye,0.f,.011f,0.f);
            call(DRAW_MARKER,28,iris,V{},V{},V{.013f,.013f,.013f},195,0,0,255,0,0,2,0,0,0,0);
        }
    }
};
void hotMetal(V p,float heat,Timer& sparks,bool clean=false){
    if(!clean)call(DRAW_LIGHT_WITH_RANGE,p+up*.08f,255,90,8,1.8f,2.f+heat*3.f);
    if(!cfg.Effects.Lasers)return;
    if(sparks.every(125))spark("core","sp_foundry_sparks",p,.18f+.3f*heat);
    if(!clean)halo(p,.035f+heat*.10f,255,210,90,205);
}
void drawBeam(Mesh& model,bool hit,V a,V b,const Beam& l,int alpha,bool clean=false){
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
    if(!l.Glow||l.GlowAlpha<=0)return;
    int n=int(clamp(len/clamp(l.GlowStep,.01f,1000),0,120));
    for(int i=1;i<=n;++i){
        float t=n?float(i)/n:0;
        if(t*len<.35f||(clean&&hit&&(1-t)*len<.25f))continue;
        halo(a+d*t,l.GlowScale*(.75f+.25f*sine(t*9)),l.ColorR,l.ColorG,l.ColorB,l.GlowAlpha*alpha/255);
    }
    if(hit&&!clean)halo(b,l.ImpactGlowScale,l.ColorR,l.ColorG,l.ColorB,int(clamp(alpha*1.2f,0,170)));
}
}
