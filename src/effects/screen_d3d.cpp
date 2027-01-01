#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <wrl/client.h>
#include <atomic>
#include <algorithm>
#include <cmath>
#include "screen.hpp"

namespace BW::Screen {
using Microsoft::WRL::ComPtr;
namespace Data {
#include "flight_data.inc"
}

namespace {
struct Renderer {
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> deferred;
    ComPtr<ID3D11VertexShader> vertex;
    ComPtr<ID3D11PixelShader> pixel;
    ComPtr<ID3D11VertexShader> groundVertex;
    ComPtr<ID3D11PixelShader> groundPixel;
    ComPtr<ID3D11Buffer> constants,groundConstants;
    ComPtr<ID3D11SamplerState> sampler;
    ComPtr<ID3D11RasterizerState> raster;
    ComPtr<ID3D11BlendState> blend;
    ComPtr<ID3D11ShaderResourceView> maps[4],source;
    ComPtr<ID3D11Texture2D> copy;
    UINT width=0,height=0;
    DXGI_FORMAT format=DXGI_FORMAT_UNKNOWN;

    bool texture(int slot,const unsigned char* bytes,UINT size){
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width=desc.Height=size;
        desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;
        desc.Format=DXGI_FORMAT_BC3_UNORM;
        desc.Usage=D3D11_USAGE_IMMUTABLE;desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA init{bytes,size*4,size*size};
        ComPtr<ID3D11Texture2D> tex;
        return SUCCEEDED(device->CreateTexture2D(&desc,&init,&tex))&&
               SUCCEEDED(device->CreateShaderResourceView(tex.Get(),nullptr,&maps[slot]));
    }
    bool init(ID3D11Device* d){
        device=d;
        if(FAILED(d->CreateDeferredContext(0,&deferred))||
           FAILED(d->CreateVertexShader(Data::vs,sizeof(Data::vs),nullptr,&vertex))||
           FAILED(d->CreatePixelShader(Data::ps,sizeof(Data::ps),nullptr,&pixel))||
           FAILED(d->CreateVertexShader(Data::groundVS,sizeof(Data::groundVS),nullptr,&groundVertex))||
           FAILED(d->CreatePixelShader(Data::groundPS,sizeof(Data::groundPS),nullptr,&groundPixel)))return false;
        D3D11_BUFFER_DESC cb{};
        cb.ByteWidth=sizeof(Packet)-sizeof(Ground);cb.Usage=D3D11_USAGE_DEFAULT;
        cb.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
        if(FAILED(d->CreateBuffer(&cb,nullptr,&constants)))return false;
        cb.ByteWidth=sizeof(Ground);
        if(FAILED(d->CreateBuffer(&cb,nullptr,&groundConstants)))return false;
        D3D11_SAMPLER_DESC samp{};
        samp.Filter=D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
        samp.AddressU=samp.AddressV=samp.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;
        samp.ComparisonFunc=D3D11_COMPARISON_NEVER;samp.MaxAnisotropy=1;
        D3D11_RASTERIZER_DESC rs{};
        rs.FillMode=D3D11_FILL_SOLID;rs.CullMode=D3D11_CULL_NONE;
        rs.DepthClipEnable=TRUE;rs.ScissorEnable=TRUE;
        D3D11_BLEND_DESC bs{};
        auto& rt=bs.RenderTarget[0];
        rt.BlendEnable=TRUE;rt.SrcBlend=D3D11_BLEND_SRC_ALPHA;rt.DestBlend=D3D11_BLEND_INV_SRC_ALPHA;
        rt.SrcBlendAlpha=D3D11_BLEND_ZERO;rt.DestBlendAlpha=D3D11_BLEND_ONE;
        rt.BlendOp=rt.BlendOpAlpha=D3D11_BLEND_OP_ADD;
        rt.RenderTargetWriteMask=D3D11_COLOR_WRITE_ENABLE_RED|D3D11_COLOR_WRITE_ENABLE_GREEN|D3D11_COLOR_WRITE_ENABLE_BLUE;
        return SUCCEEDED(d->CreateSamplerState(&samp,&sampler))&&
               SUCCEEDED(d->CreateRasterizerState(&rs,&raster))&&
               SUCCEEDED(d->CreateBlendState(&bs,&blend))&&
               texture(0,Data::ribbon,Data::ribbonSize)&&texture(1,Data::corona,Data::coronaSize)&&
               texture(2,Data::glass,Data::glassSize)&&texture(3,Data::mist,Data::mistSize);
    }
    bool scene(const D3D11_TEXTURE2D_DESC& desc){
        if(copy&&source&&width==desc.Width&&height==desc.Height&&format==desc.Format)return true;
        source.Reset();copy.Reset();
        D3D11_TEXTURE2D_DESC temp{};
        temp.Width=desc.Width;temp.Height=desc.Height;temp.Format=desc.Format;
        temp.MipLevels=temp.ArraySize=temp.SampleDesc.Count=1;
        temp.BindFlags=D3D11_BIND_SHADER_RESOURCE;
        if(FAILED(device->CreateTexture2D(&temp,nullptr,&copy))||
           FAILED(device->CreateShaderResourceView(copy.Get(),nullptr,&source)))return false;
        width=temp.Width;height=temp.Height;format=temp.Format;
        return true;
    }
    bool draw(ID3D11Texture2D* back,Packet p){
        if(!p.live())return true;
        ComPtr<ID3D11Device> d;back->GetDevice(&d);
        if(device.Get()!=d.Get()||!deferred){
            *this=Renderer{};
            if(!init(d.Get())){*this=Renderer{};return false;}
        }
        D3D11_TEXTURE2D_DESC desc{};
        back->GetDesc(&desc);
        if(!desc.Width||!desc.Height||desc.ArraySize!=1)return false;
        const float w=float(desc.Width),h=float(desc.Height);
        p.aspect=w/h;
        ComPtr<ID3D11RenderTargetView> target;
        if(FAILED(d->CreateRenderTargetView(back,nullptr,&target)))return false;
        const bool refract=p.fast>0||p.slow>0;
        if(refract&&!scene(desc))return false;
        // Only refraction needs to read the scene. The steady flight pass
        // shades the union of all visible trails, the water crests and optional mist.
        D3D11_RECT area{0,0,LONG(w),LONG(h)};
        if(p.flightLive()&&!refract&&p.ring<=0){
            float x0=w,x1=0,y0=h,y1=0;
            auto includeStrip=[&](const Strip& f,float extent){
                if(f.outer<=0&&f.inner<=0)return;
                float r=extent*f.width*h+2;
                x0=std::min(x0,(f.x+std::min(0.f,f.dx))*w-r);
                x1=std::max(x1,(f.x+std::max(0.f,f.dx))*w+r);
                y0=std::min(y0,(f.y+std::min(0.f,f.dy))*h-r);
                y1=std::max(y1,(f.y+std::max(0.f,f.dy))*h+r);
            };
            for(const auto& f:p.foot)includeStrip(f,2.4f);
            for(const auto& f:p.hand)includeStrip(f,2.4f);
            for(const auto& f:p.wake)includeStrip(f,2.6f);
            if(p.mist>0){
                float r=p.mistRadius*h+2;
                x0=std::min(x0,p.mistX*w-r);x1=std::max(x1,p.mistX*w+r);
                y0=std::min(y0,p.mistY*h-r);y1=std::max(y1,p.mistY*h+r);
            }
            area={LONG(std::max(0.f,x0)),LONG(std::max(0.f,y0)),
                  LONG(std::min(w,x1)),LONG(std::min(h,y1))};
        }
        auto ctx=deferred.Get();
        if(refract){
            if(desc.SampleDesc.Count>1)ctx->ResolveSubresource(copy.Get(),0,back,0,desc.Format);
            else ctx->CopyResource(copy.Get(),back);
        }
        if(p.flightLive())ctx->UpdateSubresource(constants.Get(),0,nullptr,&p,0,0);
        D3D11_VIEWPORT viewport{0,0,w,h,0,1};
        ctx->RSSetState(raster.Get());ctx->RSSetViewports(1,&viewport);ctx->RSSetScissorRects(1,&area);
        ctx->OMSetRenderTargets(1,target.GetAddressOf(),nullptr);
        ctx->OMSetBlendState(blend.Get(),nullptr,0xffffffff);
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        if(p.flightLive()){
            ctx->RSSetScissorRects(1,&area);
            ctx->VSSetShader(vertex.Get(),nullptr,0);
            ctx->PSSetShader(pixel.Get(),nullptr,0);
            ctx->PSSetConstantBuffers(0,1,constants.GetAddressOf());
            ctx->PSSetSamplers(0,1,sampler.GetAddressOf());
            ID3D11ShaderResourceView* res[]={maps[0].Get(),maps[1].Get(),maps[2].Get(),refract?source.Get():nullptr,maps[3].Get()};
            ctx->PSSetShaderResources(0,5,res);
            ctx->Draw(3,0);
        }
        // An opaque scene copy in the refraction pass must not erase old ground marks.
        if(p.ground.count){
            D3D11_RECT viewportArea{0,0,LONG(w),LONG(h)};
            ctx->RSSetScissorRects(1,&viewportArea);
            ctx->UpdateSubresource(groundConstants.Get(),0,nullptr,&p.ground,0,0);
            ctx->VSSetShader(groundVertex.Get(),nullptr,0);
            ctx->PSSetShader(groundPixel.Get(),nullptr,0);
            ctx->VSSetConstantBuffers(1,1,groundConstants.GetAddressOf());
            ctx->PSSetConstantBuffers(1,1,groundConstants.GetAddressOf());
            ctx->Draw(std::min(p.ground.count,Ground::capacity)*6,0);
        }
        ComPtr<ID3D11CommandList> list;
        if(FAILED(ctx->FinishCommandList(FALSE,&list))){deferred.Reset();return false;}
        ComPtr<ID3D11DeviceContext> immediate;d->GetImmediateContext(&immediate);
        // Restore the complete game context. Neither the command list nor
        // the swap chain target may remain referenced across ResizeBuffers.
        immediate->ExecuteCommandList(list.Get(),TRUE);
        return true;
    }
};

enum State {Absent,Waiting,Standby,Ready,Failed};
std::atomic<int> state{Absent};
SRWLOCK mailbox=SRWLOCK_INIT;
Packet current{};
unsigned stamp=0;
Renderer renderer;
using Present=void(*)(void*);
using Registration=void(*)(Present);
Registration removeCallback=nullptr;

void present(void* ptr){
    if(!ptr)return;
    AcquireSRWLockShared(&mailbox);
    Packet p=current;
    const unsigned last=stamp;
    ReleaseSRWLockShared(&mailbox);
    const unsigned now=GetTickCount();
    // An exported registration function alone does not mean this runtime
    // actually dispatches Present. Keep world-space recovery until it does.
    const int mode=state.load();
    if(mode==Absent)return;
    if(mode==Waiting||(mode==Failed&&now-last>3000))state.store(Standby);
    else if(mode==Failed)return;
    if(!p.live()||!fresh(now,last)){
        if(renderer.device&&now-last>1500)renderer=Renderer{};
        return;
    }
    auto swap=static_cast<IDXGISwapChain*>(ptr);
    ComPtr<ID3D11Texture2D> back;
    if(FAILED(swap->GetBuffer(0,IID_PPV_ARGS(back.GetAddressOf()))))return;
    if(!renderer.draw(back.Get(),p)){
        renderer=Renderer{};
        state.store(Failed);
        return;
    }
    state.store(Ready);
}
} // namespace

bool available(){
    const int s=state.load();
    return s==Standby||s==Ready;
}
const char* status(){
    switch(state.load()){
    case Waiting:return "DX11 waiting";
    case Standby:return "DX11 starting";
    case Ready:return "DX11";
    case Failed:return "DX11 error";
    default:return "DX11 unavailable";
    }
}
void submit(const Packet& p,unsigned time){
    if(!available()&&p.live())return;
    AcquireSRWLockExclusive(&mailbox);
    current=p;
    if(p.live())stamp=time;
    ReleaseSRWLockExclusive(&mailbox);
}
void attach(void* module){
    auto dll=static_cast<HMODULE>(module);
    auto add=reinterpret_cast<Registration>(GetProcAddress(dll,"?presentCallbackRegister@@YAXP6AXPEAX@Z@Z"));
    auto remove=reinterpret_cast<Registration>(GetProcAddress(dll,"?presentCallbackUnregister@@YAXP6AXPEAX@Z@Z"));
    if(!add||!remove)return;
    removeCallback=remove;state.store(Waiting);add(present);
}
void detach(){
    if(removeCallback)removeCallback(present);
    removeCallback=nullptr;state.store(Absent);
}
}
