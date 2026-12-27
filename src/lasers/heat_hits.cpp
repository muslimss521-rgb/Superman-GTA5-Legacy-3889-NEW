#include "lasers/heat_hits.h"
#include "lasers/heat_natives.h"

namespace superman::heat {
namespace {
Vec3 position(Entity e) { return vec(ENTITY::GET_ENTITY_COORDS(e, TRUE)); }

bool allowed(const Config& cfg, Target t, Ped owner) {
    if (!t.id || t.id == owner || !(identify(t.id) == t) || ENTITY::IS_ENTITY_DEAD(t.id) ||
        (cfg.mission && ENTITY::IS_ENTITY_A_MISSION_ENTITY(t.id))) return false;
    if (t.type == 1 && PED::IS_PED_DEAD_OR_DYING(t.id, TRUE)) return false;
    if (t.type == 2 && VEHICLE::GET_VEHICLE_ENGINE_HEALTH(t.id) <= -4000.f) return false;
    if (!cfg.group || t.type == 3) return true;
    const auto group = PLAYER::GET_PLAYER_GROUP(PLAYER::PLAYER_ID());
    if (t.type == 1) return !PED::IS_PED_GROUP_MEMBER(t.id, group);
    if (t.type != 2) return false;
    const int seats = std::clamp(VEHICLE::GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS(t.id), 0, 64);
    for (int seat = -1; seat < seats; ++seat) {
        if (invoke<BOOL>(0x22AC59A870E6A669ULL,t.id,seat,FALSE)) continue;
        const Ped passenger = invoke<Ped>(0xBB40DD2270B65366ULL,t.id,seat,FALSE);
        if (passenger && (passenger == owner || PED::IS_PED_GROUP_MEMBER(passenger, group))) return false;
    }
    return true;
}

void damage(Target t, float amount, Hash weapon) {
    if (!std::isfinite(amount) || amount <= 0) return;
    if (t.type == 1) {
        const int n = static_cast<int>(std::lround(amount));
        // Обёртка SDK 2016 года передаёт лишь три аргумента. Задаём
        // тип урона явно. Никаких снарядов, гильз или выстрелов в мире.
        if (n > 0) report.issued(t.id,t.type,t.model,float(n));
        if (n > 0) invoke<Void>(0x697157CED63F18D4ULL,t.id,n,FALSE,0,weapon);
    } else if (t.type == 2) {
        const float health = VEHICLE::GET_VEHICLE_ENGINE_HEALTH(t.id);
        if (std::isfinite(health)) report.issued(t.id,t.type,t.model,amount);
        if (std::isfinite(health))
            VEHICLE::SET_VEHICLE_ENGINE_HEALTH(t.id, std::max(-4000.f, health - amount));
    }
}
// Индексы костей и штатные номера шин принадлежат разным таблицам.
int wheelAt(const Ray& hit, float radius) {
    char names[][10] = {"wheel_lf","wheel_rf","wheel_lr","wheel_rr"};
    constexpr int tyres[] = {0,1,4,5};
    int best = -1;
    for (int i=0;i<4;++i) {
        const int index = ENTITY::GET_ENTITY_BONE_INDEX_BY_NAME(hit.target.id,names[i]);
        if (index < 0) continue;
        const float d = (vec(ENTITY::GET_WORLD_POSITION_OF_ENTITY_BONE(hit.target.id,index))-hit.point).length();
        if (d <= radius) { radius = d; best = tyres[i]; }
    }
    return best;
}
// После прогрева кузов теряет прочность и деформируется в точке контакта.
// Локальное смещение пересчитываем каждый раз, так как машина движется.
void melt(const Ray& hit, float amount) {
    const auto id = hit.target.id;
    if (!finite(hit.point) || amount <= 0.f) return;
    const auto p = ENTITY::GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS(
        id,hit.point.x,hit.point.y,hit.point.z);
    const float hp = VEHICLE::GET_VEHICLE_BODY_HEALTH(id);
    if (!finite(vec(p)) || !std::isfinite(hp)) return;
    VEHICLE::SET_VEHICLE_BODY_HEALTH(id,std::max(0.f,hp-amount));
    VEHICLE::SET_VEHICLE_DAMAGE(id,p.x,p.y,p.z,std::min(120.f,amount*4.f),.35f,FALSE);
}
void push(Target t, Vec3 dir, float strength) {
    if (strength <= 0) return;
    if (t.type == 1) {
        if (PED::IS_PED_IN_ANY_VEHICLE(t.id, TRUE)) return;
        if (PED::CAN_PED_RAGDOLL(t.id))
            PED::SET_PED_TO_RAGDOLL(t.id, 350, 700, 0, FALSE, FALSE, FALSE);
    }
    const auto impulse = unit({dir.x, dir.y, std::max(0.f, dir.z)+.28f}) * strength;
    ENTITY::APPLY_FORCE_TO_ENTITY(t.id, 1, impulse.x, impulse.y, impulse.z, 0, 0, 0, 0,
                                  FALSE, FALSE, TRUE, FALSE, TRUE);
}
} // namespace

// Затухание горизонтальной скорости без изменения гравитации и флагов.
void Hits::thaw(float dt, bool all) {
    // Однократная проверка уже нанесённого урона на следующем тике.
    if (!all && finisher_.id && identify(finisher_.id) == finisher_ &&
        ENTITY::IS_ENTITY_DEAD(finisher_.id)) {
        const auto p = finishPoint_;
        GRAPHICS::DRAW_LIGHT_WITH_RANGE(p.x,p.y,p.z,255,190,115,2.5f,10.f);
        char core[] = "core", steam[] = "ent_sht_steam";
        if (STREAMING::HAS_NAMED_PTFX_ASSET_LOADED(core)) {
            GRAPHICS::_SET_PTFX_ASSET_NEXT_CALL(core);
            GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(steam,p.x,p.y,p.z,0.f,0.f,0.f,.85f,FALSE,FALSE,FALSE);
        }
    }
    finisher_ = {};
    for (auto& f : cold_) {
        if (!f.target.id) continue;
        if (all || !(identify(f.target.id) == f.target) || ENTITY::IS_ENTITY_DEAD(f.target.id)) {
            f = {};
            continue;
        }
        const float k = std::exp(-8.f*std::min(dt,f.left));
        const auto v = vec(ENTITY::GET_ENTITY_VELOCITY(f.target.id));
        if (finite(v)) ENTITY::SET_ENTITY_VELOCITY(f.target.id,v.x*k,v.y*k,v.z);
        f.left -= dt;
        if (f.left <= 0) f = {};
    }
}
void Hits::chill(Target t) {
    Cold* slot = nullptr;
    for (auto& f : cold_) {
        if (f.target == t) { f.left = 1.2f; return; }
        if (!f.target.id) slot = &f;
    }
    if (slot) *slot = {t,1.2f};
}
void Hits::shock(Target t, double amount) {
    Fraction* entry = nullptr;
    for (auto& f : fractions_) if (f.target == t) { entry = &f; break; }
    if (!entry) {
        entry = &fractions_[cursor_++ % fractions_.size()];
        *entry = {t,0};
    }
    const double points = std::floor(entry->remainder+amount);
    entry->remainder += amount-points;
    damage(t,static_cast<float>(points),kShock);
}

void Hits::gust(const Config& cfg, Ped owner, Vec3 direction) {
    // Один обход на нажатие T. Дальность 25 м, полуугол конуса около 32°.
    const Vec3 origin = position(owner);
    std::array<int,4096> ids{};
    auto apply = [&](int count) {
        for (int i=0; i<std::min(count,static_cast<int>(ids.size())); ++i) {
            const Entity id = ids[i];
            if (!id || id == owner || !ENTITY::DOES_ENTITY_EXIST(id)) continue;
            const auto delta = position(id)-origin;
            const float distance = delta.length();
            if (!finite(delta) || distance < .1f || distance > 25.f ||
                delta.dot(direction) < distance*.85f) continue;
            const Target t = identify(id);
            if (allowed(cfg,t,owner) && ENTITY::HAS_ENTITY_CLEAR_LOS_TO_ENTITY(owner,id,17))
                push(t,unit(direction+unit(delta)*.35f),35.f*(1.f-distance/30.f));
        }
    };
    const int size = static_cast<int>(ids.size());
    apply(worldGetAllPeds(ids.data(),size));
    apply(worldGetAllVehicles(ids.data(),size));
    apply(worldGetAllObjects(ids.data(),size));
}

void Hits::reset() {
    loseContact();
    affected_.count = exploded_.count = 0;
    nextWave_ = expires_ = 0;
    fractions_ = {};
    arcs = {};
    ++waveId_;
    next_ = count_ = 0;
}
void Hits::loseContact() { contact_ = heavy_ = {}; }
float Hits::heat(const Config& cfg) const { return clamp01(static_cast<float>(contact_.time/cfg.laser.heat)); }

void Hits::continuous(const Config& cfg, const Ray& hit, Ped owner, double timestamp, Mode mode) {
    const Target t = hit.target;
    if (!hit.hit || cfg.scale <= 0 || (t.id && !allowed(cfg,t,owner))) { loseContact(); return; }
    if (t.id) { ++report.allowed; report.reason = "contact"; }
    const bool heavy = mode == Mode::Blast;
    if (heavy && t.type == 2 && cfg.blast.explode) {
        if (exploded_.insert(t)) {
            VEHICLE::EXPLODE_VEHICLE(t.id,TRUE,FALSE);
            ++waveId_;
            count_ = next_ = 0;
        }
        loseContact();
        return;
    }
    if (mode == Mode::Electric) {
        if (t.id && t.type != 3 && timestamp+1.e-6 >= nextWave_) {
            shock(t,45.*cfg.scale);
            beginWave(cfg,hit,owner,timestamp,true);
        }
        return;
    }
    if (heavy && timestamp+1.e-6 >= nextWave_) beginWave(cfg,hit,owner,timestamp,false);
    auto& c = heavy ? heavy_ : contact_;
    const auto& l = cfg.laser;
    const double dt = timestamp-c.last;
    if (c.last < 0 || !(c.target == t) || dt < 0 || dt > cfg.age+1.e-6 ||
        (!t.id && (c.point-hit.point).length() > .35f)) {
        c = {};
        c.target = t;
        c.point = hit.point;
        c.last = timestamp;
        if (mode == Mode::Laser && t.type == 2 && l.tyres) c.wheel = wheelAt(hit,l.tyreRadius);
        return;
    }
    c.last = timestamp;
    c.time += dt;
    if (!t.id) return;
    if (mode == Mode::Freeze) {
        if (c.time+1.e-6 >= .35 && (t.type == 2 || (t.type == 1 && !PED::IS_PED_IN_ANY_VEHICLE(t.id,TRUE)))) chill(t);
        return;
    }
    if (!heavy && t.type == 2 && l.tyres && VEHICLE::GET_VEHICLE_TYRES_CAN_BURST(t.id)) {
        const int wheel = wheelAt(hit,l.tyreRadius);
        if (wheel != c.wheel) { c.wheel = wheel; c.wheelTime = 0; }
        else if (wheel >= 0) {
            c.wheelTime += dt;
            if (c.wheelTime+1.e-6 >= l.tyreHeat && !VEHICLE::IS_VEHICLE_TYRE_BURST(t.id,wheel,FALSE))
                VEHICLE::SET_VEHICLE_TYRE_BURST(t.id,wheel,FALSE,1000.f);
        }
    }
    // Начисляем только завершённые интервалы, дробная часть остаётся у цели.
    if (!heavy && l.disarm && t.type == 1 && !c.dropped) {
        // Проверена видимость от глаза до контакта. Засчитываем только
        // близость к объекту оружия этого NPC, не попадание в корпус.
        const Entity gun = invoke<Entity>(0x3B390A939AF0B5FCULL,t.id,TRUE);
        if (!gun || !ENTITY::DOES_ENTITY_EXIST(gun) || !ENTITY::IS_ENTITY_AN_OBJECT(gun) ||
            PED::IS_PED_IN_ANY_VEHICLE(t.id,TRUE) || (position(gun)-hit.point).length() > .12f) {
            c.gun = 0;
            c.exposure = 0;
        } else {
            c.exposure = c.gun == gun ? c.exposure+dt : 0.;
            c.gun = gun;
            if (c.exposure+1.e-6 >= .2 && invoke<Entity>(0x3B390A939AF0B5FCULL,t.id,TRUE) == gun) {
                WEAPON::SET_PED_DROPS_WEAPON(t.id);
                c.dropped = true;
            }
        }
    }
    const double tick = heavy ? cfg.blast.tick : l.tick;
    const double through = std::floor((c.time+1.e-7)/tick)*tick;
    if (through > c.tick) {
        const double seconds = through-c.tick;
        const double dose = heavy ? seconds*(t.type == 2 ? cfg.blast.engine : cfg.blast.ped) :
            t.type == 2 ? seconds*l.engine : integral(through,l)-integral(c.tick,l);
        c.pending += dose*cfg.scale;
        const float points = static_cast<float>(std::floor(c.pending+1.e-7));
        c.pending -= points;
        c.tick = through;
        if (!heavy && l.vaporize && cfg.visuals && t.type==1 && c.time+1.e-6 >= .65 && points>0) {
            finisher_ = t;
            finishPoint_ = hit.point;
        }
        damage(t,points,heavy ? kSniper : kCarbine);
        if (!heavy && t.type == 2 && through+1.e-7 >= l.heat && !ENTITY::IS_ENTITY_DEAD(t.id))
            melt(hit,points);
    }
    if (heavy) return;
    if (t.type == 1 && l.ignite && !c.ignited && c.time+1.e-6 >= l.fireAfter) {
        c.ignited = true;
        if (!ENTITY::IS_ENTITY_DEAD(t.id) && !FIRE::IS_ENTITY_ON_FIRE(t.id)) FIRE::START_ENTITY_FIRE(t.id);
    }
    if (t.type == 2 && l.explode && !c.exploded && c.time+1.e-6 >= l.explodeAfter) {
        c.exploded = true;
        if (!ENTITY::IS_ENTITY_DEAD(t.id)) VEHICLE::EXPLODE_VEHICLE(t.id, TRUE, FALSE);
    }
}

void Hits::slice(const Config& cfg, const Ray& hit, Ped owner) {
    const auto t = hit.target;
    if (cfg.scale <= 0 || !allowed(cfg,t,owner) || !affected_.insert(t)) return;
    if (t.type == 1) {
        split.prepare(cfg,hit,owner);
    }
    ++report.allowed;
    damage(t,(t.type == 1 ? cfg.slice.damage : cfg.slice.engine) * cfg.scale,kCarbine);
    if (t.type == 1 && ENTITY::DOES_ENTITY_EXIST(t.id))
        push(t,unit(hit.point-hit.start),cfg.slice.impulse);
}

void Hits::collect(const Config& cfg, Ped owner, Entity skip, int count) {
    const int cap = electric_ ? 2 : cfg.blast.targets;
    for (int i = 0; i < std::min(count, static_cast<int>(pool_.size())); ++i) {
        const Entity id = pool_[i];
        if (!id || id == skip || id == owner || !ENTITY::DOES_ENTITY_EXIST(id)) continue;
        const float d = (position(id)-center_).length();
        if (!std::isfinite(d) || d >= radius_ || (count_ == cap && d >= candidates_[cap-1].distance)) continue;
        const auto t = identify(id);
        if ((electric_ && t.type == 3) || !allowed(cfg,t,owner) || (t.type == 1 && PED::IS_PED_IN_ANY_VEHICLE(id, TRUE))) continue;
        int j = 0;
        while (j < count_ && candidates_[j].target.id != id) ++j;
        if (j < count_) continue;
        j = std::min(count_, cap-1);
        while (j && candidates_[j-1].distance > d) {
            candidates_[j] = candidates_[j-1];
            --j;
        }
        candidates_[j] = {t, d};
        count_ = std::min(count_+1, cap);
    }
}

void Hits::beginWave(const Config& cfg, const Ray& hit, Ped owner, double now, bool electric) {
    ++waveId_;
    electric_ = electric;
    nextWave_ = now+(electric ? .20 : cfg.blast.interval);
    expires_ = now+cfg.age;
    affected_.count = 0;
    next_ = count_ = 0;
    direction_ = unit(hit.point-hit.start,unit(hit.end-hit.start));
    center_ = hit.point;
    origin_ = center_ + unit(hit.normal,direction_*(-1.f))*.03f;
    radius_ = electric ? 4.f : cfg.blast.radius;
    damage_ = cfg.blast.damage*cfg.scale;
    impulse_ = cfg.blast.impulse;
    const auto t = hit.target;
    Entity skip = t.id;
    if (t.id) {
        affected_.insert(t);
        if (t.type == 1 && PED::IS_PED_IN_ANY_VEHICLE(t.id,TRUE))
            skip = PED::GET_VEHICLE_PED_IS_IN(t.id,FALSE);
        else if (!electric) push(t,unit(position(t.id)-center_,direction_),impulse_);
    }
    if (!electric && !cfg.blast.targets) return;
    const int size = static_cast<int>(pool_.size());
    collect(cfg, owner, skip, worldGetAllPeds(pool_.data(), size));
    collect(cfg, owner, skip, worldGetAllVehicles(pool_.data(), size));
    if (!electric) collect(cfg, owner, skip, worldGetAllObjects(pool_.data(), size));
}

void Hits::wave(const Config& cfg, Request tag, Probes& probes) {
    if (tag.sent > expires_) return;
    tag.waveId = waveId_;
    tag.stage = Stage::Wave;
    const int end = std::min(next_+4, count_);
    for (; next_ < end; ++next_) {
        const auto t = candidates_[next_].target;
        if (!allowed(cfg,t,tag.owner)) continue;
        tag.intended = t;
        tag.a.start = origin_;
        tag.a.end = position(t.id);
        if (!finite(tag.a.end) || (tag.a.end-center_).length() >= radius_) continue;
        if (!probes.send(tag)) break;
    }
}

void Hits::resolve(const Config& cfg, const Request& r, double now) {
    if (r.waveId != waveId_ || now > expires_ || cfg.scale <= 0) return;
    const Target t = r.intended;
    if (r.failed || (r.a.hit && !(r.a.target == t)) || !allowed(cfg,t,r.owner) ||
        (t.type == 1 && PED::IS_PED_IN_ANY_VEHICLE(t.id, TRUE)) || !affected_.insert(t)) return;
    const auto point = position(t.id);
    if (!finite(point) || (point-r.a.end).length() > .75f) return;
    const Vec3 delta = point-center_;
    if (delta.length() >= radius_) return;
    if (electric_) {
        const size_t index = affected_.count-2;
        if (index < arcs.size()) {
            shock(t,(index == 0 ? 22.5 : 11.25)*cfg.scale);
            arcs[index] = {center_,point,now+.15};
        }
        return;
    }
    const float factor = falloff(delta.length(), radius_);
    push(t, unit(delta,direction_), impulse_*factor);
    damage(t, damage_*factor,kSniper);
}
} // namespace superman::heat
