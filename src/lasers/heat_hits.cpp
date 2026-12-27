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
        if (n > 0) invoke<Void>(0x697157CED63F18D4ULL,t.id,n,FALSE,0,weapon);
    } else if (t.type == 2) {
        const float health = VEHICLE::GET_VEHICLE_ENGINE_HEALTH(t.id);
        if (std::isfinite(health))
            VEHICLE::SET_VEHICLE_ENGINE_HEALTH(t.id, std::max(-4000.f, health - amount));
    }
}
// Короткий выстрел пересекает область подтверждённого контакта.
// В SDK 2016 флаг назван isVisible, в игре TRUE скрывает снаряд.
void direct(const Ray& hit, Ped owner, float amount, Hash weapon) {
    if (!hit.hit || !hit.target.id || hit.target.id == owner || hit.target.type == 3 ||
        !finite(hit.point) || !finite(hit.start) || !std::isfinite(amount) || amount < .5f) return;
    const Vec3 delta = hit.point-hit.start;
    const float distance = delta.length();
    if (distance < .001f || !WEAPON::HAS_WEAPON_ASSET_LOADED(weapon)) {
        // Пока оружие загружается, сохраняем урон без второго попадания.
        damage(hit.target,amount,weapon);
        return;
    }
    const auto dir = unit(delta);
    const auto a = hit.point-dir*std::min(.28f,distance);
    const auto b = hit.point+dir*.34f;
    GAMEPLAY::SHOOT_SINGLE_BULLET_BETWEEN_COORDS(a.x,a.y,a.z,b.x,b.y,b.z,
        static_cast<int>(std::lround(amount)),TRUE,weapon,owner,FALSE,TRUE,1000.f);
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
    VEHICLE::SET_VEHICLE_DAMAGE(id,p.x,p.y,p.z,std::min(550.f,amount*16.f),.6f,FALSE);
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

// Заморозка переживает отпускание R. Никогда не размораживаем новый объект
// при повторном использовании дескриптора с другой моделью.
void Hits::thaw(float dt, bool all) {
    for (auto& f : frozen_) {
        if (!f.target.id) continue;
        f.left -= dt;
        if (!all && f.left > 0) continue;
        if (identify(f.target.id) == f.target)
            ENTITY::FREEZE_ENTITY_POSITION(f.target.id,FALSE);
        f = {};
    }
}
void Hits::freeze(Target t) {
    if (t.type != 1 && t.type != 2) return;
    if (t.type == 1 && PED::IS_PED_IN_ANY_VEHICLE(t.id,TRUE)) return;
    Frozen* slot = nullptr;
    for (auto& f : frozen_) {
        if (f.target == t) { f.left = 2.f; return; }
        if (!f.target.id) slot = &f;
    }
    if (!slot || ENTITY::IS_ENTITY_STATIC(t.id)) return;
    ENTITY::FREEZE_ENTITY_POSITION(t.id,TRUE);
    *slot = {t,2.f};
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
    affected_.count = 0;
    next_ = count_ = 0;
}
void Hits::loseContact() { contact_ = {}; }
float Hits::heat(const Config& cfg) const { return clamp01(static_cast<float>(contact_.time/cfg.laser.heat)); }

void Hits::continuous(const Config& cfg, const Ray& hit, Ped owner, double timestamp, Mode mode) {
    auto& c = contact_;
    const auto& l = cfg.laser;
    const Target t = hit.target;
    const double dt = timestamp - c.last;
    if ((t.id && !allowed(cfg,t,owner)) || !hit.hit) { loseContact(); return; }
    // У кузова опорный ключ постоянный. Для мира без handle фиксируем участок,
    // чтобы скольжение вдоль стены не переносило раскалённую точку на другой дом.
    if (c.last < 0 || !(c.target == t) || dt < 0 || dt > cfg.age+1.e-6 ||
        (!t.id && (c.point-hit.point).length() > .35f)) {
        loseContact();
        c.target = t;
        c.point = hit.point;
        c.last = timestamp;
        return;
    }
    c.last = timestamp;
    c.time += dt;
    if (cfg.scale <= 0 || !t.id) return;
    // Начислять только завершённые интервалы. Кадр на 66 мс закрывает
    // первые 50 мс, ещё 16 мс перейдут в следующий интервал той же цели.
    const double through = std::floor((c.time+1.e-7)/l.tick)*l.tick;
    if (through > c.tick) {
        c.pending += cfg.scale * (t.type == 2 ? l.engine*(through-c.tick) :
            integral(through,l)-integral(c.tick,l));
        c.tick = through;
        const double amount = std::floor(c.pending+1.e-7);
        const float points = static_cast<float>(amount);
        if (mode == Mode::Freeze) freeze(t);
        if (mode == Mode::Electric && c.time >= c.nextShock) {
            c.nextShock = c.time+.35;
            if (t.type == 1 && !PED::IS_PED_IN_ANY_VEHICLE(t.id,TRUE) && PED::CAN_PED_RAGDOLL(t.id))
                PED::SET_PED_TO_RAGDOLL(t.id,500,900,0,FALSE,FALSE,FALSE);
            if (t.type == 2) VEHICLE::SET_VEHICLE_ENGINE_ON(t.id,FALSE,TRUE,FALSE);
        }
        direct(hit,owner,points,kCarbine);
        if (mode == Mode::Laser && t.type == 2 && ENTITY::DOES_ENTITY_EXIST(t.id) &&
            !ENTITY::IS_ENTITY_DEAD(t.id))
            melt(hit,points*(1.f+heat(cfg)));
        c.pending -= amount;
    }
    if (mode != Mode::Laser) return;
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
    direct(hit,owner,(t.type == 1 ? cfg.slice.damage : cfg.slice.engine) * cfg.scale,kCarbine);
    if (t.type == 1 && ENTITY::DOES_ENTITY_EXIST(t.id))
        push(t,unit(hit.point-hit.start),cfg.slice.impulse);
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

void Hits::blast(const Config& cfg, const Ray& hit, Ped owner, float q) {
    if (cfg.scale <= 0 || !hit.hit) return;
    const auto t = hit.target;
    const auto& b = cfg.blast;
    direction_ = unit(hit.point-hit.start, unit(hit.end-hit.start));
    center_ = hit.point;
    origin_ = center_ + hit.normal*.03f;
    radius_ = mix(b.radiusMin, b.radiusMax, q);
    damage_ = mix(b.areaMin, b.areaMax, q)*cfg.scale;
    impulse_ = mix(b.impulseMin, b.impulseMax, q);
    Entity skip = t.id;
    if (allowed(cfg,t,owner) && affected_.insert(t)) {
        if (t.type == 1 && PED::IS_PED_IN_ANY_VEHICLE(t.id, TRUE))
            skip = PED::GET_VEHICLE_PED_IS_IN(t.id, FALSE);
        if (t.type == 2 && b.explode && q >= 1) {
            VEHICLE::EXPLODE_VEHICLE(t.id, TRUE, FALSE);
            return; // Область реального взрыва уже рассчитывает RAGE.
        }
        const float total = cfg.scale*(t.type == 1 ? mix(b.damageMin,b.damageMax,q) : mix(b.engineMin,b.engineMax,q));
        // Один пункт общего урона — ожог без распространения огня и таймера горения.
        const bool burn = t.type == 1 && total >= 2.f;
        if (burn) damage(t,1.f,kFire);
        if (!burn || !ENTITY::IS_ENTITY_DEAD(t.id)) direct(hit,owner,total-(burn ? 1.f : 0.f),kSniper);
        if (ENTITY::DOES_ENTITY_EXIST(t.id)) push(t, unit(position(t.id)-center_, direction_), impulse_);
    }
    if (!b.targets) return;
    const int size = static_cast<int>(pool_.size());
    collect(cfg, owner, skip, worldGetAllPeds(pool_.data(), size));
    collect(cfg, owner, skip, worldGetAllVehicles(pool_.data(), size));
    collect(cfg, owner, skip, worldGetAllObjects(pool_.data(), size));
}

void Hits::wave(const Config& cfg, Request tag, Probes& probes) {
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

void Hits::resolve(const Config& cfg, const Request& r) {
    const Target t = r.intended;
    if (r.failed || (r.a.hit && !(r.a.target == t)) || !allowed(cfg,t,r.owner) ||
        (t.type == 1 && PED::IS_PED_IN_ANY_VEHICLE(t.id, TRUE)) || !affected_.insert(t)) return;
    const auto point = position(t.id);
    if (!finite(point) || (point-r.a.end).length() > .75f) return;
    const Vec3 delta = point-center_;
    const float factor = falloff(delta.length(), radius_);
    push(t, unit(delta,direction_), impulse_*factor);
    damage(t, damage_*factor,kSniper);
}
} // namespace superman::heat
