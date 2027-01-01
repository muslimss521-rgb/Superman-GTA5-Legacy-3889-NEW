#pragma once
namespace BW::Screen {
// A single snapshot crosses from the game script to Present. No native calls,
// object pointers or game-owned render targets cross the boundary.
struct Strip {
    float x,y,dx,dy; // source and source-to-tail vector in normalized coordinates
    float width,outer,inner,coreScale;
};
// Each confirmed cut is a tapered quad. Vertices are supplied relative to
// this frame's camera in homogeneous clip space for perspective clipping.
struct CrackVertex {float x,y,depth,alpha;};
struct Ground {
    static constexpr unsigned capacity=3*47;
    unsigned count;
    float heroDepth,aspect,pad;
    float heroX,top,bottom,radius;
    CrackVertex vertices[capacity*4];
};
struct Packet {
    Strip foot[2],hand[2],wake[2];
    float x,y,radius,ring;             // radius in units of viewport height
    float fastRadius,fast,slowRadius,slow;
    float aspect,phase,angle,pad;
    float mistX,mistY,mistRadius,mist;
    Ground ground;
    bool flightLive()const{
        return foot[0].outer>0||foot[0].inner>0||foot[1].outer>0||foot[1].inner>0||
               hand[0].outer>0||hand[1].outer>0||wake[0].outer>0||wake[1].outer>0||
               ring>0||fast>0||slow>0||mist>0;
    }
    bool live()const{return ground.count||flightLive();}
};
static_assert(sizeof(Ground)==(2+4*Ground::capacity)*16);
static_assert(sizeof(Packet)==16*16+sizeof(Ground));
constexpr bool fresh(unsigned now,unsigned stamp){return now-stamp<150u;}
#ifdef BW_TEST
inline Packet last;
inline bool supported=true;
inline unsigned submitted;
inline bool available(){return supported;}
inline void submit(const Packet& p,unsigned stamp){last=p;submitted=stamp;}
inline const char* status(){return supported?"DX11":"unavailable";}
#elif !defined(_WIN32)
// The standalone Linux cross-build has no Windows SDK or offline HLSL compiler.
inline bool available(){return false;}
inline void submit(const Packet&,unsigned){}
inline const char* status(){return "DX11 unavailable";}
inline void attach(void*){}
inline void detach(){}
#else
bool available();
void submit(const Packet& p,unsigned stamp);
const char* status();
void attach(void* module);
void detach();
#endif
}
