#pragma once
namespace BW::Fx {
float modeSpeed(bool super){
    float kmh=super?cfg.SuperBoost.SpeedKmh:cfg.Boost.SpeedKmh;
    if(kmh>0)return clamp(kmh,1,3600)/3.6f;
    return clamp((super?cfg.Flight.SupersonicSpeed*clamp(cfg.SuperBoost.SpeedScale,.1f,5):
                  cfg.Boost.Speed)*flight.speedScale(),1,2000);
}
void stopFeet();
void loadVapor(){
    bool custom=call(HAS_NAMED_PTFX_ASSET_LOADED,pack)!=0;
    if(!custom&&!fx.requestedPack){
        call(REQUEST_NAMED_PTFX_ASSET,pack);
        fx.requestedPack=true;
    }
    if(custom!=fx.custom){
        stopFeet();
        fx.spray.stop();
        fx.custom=custom;
        logLine(custom?"blackwhitefx loaded":"blackwhitefx lost, using fallback");
    }
    if(custom)return;
    bool ready=call(HAS_NAMED_PTFX_ASSET_LOADED,vapor)!=0;
    if(ready&&!fx.loaded)logLine("blackwhite_fx loaded");
    fx.loaded=ready;
    if(!ready&&fx.requests<4){
        call(REQUEST_NAMED_PTFX_ASSET,vapor);
        ++fx.requests;
    }else if(!ready&&fx.requests==4){
        logLine("blackwhitefx and blackwhite_fx unavailable, using geometry");
        ++fx.requests;
    }
}
// Resample by metres so even a single 16 m physics step has a graded plume.
// Width stays in the camera plane and the strip ends before the near plane.
V behind(const Path& path,V axis,float distance){
    V p=path.p[0];
    for(int i=1;i<path.count;i++){
        V step=path.p[i]-p;
        float len=step.length();
        if(len<.001f)continue;
        if(distance<=len)return p+step*(distance/len);
        distance-=len;p=path.p[i];axis=step*(-1/len);
    }
    return p-axis*distance;
}
void plume(const Path& path,V axis,float length,float strength,float width){
    if(!path.count||length<.01f||strength<.005f)return;
    V a=path.p[0];
    float depth=(a-frame.cam).dot(frame.dir);
    if(depth<=.95f)return;
    V edge{},drift{};
    float phase=float(now%4000)*.0015707963f*3+(a-frame.pos).dot(frame.right)*5;
    for(int j=1;j<=7;j++){
        float t=j/7.f;
        V b=behind(path,axis,length*t);
        float next=(b-frame.cam).dot(frame.dir);
        bool clip=next<.95f;
        if(clip){
            if(depth<=.95f)break;
            float fraction=(depth-.95f)/(depth-next);
            b=a+(b-a)*fraction;
            t=(j-1+fraction)/7.f;
            next=.95f;
        }
        V across=cross(frame.dir,b-a);
        if(across.length()<.001f)across=frame.right;
        across=across.normal();
        if(j==1)edge=across*.065f;
        if(across.dot(edge)<0)across=across*(-1);
        float swirl=sine(10*t-phase)+.45f*cosine(19*t-2*phase);
        V end=across*(.065f+width*t*(1+.14f*swirl));
        V shift=end*(.22f*t*sine(13*t-phase));
        float distanceFade=clamp(((depth+next)*.5f-.95f)/2.5f,0,1);
        float fade=strength*(1-t*t)*distanceFade*(.9f+.1f*swirl);
        // Low-opacity outer layers break up the hard edges of the old beams.
        constexpr float weight[]={9,17,26,32,28};
        for(int k=0;k<5;k++){
            float r=1.17f-.225f*k;
            V start=a+drift*(1.3f-r),finish=b+shift*(1.3f-r);
            mistQuad(start-edge*r,finish-end*r,finish+end*r,start+edge*r,int(weight[k]*fade));
        }
        drift=shift;
        if(clip)break;
        a=b;edge=end;depth=next;
    }
}
void stopFeet(){
    for(auto& path:fx.soles)path={};
    for(auto& foot:fx.feet)foot.stop();
    for(auto& retry:fx.retry)retry={};
}
float trailScale(float speed){
    const auto& e=cfg.Effects;
    float t=clamp(speed/clamp(e.AirTrailDynamicSizeMaxSpeed,1,2000),0,1);
    float multiplier=clamp(e.AirTrailDynamicSizeMultiplier,1,10);
    return clamp(e.AirTrailSize*(1+(multiplier-1)*t),.05f,10);
}
void boost(V axis,float speed,bool super){
    constexpr int soles[]={14201,52301};
    float fraction=clamp(speed/modeSpeed(super),0,1);
    float limit=clamp(super?cfg.Effects.SuperBoostTrailMax:cfg.Effects.BoostTrailMax,0,20);
    fx.tail=limit*(.4f+.6f*fraction)*fx.compression;
    if(fx.tail<.01f){stopFeet();return;}
    float density=clamp(cfg.Effects.TrailDensity,0,2);
    if(!density){stopFeet();return;}
    float strength=density*fx.compression*(.76f+.24f*fraction)*(super?1.22f:1.f);
    float scale=(super?1.32f:1.08f)*(.8f+.2f*fraction);
    if(fx.custom)scale=trailScale(speed);
    for(int i=0;i<2;i++){
        auto& foot=fx.feet[i];
        int bone=int(call(GET_PED_BONE_INDEX,frame.hero,soles[i]));
        auto& path=fx.soles[i];
        if(bone<0){foot.stop();path={};continue;}
        V p=vector(GET_PED_BONE_COORDS,frame.hero,soles[i],0.f,0.f,-.055f);
        path.add(p);
        if(!fx.custom&&!fx.loaded)foot.stop();
        if(foot.id&&!call(loopAlive,foot.id))foot.id=0;
        if(!foot.id&&(fx.custom||fx.loaded)&&fx.retry[i].every(750)){
            Text name=fx.custom?"air_trail":"bw_condensation";
            call(SELECT_PARTICLE,fx.custom?pack:vapor);
            foot.id=call(loopBone,name,frame.hero,V{0,0,-.055f},V{},bone,scale,0,0,0);
            if(!foot.id)logLine("Foot particle failed to start",name);
        }
        // A moving ribbon may be edge-on or disappear between physics samples.
        float core=fx.custom&&foot.id?.68f:1.f;
        plume(path,axis,fx.tail,strength*core,super?.29f:.22f);
        if(foot.id){
            call(loopAlpha,foot.id,clamp(strength,0,1));
            call(loopScale,foot.id,scale);
        }
    }
}
}
