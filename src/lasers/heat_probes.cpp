#include "lasers/heat_probes.h"
#include "enums.h"
#include "lasers/heat_natives.h"

namespace superman::heat {
namespace {
Vec3 bone(Ped ped, int id) {
    // Индексы проверяем при привязке, но не передаём кэшированные индексы
    // в текущий скелет. При смене LOD кость разрешается заново по ID.
    return vec(PED::GET_PED_BONE_COORDS(ped,id,0.f,0.f,0.f));
}
bool sensible(Vec3 p) { return finite(p) && p.dot(p) > .00001f; }

void start(Ray& ray, Request& r) {
    if (!finite(ray.start) || !finite(ray.end)) { r.failed = true; return; }
    // Мир, машины, живые педы, ragdoll, объекты и стекло. Исключаем только
    // владельца и объекты без коллизии. Никакой синхронной прокрутки WAIT.
    ray.handle = WORLDPROBE::_0x7EE9F5D83DD4F90E(ray.start.x, ray.start.y, ray.start.z,
        ray.end.x, ray.end.y, ray.end.z, 95, r.owner, 4);
    if (!ray.handle) r.failed = true;
}

void readRay(Ray& ray, Request& r) {
    if (!ray.handle) return;
    BOOL hit = FALSE;
    Vector3 point{}, normal{};
    Entity id = 0;
    const int status = WORLDPROBE::_GET_RAYCAST_RESULT_2(ray.handle, &hit, &point, &normal, &ray.material, &id);
    if (status == 1) return;
    ray.handle = 0;
    if (r.discarded) return;
    if (status != 2) { r.failed = true; return; }
    ray.hit = hit != FALSE;
    ray.point = ray.hit ? vec(point) : ray.end;
    if (!ray.hit) return;
    if (!finite(ray.point) || (ray.point-ray.start).length() > (ray.end-ray.start).length()+.10f ||
        id == r.owner) { r.failed = true; return; }
    ray.normal = unit(vec(normal), unit(ray.start-ray.end));
    // Камера выбирает направление, этот handle нужен только для сравнения.
    // Считать модель сырого результата WORLDPROBE здесь нельзя.
    if (r.stage == Stage::Camera) {
        ray.target.id = id;
        return;
    }
    if (id && !ENTITY::DOES_ENTITY_EXIST(id)) { r.failed = true; return; }
    // Неизвестный тип и статическая геометрия остаются препятствием.
    // Нельзя превращать их в промах, иначе волна пройдёт сквозь стену.
    ray.target = identify(id);
}
} // namespace

Target identify(Entity id) {
    if (!id || !ENTITY::DOES_ENTITY_EXIST(id)) return {};
    const int type = ENTITY::GET_ENTITY_TYPE(id);
    if (type == 3) {
        // У объектов карты может отсутствовать модель, доступная через
        // GET_ENTITY_MODEL. Для импульса достаточно проверенного handle.
        if (!ENTITY::IS_ENTITY_AN_OBJECT(id) || ENTITY::IS_ENTITY_STATIC(id)) return {};
        return {id,3,0};
    }
    if (type == 1) {
        if (!ENTITY::IS_ENTITY_A_PED(id)) return {};
    } else if (type == 2) {
        if (!ENTITY::IS_ENTITY_A_VEHICLE(id)) return {};
    } else return {};
    const Hash model = type == 1 ? checkedModel(id,"ped     ") : checkedModel(id,"vehicle ");
    return model ? Target{id,type,model} : Target{};
}

bool cameraPose(Camera& camera) {
    const bool gameplay = CAM::IS_GAMEPLAY_CAM_RENDERING() != FALSE;
    auto p = vec(gameplay ? CAM::GET_GAMEPLAY_CAM_COORD() : CAM::_GET_GAMEPLAY_CAM_COORDS());
    auto r = vec(gameplay ? CAM::GET_GAMEPLAY_CAM_ROT(2) : CAM::_GET_GAMEPLAY_CAM_ROT(2));
    if (!sensible(p) || !finite(r)) {
        p = vec(CAM::GET_GAMEPLAY_CAM_COORD());
        r = vec(CAM::GET_GAMEPLAY_CAM_ROT(2));
    }
    if (!finite(p) || !finite(r)) return false;
    camera = basis(p, r);
    return finite(camera.forward) && finite(camera.right);
}

void Skeleton::bind(Ped ped, Hash model, const Config& cfg) {
    head = PED::GET_PED_BONE_INDEX(ped, SKEL_Head);
    left = PED::GET_PED_BONE_INDEX(ped, FB_L_Eye_000);
    right = PED::GET_PED_BONE_INDEX(ped, FB_R_Eye_000);
    const auto it = cfg.overrides.find(model);
    profile = it == cfg.overrides.end() ? cfg.eyes : it->second;
}

bool Skeleton::read(Ped ped, Face& out) const {
    if (head < 0) return false;
    const Vec3 h = bone(ped, SKEL_Head), body = vec(ENTITY::GET_ENTITY_COORDS(ped, TRUE));
    const auto height = (h-body).length();
    if (!sensible(h) || !finite(body) || height < .22f || height > 1.65f) return false;
    Vec3 a{}, b{};
    if (left >= 0 && right >= 0 && left != right) {
        a = bone(ped, FB_L_Eye_000);
        b = bone(ped, FB_R_Eye_000);
    }
    const float gap = (b-a).length();
    const bool eyes = sensible(a) && sensible(b) && (a-h).length() < .32f &&
        (b-h).length() < .32f && gap > .018f && gap < .19f;
    // SKEL_Head принимает ID, а не индекс. Выбираем оси кости по направлению
    // скелета, чтобы не считать локальную Z модели мировой вертикалью в Boost.
    const Vec3 rightHint = eyes ? unit(b-a) :
        unit(vec(ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(ped, 1, 0, 0))-body);
    if (rightHint.length() < .9f) return false;
    const Vec3 upHint = unit(h-body, {0,0,1});
    const Vec3 faceHint = unit(cross(upHint, rightHint),unit(vec(ENTITY::GET_ENTITY_FORWARD_VECTOR(ped))));
    // Мимические кости вращаются с головой, даже когда поза клипа
    // поворачивает позвоночник на 90 градусов относительно сущности.
    const Vec3 frontHint = eyes ? unit((a+b)*.5f-h,faceHint) : faceHint;
    // Для штатной модели без поправок дополнительные запросы осей не нужны.
    if (eyes && upHint.z > .85f && profile.left.dot(profile.left) == 0 && profile.right.dot(profile.right) == 0) {
        // На зеркальном скелете порядок глаз меняет знак векторного произведения.
        const bool reversed = ((a+b)*.5f-h).dot(faceHint) < -.02f;
        out = {a,b,reversed ? faceHint*(-1.f) : faceHint};
        return faceHint.length() > .9f;
    }
    const Vec3 axes[] = {
        unit(vec(PED::GET_PED_BONE_COORDS(ped, SKEL_Head, .1f, 0, 0))-h),
        unit(vec(PED::GET_PED_BONE_COORDS(ped, SKEL_Head, 0, .1f, 0))-h),
        unit(vec(PED::GET_PED_BONE_COORDS(ped, SKEL_Head, 0, 0, .1f))-h)
    };
    // Подбираем и знак, и перестановку осей для модели без лицевых костей.
    auto closest = [&](Vec3 hint, Vec3 exclude) {
        float score = 0;
        Vec3 result = hint;
        for (auto axis : axes) {
            const float dot = axis.dot(hint);
            if (std::abs(axis.dot(exclude)) > .6f || std::abs(dot) <= score) continue;
            score = std::abs(dot);
            result = axis * (dot < 0 ? -1.f : 1.f);
        }
        return result;
    };
    const Vec3 x = eyes ? rightHint : closest(rightHint,{});
    Vec3 y = closest(frontHint,x);
    Vec3 z = unit(cross(x,y));
    y = unit(cross(z,x));
    if (y.length() < .9f) return false;
    auto offset = [&](Vec3 p) { return x*p.x + y*p.y + z*p.z; };
    if (!eyes) {
        const Vec3 center = h + y*profile.forward + z*profile.up;
        a = center-x*profile.spacing;
        b = center+x*profile.spacing;
    }
    out = {a+offset(profile.left), b+offset(profile.right), y};
    const float spacing = (out.right-out.left).length();
    return sensible(out.left) && sensible(out.right) && (out.left-h).length() < .4f &&
        (out.right-h).length() < .4f && spacing > .009f && spacing < .25f &&
        (out.center()-h).dot(y) > -.02f;
}

const Ray* Request::primary() const {
    if (!a.hit) return b.hit ? &b : nullptr;
    if (!b.hit) return &a;
    if (intended.id && (a.target.id == intended.id) != (b.target.id == intended.id))
        return a.target.id == intended.id ? &a : &b;
    return (a.point-a.start).length() <= (b.point-b.start).length() ? &a : &b;
}

bool Probes::send(Request r) {
    for (auto& slot : slots_) if (!slot.serial) {
        r.serial = ++serial_;
        start(r.a, r);
        if (r.stage == Stage::Pair) start(r.b, r);
        slot = r;
        return true;
    }
    return false;
}
void Probes::poll(double now, float maxAge) {
    for (auto& r : slots_) if (r.serial) {
        if (now-r.sent > maxAge+1.e-6) r.discarded = true;
        readRay(r.a, r);
        readRay(r.b, r);
        if (r.discarded && !r.pending()) r.serial = 0;
    }
}
bool Probes::pop(Stage stage, Request& result) {
    Request* oldest = nullptr;
    for (auto& r : slots_) if (r.serial && !r.discarded && r.stage == stage &&
        (!oldest || r.serial < oldest->serial)) oldest = &r;
    if (!oldest || oldest->pending()) return false;
    result = *oldest;
    oldest->serial = 0;
    return true;
}
void Probes::cancel() {
    for (auto& r : slots_) {
        r.discarded = true;
        if (!r.pending()) r.serial = 0;
    }
}
size_t Probes::active() const {
    return static_cast<size_t>(std::count_if(slots_.begin(), slots_.end(),
        [](const Request& r) { return r.serial != 0; }));
}
} // namespace superman::heat
