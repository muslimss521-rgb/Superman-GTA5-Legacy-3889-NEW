#include "lasers/heat_hits.h"
#include "lasers/heat_render.h"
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

float health(Target t) {
    return t.type == 2 ? VEHICLE::GET_VEHICLE_ENGINE_HEALTH(t.id) : float(ENTITY::GET_ENTITY_HEALTH(t.id));
}
void damage(Metrics& stats, Target t, float amount, Hash weapon) {
    if (t.type != 1 && t.type != 2) return;
    if (!std::isfinite(amount) || amount <= 0) return;
    stats.applied += t.type == 1 ? std::round(amount) : amount;
    stats.reason = "applied";
    if (!stats.pending.id) {
        stats.pending = t;
        stats.before = health(t);
        stats.armor = t.type == 1 ? PED::GET_PED_ARMOUR(t.id) : 0;
    }
    if (t.type == 1) {
        const int n = static_cast<int>(std::lround(amount));
        // Обёртка SDK 2016 года передаёт лишь три аргумента. Задаём
        // тип урона явно. Никаких снарядов, гильз или выстрелов в мире.
        if (n > 0) invoke<Void>(0x697157CED63F18D4ULL,t.id,n,FALSE,0,weapon);
    } else if (t.type == 2) {
        const float health = VEHICLE::GET_VEHICLE_ENGINE_HEALTH(t.id);
        if (std::isfinite(health))
            VEHICLE::SET_VEHICLE_ENGINE_HEALTH(t.id, std::max(-4000.f, health - amount));
    }
}
// После прогрева кузов теряет прочность и деформируется в точке контакта.
// Локальное смещение пересчитываем каждый раз, так как машина движется.
void melt(Metrics& stats, const Ray& hit, float amount) {
    const auto id = hit.target.id;
    if (!finite(hit.point) || amount <= 0.f) return;
    const auto p = ENTITY::GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS(
        id,hit.point.x,hit.point.y,hit.point.z);
    const float hp = VEHICLE::GET_VEHICLE_BODY_HEALTH(id);
    if (!finite(vec(p)) || !std::isfinite(hp)) return;
    VEHICLE::SET_VEHICLE_BODY_HEALTH(id,std::max(0.f,hp-amount));
    VEHICLE::SET_VEHICLE_DAMAGE(id,p.x,p.y,p.z,std::min(120.f,amount*4.f),.35f,FALSE);
    stats.deformation = vec(VEHICLE::GET_VEHICLE_DEFORMATION_AT_POS(id,p.x,p.y,p.z)).length();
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
int nearestWheel(Vehicle car, Hash model, Vec3 point, float radius) {
    if (!VEHICLE::GET_VEHICLE_TYRES_CAN_BURST(car) || !VEHICLE::IS_THIS_MODEL_A_CAR(model)) return -1;
    char names[][10] = {"wheel_lf","wheel_rf","wheel_lr","wheel_rr"};
    constexpr int tyre[] = {0,1,4,5};
    int result = -1;
    for (int i=0; i<4; ++i) {
        const int bone = ENTITY::GET_ENTITY_BONE_INDEX_BY_NAME(car,names[i]);
        if (bone < 0) continue;
        const Vec3 at = vec(ENTITY::GET_WORLD_POSITION_OF_ENTITY_BONE(car,bone));
        const float distance = (at-point).length();
        if (distance <= radius) { result = tyre[i]; radius = distance; }
    }
    return result;
}
} // namespace

void Metrics::sample() {
    if (pending.id && identify(pending.id) == pending) {
        after = health(pending);
        armorAfter = pending.type == 1 ? PED::GET_PED_ARMOUR(pending.id) : 0;
    }
    pending = {};
}
void Metrics::report(Mode mode, double now) {
#ifdef SUPERMAN_HEAT_TRACE
    if (!trace::record || now < reportAt) return;
    reportAt = now+.2;
    char row[trace::rowSize]{};
    std::snprintf(row,sizeof(row),
        "Mode=%d cam=%u eyes=%u hit=%u allowed=%u dose=%.2f applied=%.0f age=%.1fms id=%d type=%d model=%08X mat=%08X hp=%.1f/%.1f armor=%d/%d dent=%.3f %s",
        int(mode)+1,cameras,eyes,contacts,allowed,dose,applied,age*1000,target.id,target.type,
        unsigned(target.model),unsigned(material),before,after,armor,armorAfter,deformation,reason);
    trace::report(int(mode),row);
#else
    (void)mode;
    (void)now;
#endif
}
void Hits::reset() {
    loseContact();
    affected_.count = exploded_.count = disarmed_.count = 0;
    next_ = count_ = 0;
    nextWave_ = expires_ = 0;
    fractions_ = {};
    ++generation_;
}
void Hits::loseContact() { laser_ = heavy_ = {}; vaporized_ = false; }
float Hits::heat(const Config& cfg) const {
    return clamp01(static_cast<float>(laser_.time/cfg.laser.heat));
}

