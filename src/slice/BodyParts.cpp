#include "slice/BodyParts.h"
#include "enums.h"
#include "lasers/heat_natives.h"

namespace superman::heat {
namespace {
constexpr Vec3 up{0,0,1};
void triangle(Vec3 a, Vec3 b, Vec3 c, Color color, int alpha) {
    GRAPHICS::DRAW_POLY(a.x,a.y,a.z,b.x,b.y,b.z,c.x,c.y,c.z,color.r,color.g,color.b,alpha);
}
bool joint(Ped ped, int id, Vec3 origin, Vec3& out) {
    if (PED::GET_PED_BONE_INDEX(ped,id) < 0) return false;
    out = vec(PED::GET_PED_BONE_COORDS(ped,id,0.f,0.f,0.f));
    return finite(out) && (out-origin).length() < 1.65f;
}
} // namespace

bool BodyParts::capture(Ped ped, const Ray& hit, float impulse) {
    const Vec3 origin = vec(ENTITY::GET_ENTITY_COORDS(ped,TRUE));
    if (!finite(origin) || !finite(hit.point) || !finite(hit.start)) return false;
    Vec3 pelvis, chest, neck, head;
    if (!joint(ped,SKEL_Pelvis,origin,pelvis) || !joint(ped,SKEL_Spine3,origin,chest) ||
        !joint(ped,SKEL_Neck_1,origin,neck) || !joint(ped,SKEL_Head,origin,head)) return false;
    const Vec3 spine = chest-pelvis;
    const float h = spine.length();
    if (h < .22f || h > .85f || spine.z < h*.45f) return false;
    // Проекция на позвоночник не зависит от азимута и наклона торса.
    const float u = (hit.point-pelvis).dot(spine)/(h*h);
    if (u < -.12f || u > 1.15f || (hit.point-pelvis-spine*u).length() > .36f) return false;
    const Vec3 cut = pelvis + spine*std::clamp(u,.18f,.84f);
    constexpr int ids[2][7] = {
        {SKEL_L_UpperArm,SKEL_L_Forearm,SKEL_L_Hand,SKEL_L_Thigh,SKEL_L_Calf,SKEL_L_Foot,SKEL_L_Toe0},
        {SKEL_R_UpperArm,SKEL_R_Forearm,SKEL_R_Hand,SKEL_R_Thigh,SKEL_R_Calf,SKEL_R_Foot,SKEL_R_Toe0}};
    Vec3 joints[2][7]{};
    for (int i=0;i<2;++i)
        for (int j=0;j<7;++j)
            if (!joint(ped,ids[i][j],origin,joints[i][j])) return false;
    const Vec3 right = unit(joints[1][0]-joints[0][0]);
    if (right.length() < .9f) return false;
    Vec3 forward = hit.point-hit.start;
    forward.z = 0.f;
    forward = unit(forward,{0,1,0});
    const Vec3 side = cross(forward,up);
    // Плоскость опоры берём у стоп. Работает и на крышах, где высота
    // ландшафта может оказаться на несколько десятков метров ниже игрока.
    const float floor = std::min(joints[0][5].z,joints[1][5].z)-.085f;
    if (pelvis.z-floor < .42f || pelvis.z-floor > 1.4f) return false;
    auto init = [&](BodyPart& p, Vec3 center, float sign) {
        p = {};
        p.center = center;
        p.axis = side;
        p.right = right;
        p.ground = floor;
        p.spin = sign*3.6f;
        p.velocity = forward*std::min(2.f,impulse*.18f) + side*(sign*.92f) + up*(sign>0 ? 1.55f : .45f);
    };
    init(upper,(cut+neck)*.5f,1.f);
    init(lower,(pelvis+(joints[0][4]+joints[1][4])*.5f)*.5f,-1.f);
    auto add = [](BodyPart& p, Vec3 a, Vec3 b, float ra, float rb, float depth=1.f, bool seam=false) {
        if ((b-a).length() < .01f || p.count >= int(p.sections.size())) return false;
        p.sections[p.count++] = {a-p.center,b-p.center,ra,rb,depth,seam};
        return true;
    };
    const Vec3 along = unit(spine);
    if (!add(upper,cut,chest,.157f,.208f,.67f,true) ||
        !add(lower,cut,pelvis-along*.085f,.157f,.18f,.67f,true) ||
        !add(upper,chest,neck,.19f,.07f,.70f) ||
        !add(upper,neck,head+along*.035f,.068f,.103f,1.12f) ||
        !add(upper,head+along*.035f,head+along*.14f,.103f,.061f,1.12f)) return false;
    for (const auto& j : joints) {
        if (!add(upper,j[0],j[1],.078f,.055f) || !add(upper,j[1],j[2],.058f,.037f) ||
            !add(upper,j[2],j[2]+unit(j[2]-j[1])*.13f,.043f,.038f) ||
            !add(lower,j[3],j[4],.099f,.068f) || !add(lower,j[4],j[5],.073f,.044f) ||
            !add(lower,j[5],j[6],.061f,.05f)) return false;
    }
    return true;
}

// Вращение Родрига вокруг собственной оси каждой половины.
Vec3 BodyPart::transform(Vec3 v) const {
    const float c = std::cos(angle);
    return center + v*c + cross(axis,v)*std::sin(angle) + axis*(axis.dot(v)*(1.f-c));
}

void BodyPart::advance(float dt) {
    while (dt > 0.f) {
        const float step = std::min(dt,1.f/90.f);
        dt -= step;
        velocity.z -= 9.81f*step;
        center = center + velocity*step;
        angle += spin*step;
        float bottom = center.z;
        for (int i=0;i<count;++i) {
            const auto& s = sections[i];
            bottom = std::min({bottom,transform(s.a).z-s.ra,transform(s.b).z-s.rb});
        }
        if (bottom < ground) {
            center.z += ground-bottom;
            const float damping = std::exp(-7.f*step);
            velocity.x *= damping;
            velocity.y *= damping;
            if (velocity.z < 0.f) velocity.z = velocity.z < -.8f ? -velocity.z*.18f : 0.f;
            spin *= damping;
        }
    }
}

void BodyPart::draw(float heat, int alpha) const {
    constexpr int sides = 6;
    for (int i=0;i<count;++i) {
        const auto& s = sections[i];
        const Vec3 a = transform(s.a), b = transform(s.b);
        const Vec3 dir = unit(b-a);
        const Vec3 ref = transform(right)-center;
        const Vec3 v = unit(cross(dir,ref),unit(cross(dir,up),{0,1,0}));
        const Vec3 u = cross(v,dir);
        Vec3 prevA = a+u*s.ra, prevB = b+u*s.rb;
        for (int j=1;j<=sides;++j) {
            const float theta = j*(6.283185307f/sides);
            const Vec3 rim = u*std::cos(theta) + v*(s.depth*std::sin(theta));
            const Vec3 nextA = a+rim*s.ra, nextB = b+rim*s.rb;
            const float shade = .64f+.36f*rim.z;
            const Color shell{int((55+145*heat)*shade),int((48+41*heat)*shade),int(45*shade)};
            const Color edge = s.seam ? Color{int(60+195*heat),int(30+162*heat),int(24+34*heat)} : shell;
            triangle(prevA,nextA,nextB,shell,alpha);
            triangle(prevA,nextB,prevB,shell,alpha);
            triangle(a,nextA,prevA,edge,alpha);
            triangle(b,prevB,nextB,shell,alpha);
            prevA = nextA;
            prevB = nextB;
        }
        if (s.seam && heat > .05f)
            GRAPHICS::DRAW_LIGHT_WITH_RANGE(a.x,a.y,a.z,255,78,12,.64f,heat*2.f);
    }
}
} // namespace superman::heat
