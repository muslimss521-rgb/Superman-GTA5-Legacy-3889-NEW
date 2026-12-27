#include "slice/DismembermentController.h"
#include "lasers/heat_natives.h"

namespace superman::heat {
void DismembermentController::clear() noexcept {
    for (auto& s : slots_) s.target = {};
}

void DismembermentController::prepare(const Config& cfg, const Ray& hit, Ped owner) {
    const auto t = hit.target;
    if (!cfg.visuals || !cfg.slice.split || cfg.slice.vertical || !hit.hit ||
        cfg.scale <= 0.f || cfg.slice.damage <= 0.f || !owner || !t.id || t.id == owner ||
        t.type != 1 || !(identify(t.id)==t) || !PED::IS_PED_HUMAN(t.id) ||
        PED::IS_PED_A_PLAYER(t.id) || PED::IS_PED_IN_ANY_VEHICLE(t.id,TRUE) ||
        ENTITY::IS_ENTITY_A_MISSION_ENTITY(t.id) || !ENTITY::IS_ENTITY_VISIBLE(t.id) ||
        ENTITY::IS_ENTITY_DEAD(t.id) || (hit.point-hit.start).length() > cfg.slice.splitRange) return;
    Slot* freeSlot = nullptr;
    for (int i=0;i<cfg.slice.maxSplits && i<int(slots_.size());++i) {
        if (slots_[i].target==t) return;
        if (!slots_[i].target.id && !freeSlot) freeSlot = &slots_[i];
    }
    // До урона сохраняем позу. Если урон окажется несмертельным, ничего не рисуем.
    if (!freeSlot || !freeSlot->parts.capture(t.id,hit,cfg.slice.impulse)) return;
    freeSlot->target = t;
    freeSlot->owner = owner;
    freeSlot->age = 0.f;
    freeSlot->confirmed = false;
}

void DismembermentController::update(const Config& cfg, Ped owner, float dt) {
    if (!owner || !std::isfinite(dt) || !cfg.visuals || !cfg.slice.split) { clear(); return; }
    dt = std::clamp(dt,0.f,.1f);
    for (auto& s : slots_) {
        const Ped id = s.target.id;
        if (!id) continue;
        if (owner != s.owner || owner == id || !(identify(id)==s.target) ||
            PED::IS_PED_A_PLAYER(id) || ENTITY::IS_ENTITY_A_MISSION_ENTITY(id) ||
            PED::IS_PED_IN_ANY_VEHICLE(id,TRUE)) { s.target = {}; continue; }
        s.age += dt;
        if (!ENTITY::IS_ENTITY_DEAD(id)) {
            if (s.confirmed || s.age >= .12f) s.target = {};
            continue;
        }
        if (!s.confirmed) { s.confirmed = true; s.age = 0.f; }
        const float remaining = cfg.slice.splitLife-s.age;
        const Vec3 camera = vec(CAM::GET_GAMEPLAY_CAM_COORD());
        if (remaining <= 0.f || !finite(camera) ||
            (camera-s.parts.upper.center).length() > cfg.slice.splitRange+5.f) {
            s.target = {};
            continue;
        }
        // Скрытие только на этот кадр. Не удаляем NPC, не меняем его
        // коллизию и не оставляем постоянного флага при выгрузке скрипта.
        NETWORK::SET_ENTITY_LOCALLY_INVISIBLE(id);
        const float glow = std::exp(-2.7f*s.age);
        const int alpha = int(255.f*clamp01(remaining/.22f));
        for (auto* part : {&s.parts.upper,&s.parts.lower}) {
            part->advance(dt);
            part->draw(glow,alpha);
        }
    }
}
} // namespace superman::heat