void Hits::update(const Config& cfg, Ped owner, float dt) {
    for (auto& cold : cold_) if (cold.left > 0) {
        const auto t = cold.target;
        if (cfg.scale <= 0 || !allowed(cfg,t,owner)) { cold = {}; continue; }
        const Vec3 v = vec(ENTITY::GET_ENTITY_VELOCITY(t.id));
        const float factor = std::exp(-8.f*std::min(dt,cold.left));
        if (finite(v)) ENTITY::SET_ENTITY_VELOCITY(t.id,v.x*factor,v.y*factor,v.z);
        cold.left -= dt;
    }
}

void Hits::fraction(Target t, double amount) {
    auto entry = std::find_if(fractions_.begin(),fractions_.end(),
        [t](const Fraction& f){return f.target == t;});
    if (entry == fractions_.end()) {
        entry = fractions_.begin()+(cursor_++ % fractions_.size());
        *entry = {t,0};
    }
    stats.dose += amount;
    entry->value += amount;
    const auto whole = std::floor(entry->value+1.e-7);
    entry->value -= whole;
    damage(stats,t,float(whole),kSniper);
}

void Hits::expose(const Config& cfg, Mode mode, const Ray& hit, Ped owner, double now) {
    using Profile = Config::Profile;
    vaporized_ = false;
    const Target t = hit.target;
    if (!hit.hit || (t.id && !allowed(cfg,t,owner))) {
        stats.reason = hit.hit ? "protected-or-invalid" : "miss";
        loseContact();
        return;
    }
    ++stats.allowed;
    stats.reason = cfg.scale > 0 ? "contact" : "visual-only";
    const bool blast = mode == Mode::Blast;
    auto& c = blast ? heavy_ : laser_;
    const auto& l = cfg.laser;
    const auto& b = cfg.blast;
    const double gap = now-c.last;
    if (c.last < 0 || !(c.target == t) || gap < 0 || gap > cfg.age+1.e-6 ||
        (!t.id && (hit.point-c.point).length() > .35f)) {
        c = {};
        c.target = t;
        c.point = hit.point;
    } else c.time += gap;
    c.last = now;
    if (cfg.scale <= 0) return;
    if (!blast && cfg.profile == Profile::Freeze) {
        if (t.id && c.time+1.e-6 >= .35) {
            for (auto& f : cold_) if (f.target == t) { f.left = 1.2f; return; }
            for (auto& f : cold_) if (f.left <= 0) { f = {t,1.2f}; break; }
        }
        return;
    }
    if (!blast && cfg.profile == Profile::Disarm) {
        const Entity gun = t.type == 1 && !PED::IS_PED_IN_ANY_VEHICLE(t.id,TRUE) &&
            WEAPON::IS_PED_ARMED(t.id,7) ? invoke<Entity>(0x3B390A939AF0B5FCULL,t.id,0) : 0;
        if (!gun || !ENTITY::DOES_ENTITY_EXIST(gun) || !ENTITY::IS_ENTITY_AN_OBJECT(gun) ||
            !((position(gun)-hit.point).length() <= .12f)) { c.weapon = 0; return; }
        if (c.weapon != gun) { c.weapon = gun; c.since = now; }
        if (now-c.since+1.e-6 >= .20 && disarmed_.insert(t)) WEAPON::SET_PED_DROPS_WEAPON(t.id);
        return;
    }
    const bool electric = !blast && cfg.profile == Profile::Electric;
    if (t.type == 2 && !electric && VEHICLE::GET_VEHICLE_ENGINE_HEALTH(t.id) > 0 &&
        (blast ? b.explode : l.explode && c.time+1.e-6 >= l.explodeAfter)) {
        if (exploded_.insert(t)) {
            ++generation_;
            count_ = next_ = 0;
            VEHICLE::EXPLODE_VEHICLE(t.id,TRUE,FALSE);
        }
        return;
    }
    if ((blast || (electric && t.id)) && now+1.e-6 >= nextWave_) {
        if (electric) fraction(t,45.*cfg.scale);
        beginWave(cfg,hit,owner,now,electric);
    }
    if (!t.id || electric) return;
    if (!blast && t.type == 2 && l.tyres) {
        const int wheel = nearestWheel(t.id,t.model,hit.point,l.tyreRadius);
        if (wheel != c.wheel) { c.wheel = wheel; c.since = now; }
        if (wheel >= 0 && !(c.burst & (1<<wheel)) && now-c.since+1.e-6 >= l.tyreHeat) {
            c.burst |= 1<<wheel;
            if (!VEHICLE::IS_VEHICLE_TYRE_BURST(t.id,wheel,FALSE))
                VEHICLE::SET_VEHICLE_TYRE_BURST(t.id,wheel,FALSE,1000.f);
        }
    }
    const double period = blast ? b.tick : l.tick;
    const double through = std::floor((c.time+1.e-7)/period)*period;
    if (through > c.tick) {
        const double seconds = through-c.tick;
        const double dose = blast ? seconds*(t.type == 2 ? b.engine : b.ped) :
            t.type == 2 ? seconds*l.engine : integral(through,l)-integral(c.tick,l);
        stats.dose += dose*cfg.scale;
        c.pending += dose*cfg.scale;
        const double whole = std::floor(c.pending+1.e-7);
        c.pending -= whole;
        damage(stats,t,float(whole),blast ? kSniper : kCarbine);
        if (!blast && t.type == 2 && through > l.heat+1.e-6 && !ENTITY::IS_ENTITY_DEAD(t.id)) {
            const double hot = through-std::max(c.tick,double(l.heat));
            melt(stats,hit,float(hot*l.engine*cfg.scale));
        }
        c.tick = through;
        vaporized_ = !blast && cfg.profile == Profile::Vaporize && t.type == 1 &&
            c.time+1.e-6 >= .65 && ENTITY::IS_ENTITY_DEAD(t.id);
    }
    if (!blast && t.type == 1 && l.ignite && !c.ignited && c.time+1.e-6 >= l.fireAfter) {
        c.ignited = true;
        if (!ENTITY::IS_ENTITY_DEAD(t.id) && !FIRE::IS_ENTITY_ON_FIRE(t.id)) FIRE::START_ENTITY_FIRE(t.id);
    }
}

