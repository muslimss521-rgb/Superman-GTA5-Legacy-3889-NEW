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

void damage(Target t, float amount) {
    if (amount <= 0) return;
    if (t.type == 1) {
        const int n = static_cast<int>(std::lround(amount));
        // Обёртка SDK 2016 года передаёт лишь три аргумента. Задаём
        // дополнительные слоты явно, включая нулевой хеш оружия.
        if (n > 0) invoke<Void>(0x697157CED63F18D4ULL,t.id,n,FALSE,0,Hash{0});
    } else if (t.type == 2) {
        const float health = VEHICLE::GET_VEHICLE_ENGINE_HEALTH(t.id);
        if (std::isfinite(health))
            VEHICLE::SET_VEHICLE_ENGINE_HEALTH(t.id, std::max(-4000.f, health - amount));
    }
}
// Короткий отрезок пересекает подтверждённую поверхность. Не стреляем
// повторно от камеры сквозь персонажа или через препятствие перед глазами.
void direct(const Ray& hit, Ped owner, float amount) {
    if (amount <= 0 || !std::isfinite(amount) || !hit.hit ||
        (hit.target.type != 1 && hit.target.type != 2)) return;
    const auto delta = hit.point-hit.start;
    const float distance = delta.length();
    if (!finite(hit.point) || !std::isfinite(distance) || distance < .001f) return;
    if (!WEAPON::HAS_WEAPON_ASSET_LOADED(kCarbine)) {
        // Пока стриминг не завершён, не теряем первый контакт Slice.
        damage(hit.target,amount);
        return;
    }
    const int power = static_cast<int>(std::lround(amount));
    if (power <= 0) return;
    const auto direction = delta*(1.f/distance);
    const auto start = hit.point-direction*std::min(.35f,distance);
    const auto end = hit.point+direction*.30f;
    // В старом SDK предпоследний параметр ошибочно подписан isVisible.
    // Реальные флаги RAGE: isAudible=false, isInvisible=true.
    GAMEPLAY::SHOOT_SINGLE_BULLET_BETWEEN_COORDS(start.x,start.y,start.z,end.x,end.y,end.z,
        power,TRUE,kCarbine,owner,FALSE,TRUE,1000.f);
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

void Hits::reset() {
    loseContact();
    affected_.count = 0;
    next_ = count_ = 0;
}
void Hits::loseContact() { contact_ = {}; }
float Hits::heat(const Config& cfg) const { return clamp01(static_cast<float>(contact_.time/cfg.laser.heat)); }

void Hits::continuous(const Config& cfg, const Ray& hit, Ped owner, double timestamp) {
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
        direct(hit,owner,static_cast<float>(amount));
        c.pending -= amount;
    }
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
    if (t.type == 1) push(t, unit(hit.point-hit.start), cfg.slice.impulse);
    direct(hit,owner, (t.type == 1 ? cfg.slice.damage : cfg.slice.engine) * cfg.scale);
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
        push(t, unit(position(t.id)-center_, direction_), impulse_);
        if (t.type == 2 && b.explode && q >= 1) {
            VEHICLE::EXPLODE_VEHICLE(t.id, TRUE, FALSE);
            return; // Область реального взрыва уже рассчитывает RAGE.
        }
        direct(hit,owner, cfg.scale*(t.type == 1 ? mix(b.damageMin,b.damageMax,q) : mix(b.engineMin,b.engineMax,q)));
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
    damage(t, damage_*factor);
}
} // namespace superman::heat
