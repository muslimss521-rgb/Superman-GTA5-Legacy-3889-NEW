#include "lasers/heat_render.h"
#include "lasers/heat_natives.h"

namespace superman::heat {
namespace {
void stop(int& id) {
    if (id < 0) return;
    AUDIO::STOP_SOUND(id);
    AUDIO::RELEASE_SOUND_ID(id);
    id = -1;
}
void particle(char* asset, char* name, Vec3 point, float scale) {
    if (!STREAMING::HAS_NAMED_PTFX_ASSET_LOADED(asset)) return;
    GRAPHICS::_SET_PTFX_ASSET_NEXT_CALL(asset);
    GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(name, point.x, point.y, point.z,
        0, 0, 0, scale, FALSE, FALSE, FALSE);
}
void light(Vec3 p, Vec3 camera, Color c, float range, float intensity) {
    if (intensity <= 0 || range <= 0) return;
    const float attenuation = std::clamp((camera-p).length()/1.5f, .06f, 1.f);
    GRAPHICS::DRAW_LIGHT_WITH_RANGE(p.x,p.y,p.z,c.r,c.g,c.b,range,intensity*attenuation);
}
void line(Vec3 a, Vec3 b, Color c, int alpha) {
    GRAPHICS::DRAW_LINE(a.x,a.y,a.z,b.x,b.y,b.z,c.r,c.g,c.b,alpha);
}
void marker(Vec3 p, Color c) {
    for (Vec3 d : {Vec3{.012f,0,0}, Vec3{0,.012f,0}, Vec3{0,0,.012f}}) line(p-d,p+d,c,255);
}

void ribbon(Vec3 start, Vec3 end, const Camera& cam, float width, Color color,
            int alpha, float pulse, float expand) {
    const Vec3 delta = end-start;
    const float length = delta.length();
    if (length < .001f || alpha == 0) return;
    const Vec3 dir = delta*(1/length);
    const int opacity = std::clamp(int(alpha*pulse),0,255);
    // В первом лице отсекаем часть за ближней плоскостью, чтобы ореол
    // не занимал весь экран. Физическая трасса всё равно начинается у глаза.
    const float nearDepth = (start-cam.origin).dot(cam.forward);
    const float farDepth = (end-cam.origin).dot(cam.forward);
    if (farDepth <= .09f) return;
    if (nearDepth < .09f) start = start+delta*((.09f-nearDepth)/(farDepth-nearDepth));
    Vec3 side = unit(cross(dir,cam.origin-start));
    if (side.length() < .5f) side = unit(cross(dir,cam.up), unit(cross(dir,cam.right)));
    if (side.length() < .5f || length < .02f) { line(start,end,color,opacity); return; }
    auto triangle = [&](Vec3 a, Vec3 b, Vec3 c) {
        GRAPHICS::DRAW_POLY(a.x,a.y,a.z,b.x,b.y,b.z,c.x,c.y,c.z,color.r,color.g,color.b,opacity);
    };
    // Два участка. Сначала узкая лента, затем параллельные края.
    const float flare = std::min(length, expand > 1 ? 2.f : .55f);
    const auto mid = start + unit(end-start)*std::min(flare,(end-start).length());
    const auto small = side*std::min(.012f,width*.5f);
    // Компенсируем субпиксельную толщину вдали от камеры без изменения
    // ширины у лица. Геометрия проверки попадания от этого не зависит.
    const float full = width*.5f*mix(1,expand,clamp01(length/2));
    const auto wide = side*full;
    const auto tip = wide*std::clamp(farDepth/9.f,1.f,4.f);
    triangle(start-small, start+small, mid+wide);
    triangle(start-small, mid+wide, mid-wide);
    if ((mid-end).length() > .001f) {
        triangle(mid-wide,mid+wide,end+tip);
        triangle(mid-wide,end+tip,end-tip);
    }
}
void beam(const Config& cfg, const View& v, Vec3 start, const Ray& ray, float pulse) {
    const auto& fx = cfg.fx;
    const bool blast = v.mode == Mode::Blast;
    const float w = v.mode == Mode::Laser && cfg.profile == Config::Profile::Freeze ? .016f : blast ? cfg.blast.width : v.mode == Mode::Slice ? cfg.slice.width : cfg.laser.width;
    const float wide = blast ? 1.8f : 1;
    // Подсвечиваем каждое начало отдельно. Вблизи лица широкие ореолы
    // не должны перекрывать промежуток между глазами.
    ribbon(start,ray.point,v.camera,w*fx.haloWidth,fx.halo,fx.haloAlpha,pulse,wide);
    ribbon(start,ray.point,v.camera,w*fx.shellWidth,fx.shell,fx.shellAlpha,pulse,wide);
    ribbon(start,ray.point,v.camera,w,fx.core,fx.coreAlpha,pulse,wide);
    if (fx.coreAlpha > 0 && (start-v.camera.origin).dot(v.camera.forward) > .12f &&
        (ray.point-v.camera.origin).dot(v.camera.forward) > .12f)
        line(start,ray.point,fx.core,fx.coreAlpha/2);
    if (ray.hit) {
        const bool metal = ray.target.type == 2 && v.mode == Mode::Laser &&
            (ray.material == 0xFA73FCA1u || ray.material == 0xEA34E8F8u) &&
            (cfg.profile == Config::Profile::Heat || cfg.profile == Config::Profile::Vaporize);
        const float hot = metal ? clamp01(v.heat) : 0.f;
        const float amount = blast ? 1.45f : .5f + v.heat*.45f;
        const auto p = ray.point+ray.normal*.035f;
        const Color heatColor{255,int(72+156*hot),int(18+164*hot)};
        light(p,v.camera.origin,metal ? heatColor : fx.core,fx.hitRange,fx.hitLight*amount);
        // Пятно на поверхности расширяется при нагреве. Координаты
        // физического попадания и расчёт урона остаются неизменными.
        if (metal && hot > 0 && (p-v.camera.origin).dot(v.camera.forward) > .25f) {
            const auto radius = v.camera.right*(.025f+.045f*hot);
            ribbon(p-radius,p+radius,v.camera,.04f+.065f*hot,heatColor,int(fx.shellAlpha*hot),pulse,1);
            line(p-radius*.35f,p+radius*.35f,fx.core,int(fx.coreAlpha*hot));
        }
        if (cfg.debug) marker(ray.point, {255,255,255});
    }
}
void rect(float x, float y, float w, float h, Color c, int alpha = 230) {
    GRAPHICS::DRAW_RECT(x,y,w,h,c.r,c.g,c.b,alpha);
}
void label(char* value, float y) {
    char format[] = "STRING";
    UI::SET_TEXT_CENTRE(TRUE);
    UI::SET_TEXT_SCALE(0.f,.32f);
    UI::SET_TEXT_OUTLINE();
    UI::_SET_TEXT_ENTRY(format);
    UI::_ADD_TEXT_COMPONENT_STRING(value);
    UI::_DRAW_TEXT(.5f,y);
}
void hud(const Config& cfg, const View& v) {
    char names[][16] = {"Laser","Laser Slice","Laser Blast"};
    const int index = static_cast<int>(v.mode);
    const Color red{255,54,24}, white{255,243,216}, dim{118,116,112};
    if (v.phase == Phase::Selecting) {
        rect(.5f,.387f,.156f,.136f,{12,12,16},205);
        char hint[] = "<   Wheel / Arrows   >";
        label(hint,.288f);
        for (int i = 0; i < 3; ++i) {
            const float y = .33f+.038f*i;
            if (i == index) rect(.5f,y+.014f,.15f,.034f,{174,34,14});
            label(names[i],y);
        }
        if (!cfg.visuals) { char off[] = "Visuals OFF"; label(off,.458f); }
        return;
    }
    const float aspect = GRAPHICS::_GET_SCREEN_ASPECT_RATIO(FALSE);
    const float ratio = aspect >= .5f && aspect <= 5 ? aspect : 16.f/9;
    if (v.showName) label(names[index],.553f);
    const float t = v.mode == Mode::Laser ? v.heat : 0;
    rect(.5f,.5f,.005f/ratio,.005f,v.ready ? Color{255,int(54+201*t),int(24+231*t)} : dim);
    if (v.mode == Mode::Slice) {
        for (float sign : {-1.f,1.f}) {
            if (cfg.slice.vertical) rect(.5f,.5f+sign*.032f,.009f/ratio,.002f,white);
            else rect(.5f+sign*.032f/ratio,.5f,.002f/ratio,.009f,white);
        }
    }
    if (!cfg.unlimited) {
        rect(.5f,.543f,.065f,.003f,dim);
        rect(.4675f+.0325f*v.energy,.543f,.065f*v.energy,.003f,red);
    }
    if (v.pair) {
        const Ray* nearest = nullptr;
        float distance = 1.1f;
        for (auto r : {&v.pair->a,&v.pair->b}) {
            const auto d = (r->point-r->start).length();
            if (r->hit && d < distance) { distance = d; nearest = r; }
        }
        if (nearest) {
            float x = 0, y = 0;
            const auto p = nearest->point;
            if (GRAPHICS::_WORLD3D_TO_SCREEN2D(p.x,p.y,p.z,&x,&y)) rect(x,y,.012f,.003f,{255,176,15});
        }
    }
}
} // namespace

void Renderer::initialize(Config& cfg, bool sharedCore) {
    if (!cfg.visuals) return;
    core_ = !sharedCore;
    custom_ = cfg.fx.asset != "core";
    char core[] = "core";
    if (core_) STREAMING::REQUEST_NAMED_PTFX_ASSET(core);
    if (custom_) STREAMING::REQUEST_NAMED_PTFX_ASSET(cfg.fx.asset.data());
}
void Renderer::shutdown(Config& cfg) {
    clear();
    char core[] = "core";
    if (custom_) STREAMING::_REMOVE_NAMED_PTFX_ASSET(cfg.fx.asset.data());
    if (core_) STREAMING::_REMOVE_NAMED_PTFX_ASSET(core);
    custom_ = core_ = false;
}
void Renderer::clear() {
    stop(start_);
    stop(sound_);
    trail_ = {};
    arcs_ = {};
    sparkAt_ = smokeAt_ = 0;
}
void Renderer::play(Config& cfg, Cue cue, Ped ped) {
    if (!cfg.audio) return;
    auto& id = cue == Cue::Start ? start_ : sound_;
    stop(id);
    auto& audio = cfg.sounds[static_cast<size_t>(cue)];
    if (audio.name.empty() || audio.set.empty()) return;
    id = AUDIO::GET_SOUND_ID();
    if (id >= 0) AUDIO::PLAY_SOUND_FROM_ENTITY(id,audio.name.data(),ped,audio.set.data(),FALSE,0);
}
void Renderer::impact(Config& cfg, Mode mode, const Ray& hit, double now) {
    if (!cfg.visuals || !hit.hit) return;
    const Vec3 p = hit.point+hit.normal*.035f;
    const float life = mode == Mode::Slice ? .115f : .075f;
    auto& spot = trail_[cursor_++ % trail_.size()];
    spot = {p,now+life,life,mode == Mode::Blast ? 1.4f : .3f};
    if (hit.target.type == 2 && identify(hit.target.id) == hit.target) {
        spot.anchor = hit.target;
        spot.point = vec(ENTITY::GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS(hit.target.id,p.x,p.y,p.z));
    }
    char core[] = "core";
    auto emit = [&](std::string name,float size,double delay) {
        if (now < sparkAt_) return;
        particle(core,name.data(),p,size);
        sparkAt_ = now+delay;
    };
    if (mode == Mode::Laser && cfg.profile == Config::Profile::Freeze)
        return emit("ent_amb_cold_air_floor",.35f,.12);
    if (mode == Mode::Laser && cfg.profile == Config::Profile::Electric)
        return emit("ent_dst_elec_crackle",.35f,.10);
    switch (hit.material) {
    case 0xFA73FCA1u: case 0xEA34E8F8u:
        if (now >= sparkAt_) {
            particle(cfg.fx.asset.data(),cfg.fx.sparks.data(),p,cfg.fx.size);
            sparkAt_ = now+cfg.fx.interval;
        }
        if (now >= smokeAt_) {
            char steam[] = "ent_sht_steam";
            particle(core,steam,p,.18f);
            smokeAt_ = now+.24;
        }
        break;
    case 0x46CA81E8u: case 0xBF59B491u: case 0x10DD5498u: emit("bul_concrete",.4f,.1); break;
    case 0x2114B37Du: case 0xEA3746BDu: emit("bul_wood_splinter",.35f,.115); break;
    case 0x37E12A0Bu: case 0x4A57FFCAu: case 0x23EF48BCu: emit("bul_glass_mini",.35f,.13); break;
    case 0xF7503F13u: emit("bul_rubber_dust",.35f,.1); break;
    case 0x19F81600u: case 0x3B982E13u: emit("bul_water",.45f,.12); break;
    default: break;
    }
}
void Renderer::arc(Vec3 a, Vec3 b, double now) {
    arcs_[branch_++ % arcs_.size()] = {a,b,now+.10};
}
void Renderer::vapor(Config& cfg, Vec3 point, double now) {
    if (!cfg.visuals) return;
    trail_[cursor_++ % trail_.size()] = {point,now+.115,.115f,4.f};
    char core[] = "core", steam[] = "ent_sht_steam";
    particle(core,steam,point,.85f);
}
void Renderer::draw(Config& cfg, const View& v) {
    if (cfg.hud || v.phase == Phase::Selecting) hud(cfg,v);
    if (!cfg.visuals || !v.valid) return;
    const auto& fx = cfg.fx;
    for (const auto& arc : arcs_) if (arc.until > v.now) {
        Vec3 last = arc.a;
        for (int i=1;i<=7;++i) {
            Vec3 point = arc.a+(arc.b-arc.a)*(float(i)/7);
            if (i < 7) point = point+v.camera.up*(.08f*std::sin(float(83*v.now)+i*4));
            line(last,point,fx.core,235);
            last = point;
        }
    }
    const float pulse = 1 + fx.pulse*static_cast<float>(std::sin(6.28318530718*fx.hz*v.now));
    if (cfg.debug) {
        marker(v.face.left,{32,240,255});
        marker(v.face.right,{100,255,80});
    }
    for (Vec3 eye : {v.face.left,v.face.right}) {
        if (v.glow > 0) {
            light(eye,v.camera.origin,fx.shell,fx.eyeRange,fx.eyeLight*v.glow*pulse*1.45f);
            const Vec3 center = eye+v.face.forward*.009f;
            const Vec3 radius = v.camera.right*.014f;
            if ((eye-v.camera.origin).dot(v.camera.forward) > .25f) {
                ribbon(center-radius,center+radius,v.camera,.026f,fx.shell,int(fx.shellAlpha*clamp01(v.glow)),pulse,1);
                ribbon(center-radius*.7f,center+radius*.7f,v.camera,.015f,fx.core,int(fx.coreAlpha*clamp01(v.glow)),pulse,1);
                line(center-radius*.6f,center+radius*.6f,fx.core,std::min(fx.coreAlpha,int(255*v.glow)));
            }
        }
    }
    if (v.pair) {
        beam(cfg,v,v.face.left,v.pair->a,pulse);
        beam(cfg,v,v.face.right,v.pair->b,pulse);
    }
    for (auto& s : trail_) if (s.until > v.now) {
        const float remaining = static_cast<float>(s.until-v.now)/s.duration;
        Vec3 p = s.point;
        if (s.anchor.id) {
            if (!(identify(s.anchor.id) == s.anchor)) { s = {}; continue; }
            p = vec(ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(s.anchor.id,p.x,p.y,p.z));
        }
        if (finite(p)) light(p,v.camera.origin,fx.shell,fx.hitRange,s.scale*remaining*fx.hitLight);
    }
}
} // namespace superman::heat
