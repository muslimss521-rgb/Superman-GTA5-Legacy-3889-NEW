// Headless D3D11 test. The WARP rasterizer executes the release shaders and
// reads a real render target back. No game installation or desktop is needed.
#include "../src/effects/screen_d3d.cpp"
#include <cstdio>
#include <cstdlib>
#include <vector>

using namespace BW::Screen;
using Microsoft::WRL::ComPtr;
static void check(bool result,const char* why){
    if(!result){std::fprintf(stderr,"FAIL %s\n",why);std::exit(1);}
}
static void (*callback)(void*)=nullptr;
__declspec(dllexport) void presentCallbackRegister(void (*cb)(void*)){callback=cb;}
__declspec(dllexport) void presentCallbackUnregister(void (*cb)(void*)){
    check(callback==cb,"removed wrong callback");callback=nullptr;
}

int main(){
    attach(GetModuleHandleA(nullptr));
    check(callback&&!available(),"ScriptHookV Present callback signatures");
    // No frame has been submitted. An idle callback verifies the dispatch
    // path without dereferencing any swap chain or modifying the context.
    int idle=0;
    callback(&idle);check(available(),"idle callback");
    detach();check(!callback&&!available(),"unregister");
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> immediate;
    check(SUCCEEDED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,
          D3D11_SDK_VERSION,&device,nullptr,&immediate)),"WARP creation");
    Renderer graphics;
    for(unsigned w:{640u,800u}){
        constexpr unsigned h=400;
        std::vector<unsigned> original(w*h);
        for(unsigned y=0;y<h;++y)for(unsigned x=0;x<w;++x){
            unsigned grey=(((x/5)+(y/5))&1)?52:140;
            original[y*w+x]=0xd0000000u|grey*0x010101u;
        }
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width=w;desc.Height=h;
        desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;
        desc.Format=w==640?DXGI_FORMAT_R8G8B8A8_UNORM:DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.BindFlags=D3D11_BIND_RENDER_TARGET;
        ComPtr<ID3D11Texture2D> back,cpu;
        check(SUCCEEDED(device->CreateTexture2D(&desc,nullptr,&back)),"back buffer");
        desc.Usage=D3D11_USAGE_STAGING;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;desc.BindFlags=0;
        check(SUCCEEDED(device->CreateTexture2D(&desc,nullptr,&cpu)),"readback buffer");
        auto test=[&](Packet p,const char* name,bool lens=false,bool wake=false){
            immediate->UpdateSubresource(back.Get(),0,nullptr,original.data(),w*4,0);
            immediate->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);
            check(graphics.draw(back.Get(),p),"draw");
            D3D11_PRIMITIVE_TOPOLOGY topology;
            immediate->IAGetPrimitiveTopology(&topology);
            check(topology==D3D11_PRIMITIVE_TOPOLOGY_LINELIST,"context state restore");
            immediate->CopyResource(cpu.Get(),back.Get());
            D3D11_MAPPED_SUBRESOURCE read{};
            check(SUCCEEDED(immediate->Map(cpu.Get(),0,D3D11_MAP_READ,0,&read)),"read pixels");
            int left=0,right=0,tailLeft=0,tailRight=0,edgeLeft=0,edgeRight=0;
            unsigned long long diff=0;
            int innerCloud=0,outerCloud=0,baseWidth=0,nearWidth=0;
            bool shoulder=wake&&p.foot[1].dx<0;
            bool ringOnly=p.ring>0&&!p.fast&&!p.slow;
            for(unsigned y=0;y<h;++y){
                auto row=reinterpret_cast<unsigned*>(static_cast<unsigned char*>(read.pData)+read.RowPitch*y);
                for(unsigned x=0;x<w;++x){
                    auto sample=row[x];
                    check((sample>>24)==0xd0,"scene alpha changed");
                    if(lens)check((sample&255)<=141&&(sample&255)>=51,"lens painted over the scene");
                    if(std::abs(int(sample&255)-int(original[y*w+x]&255))<4)continue;
                    check(x>2&&y>2&&x<w-3&&(wake||y<h-3),"screen corner changed");
                    if(x<w/2)++left;else ++right;
                    if(ringOnly){
                        float dx=x+.5f-w*p.x,dy=y+.5f-h*p.y;
                        float r2=(dx*dx+dy*dy)/(h*h*p.radius*p.radius);
                        check(r2>.46f*.46f,"ring painted inside its open centre");
                        if(r2<.85f*.85f)++innerCloud;
                        if(r2>1.09f*1.09f)++outerCloud;
                    }
                    if(wake){
                        if(y==h-1){
                            float t=(y+.5f-h*p.foot[0].y)/(h*p.foot[0].dy);
                            float mid=.5f*w*(p.foot[0].x+p.foot[1].x+t*(p.foot[0].dx+p.foot[1].dx));
                            if(x<mid)++edgeLeft;else ++edgeRight;
                        }
                        if(shoulder){
                            if(y>h*.60f&&y<h*.65f)++baseWidth;
                            if(y>h*.76f&&y<h*.81f)++nearWidth;
                            if(y>h*.87f){
                                float t=(y+.5f-h*p.foot[0].y)/(h*p.foot[0].dy);
                                float split=.5f*w*(p.foot[0].x+p.foot[1].x+t*(p.foot[0].dx+p.foot[1].dx));
                                if(x<split)++tailLeft;else ++tailRight;
                            }
                        }else if(y>h*.87f){
                            if(x<w/2)++tailLeft;else ++tailRight;
                        }
                    }
                    diff+=std::abs(int(sample&255)-int(original[y*w+x]&255));
                    if(p.mist>0&&!p.ring&&!p.foot[0].inner){
                        check(x!=w/2||y!=h/2,"cloud covers the body centre");
                        check(std::abs(int(sample&255)-int(original[y*w+x]&255))<88,"cloud too opaque");
                    }
                }
            }
            immediate->Unmap(cpu.Get(),0);
            std::printf("WARP %ux%u %s: %d / %d changed pixels\n",w,h,name,left,right);
            if(shoulder)check(left>100&&right==0&&baseWidth>0&&nearWidth>baseWidth,"shoulder wake shape");
            else if(p.live())check(left>100&&right>100,"missing effect on one side");
            else check(!left&&!right,"inactive shader");
            if(wake){
                check(tailLeft>20&&tailRight>20,"wake disappeared too early");
                check(edgeLeft>=3&&edgeRight>=3,"both wakes must reach the last pixel row");
            }
            if(ringOnly)check(innerCloud>280&&outerCloud>280,"missing soft ring shoulders");
            return diff;
        };
        Packet p{};
        test(p,"off");
        Packet road{};
        auto& m=road.ground;
        m.count=2;m.aspect=float(w)/h;
        for(int i=0;i<2;++i){
            float sign=i?1.f:-1.f;
            auto v=m.vertices+4*i;
            v[0]={.03f*sign,-.10f,1.f,.95f};v[1]={.15f*sign,-.10f,1.f,.95f};
            v[2]={.42f*sign,-.51f,1.f,.95f};v[3]={.48f*sign,-.51f,1.f,.95f};
        }
        auto dark=test(road,"ground cracks on foot");
        m.heroDepth=.95f;m.heroX=0;m.top=.4f;m.bottom=-.3f;m.radius=.32f;
        check(test(road,"cracks behind the player")<dark,"player mask did not cover ground");
        m.heroDepth=0;
        for(auto& v:m.vertices)v.alpha*=.38f;
        check(test(road,"fading cracks")<dark,"cracks do not fade");
        p.foot[0]={.47f,.49f,-.08f,.23f,.025f,.55f,1,.5f};
        p.foot[1]={.53f,.49f,.08f,.23f,.025f,.55f,1,.5f};
        auto full=test(p,"heels at full strength");
        for(auto& foot:p.foot){foot.outer*=.75f;foot.inner*=.75f;}
        auto light=test(p,"translucent heels");
        check(light<full,"vapor opacity has no effect");
        p.angle=.63f;p.phase=.35f;
        check(test(p,"flowing heels")!=light,"static wake");
        Packet wrists{};
        wrists.hand[0]={.43f,.43f,-.21f,.31f,.017f,.68f,.35f,.5f};
        wrists.hand[1]={.57f,.43f,.21f,.31f,.017f,.68f,.35f,.5f};
        test(wrists,"two independent hand trails");
        wrists.foot[0]=p.foot[0];wrists.foot[1]=p.foot[1];
        check(test(wrists,"both hands and feet")>light,"hand trails obscured");
        Packet water{};
        water.wake[0]={.48f,.64f,-.19f,.24f,.043f,.72f,0,0};
        water.wake[1]={.52f,.64f,.19f,.24f,.043f,.72f,0,0};
        auto foamPixels=test(water,"water pressure wake");
        water.phase=.32f;
        check(test(water,"moving foam")!=foamPixels,"static water");
        Packet nearView{};
        nearView.foot[0]={.48f,.59f,-.062f,.41f,.021f,.41f,.75f,.5f};
        nearView.foot[1]={.52f,.59f,.068f,.41f,.021f,.41f,.75f,.5f};
        auto extend=[](Packet& shot){
            for(auto& foot:shot.foot){foot.dx*=1.4f;foot.dy*=1.4f;}
        };
        extend(nearView);
        test(nearView,"both heel wakes through the bottom edge",false,true);
        // Both wakes exit to the left of the reticle in straight flight.
        Packet rear{};
        rear.foot[0]={.461f,.586f,-.185f,.414f,.018f,.41f,.75f,.5f};
        rear.foot[1]={.475f,.586f,-.121f,.414f,.018f,.41f,.75f,.5f};
        extend(rear);
        test(rear,"right shoulder view through last row",false,true);
        Packet mist{};mist.mistX=mist.mistY=.5f;mist.mistRadius=.13f;mist.mist=.35f;
        auto cloud=test(mist,"mist");
        mist.angle=.72f;
        check(test(mist,"shifted mist")!=cloud,"static mist");
        auto checker=original;
        std::fill(original.begin(),original.end(),0xd0f7f7f7u);
        test(p,"heels against bright sky");
        test(nearView,"long wakes against bright sky",false,true);
        test(rear,"both wakes at screen edge on bright sky",false,true);
        test(mist,"mist against bright sky");
        p={};p.x=p.y=.5f;p.radius=.25f;p.ring=.78f;
        test(p,"rings against bright sky");
        original=checker;
        auto rings=test(p,"open billowing front");
        p.angle=.3f;
        check(test(p,"moving rims")!=rings,"static rings");
        p.ring=0;p.fastRadius=.26f;p.fast=.044f;
        auto fast=test(p,"fast refraction",true);
        p.fast=0;p.slowRadius=.29f;p.slow=.026f;
        auto slow=test(p,"slow refraction",true);
        check(fast!=slow&&fast>100000&&slow>100000,"weak refraction");
        p.ring=.78f;p.fast=.044f;
        auto combined=test(p,"rings with both lenses");
        p.ground=m;
        check(test(p,"refraction with old cracks")!=combined,"refraction erased ground marks");
        p.ground={};p.fast=p.slow=0;
        check(combined!=test(p,"same ring without lenses"),"no refraction through cloud");
    }
    std::puts("PASS D3D11, independent BC3 masks, refraction, resize and state restoration");
}
