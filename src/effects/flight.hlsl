// The four BC3 maps use the shipped dictionary's original texels.
// All distances use viewport height.
cbuffer Frame : register(b0) {
    float4 leftPath, leftLayer;
    float4 rightPath, rightLayer;
    float4 leftHand, leftHandLayer, rightHand, rightHandLayer;
    float4 port, portFoam, starboard, starboardFoam;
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
    // Each plume widens from a small heel source. Mirror the inner part of
    // the mist map so fast advection does not expose a hard tile boundary.
    float2 flow=float2(t*2.9-view.y+seed,side/layer.x*.55+seed);
    float2 tex=.22+.56*abs(frac(flow)*2-1);
    float puff=mistMap.SampleLevel(linearClamp,tex,0).a;
    float curl=sin(21*t-13*view.z+seed);
    float sway=sin(12*t-7*view.z-seed);
    float width=layer.x*(.39+1.84*t)*(1+t*(.16*(puff-.4)+.04*sway));
    float y=side/max(width,.0001)-t*(.09*curl+.15*(puff-.4));
    if(abs(y)>1.3)return 0;
    float u=frac(1.7*t-view.y+seed+.028*curl);
    float filaments=ribbonMap.SampleLevel(linearClamp,float2(u,.5+.42*y),0).a;
    float detail=mistMap.SampleLevel(linearClamp,
        .5+float2(.26*sin(31*t-23*view.z+seed),.38*y+.055*curl),0).a;
    // The thin ribbon contributes texture, never an opaque line. Keep
    // the centre connected even where consecutive puffs are thin.
    float spread=y/max(.10,layer.w);
    float core=layer.z*(.44*exp2(-1.30*spread*spread)+.12*filaments);
    float fringe=layer.y*exp2(-2.2*y*y)*(.51+.29*detail+.24*puff);
    // The projected ray passes the frame edge near t=0.714. Keep the
    // plume visible there. Release fading still comes from layer.yz.
    float tail=1-smoothstep(.69,1,t);
    float fade=smoothstep(0,.016,t)*tail*(1-smoothstep(.8,1.3,abs(y)));
    return (core+(1-core)*fringe)*fade*(.85+.11*puff+.09*detail+.025*sway);
}
float foam(float2 uv,float4 path,float4 layer,float2 metric,float seed) {
    if(layer.y<=0)return 0;
    float2 v=path.zw*metric, q=(uv-path.xy)*metric;
    float length2=max(dot(v,v),.000001);
    float t=dot(q,v)/length2;
    if(t<0||t>=1)return 0;
    float side=dot(q,float2(-v.y,v.x))*rsqrt(length2);
    float y=side/(layer.x*(.52+1.55*t));
    if(abs(y)>1.25)return 0;
    float2 flow=float2(t*4.2-view.y+seed,.45*y+seed);
    float bubbles=mistMap.SampleLevel(linearClamp,.13+.74*abs(frac(flow)*2-1),0).a;
    float curl=.16*sin(24*t+seed-6*view.z)+.23*(bubbles-.5);
    float ridge=exp2(-9*(y-curl)*(y-curl));
    return layer.y*(.52*ridge+.48*bubbles)*(1-smoothstep(.15,1.15,abs(y)))
        *smoothstep(0,.045,t)*(1-smoothstep(.58,1,t));
}
// Circular rows of overlapping mist puffs. Each row wraps an integer
// number of times, so the join across atan2's branch cut stays invisible.
float puffs(float turn,float count,float offset,float radial) {
    float2 uv=float2(frac(turn*count+offset),.5+radial);
    return mistMap.SampleLevel(linearClamp,uv,0).a;
}
float cloudFront(float2 d) {
    float2 q=d/max(.001,front.z);
    float r=length(q);
    if(r<=.47||r>=1.47)return 0;
    float turn=atan2(q.y,q.x)*.159154943;
    float roll=.12*sin(5*view.z)+.49*front.z;
    float2 dir=q/r;
    float2 side=float2(-dir.y,dir.x);
    float a=mistMap.SampleLevel(linearClamp,.5+.23*dir+.09*roll*side,0).a;
    float b=mistMap.SampleLevel(linearClamp,.5+.24*side+.04*dir,0).a;
    float offset=r-.95-.14*(a-.4)-.12*(b-.4);
    float outer=puffs(turn,16,roll,(offset-.07)*1.48);
    float inner=puffs(turn,21,.58-roll,(offset+.09)*1.72);
    float flecks=puffs(turn,36,roll*1.6+.31,offset*2.07);
    float2 local=.3555*(dir*(1+offset)+side*.08*roll);
    float rim=ringMap.SampleLevel(linearClamp,.5+local,0).a;
    // Keep an open centre. The two soft pressure bands share a turbulent
    // edge but shear independently as their projected radius grows.
    float fog=exp2(-28*offset*offset)*(.14+.12*a+.09*b);
    float mask=smoothstep(.47,.67,r)*(1-smoothstep(1.21,1.47,r));
    return mask*min(.83,fog+.41*outer+.38*inner+.19*flecks+.085*rim);
}
float2 refractOffset(float2 d,float radius,float gain) {
    if(gain<=0)return 0;
    float2 st=.5+d*(.295/max(radius,.001));
    float4 n=normalMap.SampleLevel(linearClamp,st,0);
    // A coherent compression followed by rarefaction survives filtering of
    // the BC3 normal map on a small or rapidly expanding ring.
    float dist=length(d);
    float r=dist/max(radius,.001);
    float a=(r-.85)*5.5, b=(r-1.11)*5.9;
    float slope=exp2(-a*a)-exp2(-b*b);
    float2 radial=d/max(dist,.0001);
    return gain*((n.rg*2-1)*(.78*n.a)+.48*radial*slope);
}
float4 PSMain(Pixel p):SV_TARGET {
    float2 metric=float2(view.x,1);
    float2 d=(p.uv-front.xy)*metric;
    float feet=max(trail(p.uv,leftPath,leftLayer,metric,0),trail(p.uv,rightPath,rightLayer,metric,2.35));
    float hands=max(trail(p.uv,leftHand,leftHandLayer,metric,1.16),trail(p.uv,rightHand,rightHandLayer,metric,3.54));
    float wash=max(foam(p.uv,port,portFoam,metric,.31),foam(p.uv,starboard,starboardFoam,metric,.78));
    float vapor=0;
    if(front.w>0)vapor=cloudFront(d)*front.w;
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
    float opacity=1-(1-feet)*(1-hands)*(1-wash)*(1-vapor)*(1-mist);
    // Neutral vapour with a grey fringe for contrast against bright skies.
    float3 tint=lerp(float3(.58,.61,.65),float3(.94,.93,.91),smoothstep(.06,.48,opacity));
    if(lenses.y+lenses.w>0) {
        float2 delta=refractOffset(d,lenses.x,lenses.y)+refractOffset(d,lenses.z,lenses.w);
        float3 rgb=scene.SampleLevel(linearClamp,p.uv+delta/metric,0).rgb;
        return float4(lerp(rgb,tint,opacity),1);
    }
    return float4(tint,opacity);
}

