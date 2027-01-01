// The three BC3 maps are the actual bw_ribbon, bw_corona and bw_glass
// texels from the shipped particle dictionary. All distances use view height.
cbuffer Frame : register(b0) {
    float4 leftPath, leftLayer;
    float4 rightPath, rightLayer;
    float4 front;    // centre, radius, ring opacity
    float4 lenses;   // fast radius, amplitude, slow radius, amplitude
    float4 view;     // aspect, scroll phase, unused
}
Texture2D ribbonMap : register(t0);
Texture2D ringMap : register(t1);
Texture2D normalMap : register(t2);
Texture2D scene : register(t3);
SamplerState linearClamp : register(s0);

struct Pixel {float4 pos:SV_POSITION; float2 uv:TEXCOORD0;};
Pixel VSMain(uint id:SV_VertexID) {
    Pixel p;
    p.uv=float2((id<<1)&2,id&2);
    p.pos=float4(p.uv*float2(2,-2)+float2(-1,1),0,1);
    return p;
}

float trail(float2 uv,float4 path,float4 layer,float2 metric) {
    if(layer.y+layer.z<=0)return 0;
    float2 v=path.zw*metric, q=(uv-path.xy)*metric;
    float length2=max(dot(v,v),.000001);
    float t=dot(q,v)/length2;
    if(t<0||t>1)return 0;
    float side=dot(q,float2(-v.y,v.x))*rsqrt(length2);
    float width=layer.x*(.72+1.15*t);
    float y=side/max(width,.0001);
    if(abs(y)>1)return 0;
    float u=frac(1.7*t-view.y);
    float soft=ribbonMap.SampleLevel(linearClamp,float2(u,.5+.5*y),0).a;
    float core=ribbonMap.SampleLevel(linearClamp,float2(u,.5+.5*y/max(layer.w,.1)),0).a;
    float envelope=smoothstep(0,.035,t)*(1-smoothstep(.15,1,t));
    return saturate(soft*layer.y*.88+core*layer.z*.94)*envelope;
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
    float feet=max(trail(p.uv,leftPath,leftLayer,metric),trail(p.uv,rightPath,rightLayer,metric));
    float vapor=0;
    if(front.w>0) {
        float2 local=d*(.3555/max(front.z,.001));
        float outside=ringMap.SampleLevel(linearClamp,.5+local,0).a;
        float inside=ringMap.SampleLevel(linearClamp,.5+float2(-local.y,local.x)*1.20,0).a;
        vapor=saturate(outside*.92+inside*.63)*front.w;
    }
    float opacity=1-(1-feet)*(1-vapor);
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