void Hits::slice(const Config& cfg, const Ray& hit, Ped owner) {
    const auto t = hit.target;
    if (cfg.scale <= 0 || !allowed(cfg,t,owner) || !affected_.insert(t)) {
        stats.reason = "filtered-or-repeat";
        return;
    }
    ++stats.allowed;
    stats.dose += (t.type == 1 ? cfg.slice.damage : cfg.slice.engine)*cfg.scale;
    if (t.type == 1) push(t, unit(hit.point-hit.start), cfg.slice.impulse);
    damage(stats,t,(t.type == 1 ? cfg.slice.damage : cfg.slice.engine) * cfg.scale,kMachete);
}

void Hits::collect(const Config& cfg, Ped owner, Entity skip, int count) {
    const int cap = cfg.blast.targets;
    for (int i = 0; i < std::min(count, static_cast<int>(pool_.size())); ++i) {
        const Entity id = pool_[i];
        if (!id || id == skip || id == owner || !ENTITY::DOES_ENTITY_EXIST(id)) continue;
        const float d = (position(id)-center_).length();
        if (!std::isfinite(d) || d >= radius_ || (count_ == cap && d >= candidates_[cap-1].distance)) continue;
        const auto t = identify(id);
        if (!allowed(cfg,t,owner) || (t.type == 1 && PED::IS_PED_IN_ANY_VEHICLE(id, TRUE))) continue;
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
    const auto& b = cfg.blast;
    ++generation_;
    nextWave_ = now+(electric ? .20 : b.interval);
    expires_ = now+cfg.age;
    affected_.count = 0;
    count_ = next_ = chains_ = 0;
    electric_ = electric;
    direction_ = unit(hit.point-hit.start,unit(hit.end-hit.start));
    center_ = hit.point;
    origin_ = center_+unit(hit.normal,direction_*(-1.f))*.03f;
    radius_ = electric ? 4.f : b.radius;
    damage_ = b.damage*cfg.scale;
    impulse_ = b.impulse;
    const auto t = hit.target;
    Entity skip = t.id;
    if (affected_.insert(t) && !electric) {
        if (t.type == 1 && PED::IS_PED_IN_ANY_VEHICLE(t.id,TRUE))
            skip = PED::GET_VEHICLE_PED_IS_IN(t.id,FALSE);
        push(t,direction_,impulse_);
    }
    if (!b.targets) return;
    const int size = static_cast<int>(pool_.size());
    collect(cfg, owner, skip, worldGetAllPeds(pool_.data(), size));
    collect(cfg, owner, skip, worldGetAllVehicles(pool_.data(), size));
    collect(cfg, owner, skip, worldGetAllObjects(pool_.data(), size));
}

void Hits::wave(const Config& cfg, Request tag, Probes& probes) {
    if (cfg.scale <= 0 || tag.sent > expires_ || (electric_ && chains_ >= 2)) return;
    tag.wave = generation_;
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

void Hits::resolve(const Config& cfg, const Request& r, double now, Renderer& renderer) {
    if (cfg.scale <= 0 || r.wave != generation_ || now > expires_ || (electric_ && chains_ >= 2)) return;
    const Target t = r.intended;
    if (r.failed || (r.a.hit && !(r.a.target == t)) || !allowed(cfg,t,r.owner) ||
        (t.type == 1 && PED::IS_PED_IN_ANY_VEHICLE(t.id, TRUE)) || !affected_.insert(t)) return;
    const auto point = position(t.id);
    if (!finite(point) || (point-r.a.end).length() > .75f) return;
    const Vec3 delta = point-center_;
    if (electric_) {
        if (delta.length() >= radius_) return;
        fraction(t,(chains_++ ? 11.25 : 22.5)*cfg.scale);
        renderer.arc(center_,point,now);
        return;
    }
    const float factor = falloff(delta.length(), radius_);
    push(t, unit(delta,direction_), impulse_*factor);
    fraction(t, damage_*factor);
}
} // namespace superman::heat