// A second, tightly bounded pass over confirmed ground fragments. The
// native world mark remains depth tested. This pass restores its contrast
// when terrain detail covers the surface or the game drops DRAW_POLY.
cbuffer Fractures : register(b1) {
    uint cutCount;
    float playerDepth, groundAspect, groundPad;
    float4 silhouette;    // centre X, top, bottom and half-width
    float4 edges[564];    // three marks, 47 cuts each, four corners per cut
}
struct CrackPixel {
    float4 pos : SV_POSITION;
    float3 coord : TEXCOORD0;
    float2 local : TEXCOORD1;
    nointerpolation float2 style : TEXCOORD2;
};
CrackPixel VSCrack(uint id:SV_VertexID) {
    uint k=id%6, index=id/6;
    uint corner=k==0?0:(k==1||k==4)?1:k==5?3:2;
    float4 v=edges[index*4+corner];
    CrackPixel p;
    // The hardware clips fragments crossing the near plane and viewport.
    p.pos=float4(v.xy,v.z-.05,v.z);
    p.coord=v.xyz;
    p.local=float2((corner&1)?1:-1,corner>=2?1:0);
    p.style=float2(v.w,float(index)*1.781);
    return p;
}
float4 PSCrack(CrackPixel p):SV_TARGET {
    float opacity=abs(p.style.x);
    if(playerDepth>0 && p.coord.z>playerDepth-.38) {
        float2 at=p.coord.xy/max(.05,p.coord.z);
        float dx=(at.x-silhouette.x)*groundAspect;
        float dy=at.y-clamp(at.y,silhouette.z,silhouette.y);
        float radius=max(.001,silhouette.w);
        opacity*=smoothstep(.72,1.08,length(float2(dx,dy))/radius);
    }
    // Local, time-independent grain stays fixed as the camera moves.
    float t=p.local.y, seed=p.style.y;
    float chip=.09*sin(36*t+seed)+.035*sin(91*t-3*seed);
    float side=p.local.x+chip;
    float rim=p.style.x>0?smoothstep(.55,.88,side):0;
    float3 color=lerp(float3(.047,.040,.032),float3(.65,.56,.45),rim*.82);
    return float4(color,opacity*(1-smoothstep(.81,1.02,abs(side))));
}
