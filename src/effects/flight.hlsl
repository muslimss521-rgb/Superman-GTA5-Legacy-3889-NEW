// The four BC3 maps use the shipped dictionary's original texels.
// All distances use viewport height.
cbuffer Frame : register(b0) {
    float4 leftPath, leftLayer;
    float4 rightPath, rightLayer;
    float4 front;    // centre, radius, ring opacity
    float4 lenses;   // fast radius, amplitude, slow radius, amplitude
    float4 view;     // aspect, scroll phase, flow angle, unused
    float4 cloud;    // position, radius and opacity
}
Texture2D ribbonMap : register(t0);
Texture2D ringMap : register(t1);
Texture2D normalMap : register(t2);
Texture2D scene : register(t3);
Texture2D mistMap : register(t4);
SamplerState linearClamp : register(s0);

struct Pixel {float4 pos:SV_POSITION; float2 uv:TEXCOORD0;};
Pixel VSMain(uint id:SV_VertexID) {
    Pixel p;
    p.uv=float2((id<<1)&2,id&2);
    p.pos=float4(p.uv*float2(2,-2)+float2(-1,1),0,1);
    return p;
}

float trail(float2 uv,float4 path,float4 layer,float2 metric,float seed) {
    if(layer.y+layer.z<=0)return 0;
    float2 v=path.zw*metric, q=(uv-path.xy)*metric;
    float length2=max(dot(v,v),.000001);
    float t=dot(q,v)/length2;
    if(t<0||t>1)return 0;
    float side=dot(q,float2(-v.y,v.x))*rsqrt(length2);
    if(abs(side)>2.4*layer.x)return 0;
    // The projected leg fixes the centreline. Let only the fringes disperse.
    float swell=sin(16*t-11*view.z+seed);
    float curl=sin(28*t-17*view.z-seed);
    float width=layer.x*(.72+1.15*t)*(1+t*(.07*curl+.045*swell));
    float y=side/max(width,.0001);
    if(abs(y)>1)return 0;
    float u=frac(1.7*t-view.y+seed+.032*curl);
    float soft=ribbonMap.SampleLevel(linearClamp,float2(u,.5+.5*y),0).a;
    float core=ribbonMap.SampleLevel(linearClamp,float2(u,.5+.5*y/max(layer.w,.1)),0).a;
    // Stay continuous behind the feet. Break up and vanish at the camera.
    float evaporate=smoothstep(.43,1,t);
    float breakup=1-evaporate*(.29+.17*curl+.12*swell);
    float envelope=smoothstep(0,.012,t)*(1-evaporate)*breakup;
    float body=core*layer.z*.88;
    float fringe=soft*layer.y*.82*(1-.18*evaporate);
    return (body+(1-body)*fringe)*envelope*(.96+.04*swell);
}
float2 refractOffset(float2 d,float radius,float gain) {
    if(gain<=0)return 0;
    float2 st=.5+d*(.295/max(radius,.001));
    float4 n=normalMap.SampleLevel(linearClamp,st,0);
    return (n.rg*2-1)*(gain*n.a);
}
float4 PSMain(Pixel p):SV_TARGET {
    float2 metric=float2(view.x,1);
    float2 d=(p.uv-front.xy)*metric;
    float feet=max(trail(p.uv,leftPath,leftLayer,metric,0),trail(p.uv,rightPath,rightLayer,metric,2.35));
    float vapor=0;
    if(front.w>0) {
        float2 local=d*(.3555/max(front.z,.001));
        // The two rims shear in opposite directions as the front expands.
        float2 swirl=float2(-local.y,local.x);
        float shift=.11*saturate(front.z)+.035*sin(5*view.z);
        float outside=ringMap.SampleLevel(linearClamp,.5+local+shift*swirl,0).a;
        float inside=ringMap.SampleLevel(linearClamp,.5+swirl*1.20+shift*local,0).a;
        vapor=saturate(outside*.92+inside*.63)*front.w;
    }
    float mist=0;
    if(cloud.w>0) {
        float2 q=(p.uv-cloud.xy)*metric/max(.001,cloud.z);
        float r2=dot(q,q);
        if(r2<1) {
            float2 drift=.075*float2(sin(7*view.z),cos(11*view.z));
            float a=mistMap.SampleLevel(linearClamp,.5+q*float2(.45,.59)+drift,0).a;
            float b=mistMap.SampleLevel(linearClamp,.5+float2(q.y,-q.x)*.56-drift,0).a;
            // Keep the centre clear so the body remains readable.
            float edge=smoothstep(.01,.18,r2)*(1-smoothstep(.52,1,r2));
            mist=cloud.w*(a*.66+b*.45)*edge;
        }
    }
    float opacity=1-(1-feet)*(1-vapor)*(1-mist);
    // Give the thin condensation fringe a blue-grey edge so the white
    // centre remains distinct even on a bright overcast sky.
    float3 tint=lerp(float3(.48,.60,.69),float3(.97,.99,1),smoothstep(.10,.60,opacity));
    if(lenses.y+lenses.w>0) {
        float2 delta=refractOffset(d,lenses.x,lenses.y)+refractOffset(d,lenses.z,lenses.w);
        float3 rgb=scene.SampleLevel(linearClamp,p.uv+delta/metric,0).rgb;
        return float4(lerp(rgb,tint,opacity),1);
    }
    return float4(tint,opacity);
}
