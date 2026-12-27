#include "lasers/heat_vision.h"

#include <utility>
#include "enums.h"
#include "lasers/heat_natives.h"

namespace superman::heat {
namespace {
bool down(int key) { return key && (GetAsyncKeyState(key) & 0x8000) != 0; }
void block(int id) { CONTROLS::DISABLE_CONTROL_ACTION(0,id,TRUE); }
void capture(int vk) {
    // Здесь только штатные соответствия VK и действий GTA. Чужие клавиши,
    // в частности ControlDuck, остаются в распоряжении игры и полёта.
    if (vk == 'R') { block(ControlReload); block(ControlMeleeAttackLight); }
    if (vk == 'E') { block(ControlPickup); block(ControlContext); }
    if (vk == 'G') block(ControlDetonate);
}
bool attacking(Phase p) {
    return p != Phase::Idle && p != Phase::Selecting && p != Phase::Recovery;
}
constexpr double eps = 1.e-6;
} // namespace

void HeatVisionController::initialize(Config config, bool sharedCore) {
    shutdown();
    if (!config.enabled) return;
    cfg_ = std::move(config);
    enabled_ = true;
    mode_ = cfg_.mode;
    energy_ = cfg_.energy.capacity;
    now_ = readyAt_ = spent_ = 0;
    nextSign_ = 1;
    last_ = {};
    lookAt_ = 0;
    // Удержание R до F10 не считается командой атаки.
    waitRelease_ = down(cfg_.fire);
    render_.initialize(cfg_,sharedCore);
}

void HeatVisionController::shutdown() noexcept {
    if (!enabled_) return;
    cancel();
    hits_.thaw();
    render_.shutdown(cfg_);
    enabled_ = false;
    owner_ = 0;
    model_ = 0;
}

void HeatVisionController::cancel() {
    probes_.cancel();
    hits_.reset();
    render_.clear();
    pair_ = aim_ = {};
    phase_ = Phase::Idle;
    fadeUntil_ = labelUntil_ = 0;
    sampled_ = false;
    // readyAt_ сохраняется и при открытии меню, и при потере фокуса.
}

const char* HeatVisionController::blocked(Ped ped, const FlightFrame& frame) const {
    DWORD process = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &process);
    if (process != GetCurrentProcessId()) return "focus";
    if (frame.landingRequested || frame.state == FlightState::Landing) return "landing";
    if (frame.state == FlightState::Takeoff) return "takeoff";
    if (frame.state == FlightState::Boost && !cfg_.boost) return "boost";
    if (frame.state == FlightState::Superboost && !cfg_.superboost) return "superboost";
    if (!ped || !ENTITY::DOES_ENTITY_EXIST(ped)) return "no-player";
    if (UI::IS_PAUSE_MENU_ACTIVE()) return "pause";
    if (NETWORK::NETWORK_IS_GAME_IN_PROGRESS()) return "network";
    if (CUTSCENE::IS_CUTSCENE_ACTIVE()) return "cutscene";
    if (STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS()) return "switch";
    if (!PLAYER::IS_PLAYER_CONTROL_ON(PLAYER::PLAYER_ID())) return "control";
    if (ENTITY::IS_ENTITY_DEAD(ped) || PED::IS_PED_DEAD_OR_DYING(ped,TRUE)) return "dead";
    if (PED::IS_PED_IN_ANY_VEHICLE(ped,TRUE) || PED::IS_PED_GETTING_INTO_A_VEHICLE(ped)) return "vehicle";
    if (PED::IS_PED_SWIMMING(ped)) return "swimming";
    if (frame.active()) return frame.player == ped ? nullptr : "owner";
    if (!PED::IS_PED_ON_FOOT(ped)) return "on-foot";
    if (ENTITY::IS_ENTITY_IN_AIR(ped)) return "air";
    if (PED::IS_PED_RAGDOLL(ped)) return "ragdoll";
    if (PED::IS_PED_CLIMBING(ped)) return "climbing";
    if (PED::IS_PED_IN_COVER(ped,FALSE)) return "cover";
    if (PED::IS_PED_IN_MELEE_COMBAT(ped)) return "melee";
    if (cfg_.unarmed && WEAPON::GET_SELECTED_PED_WEAPON(ped) != 0xA2719263u) return "armed";
    return nullptr;
}

bool HeatVisionController::canStart() const {
    if (!cfg_.fire || now_+eps < readyAt_) return false;
    if (cfg_.unlimited) return true;
    const auto& e = cfg_.energy;
    if (mode_ == Mode::Slice) return energy_+eps >= e.slice;
    return (mode_ == Mode::Blast ? e.blast : e.drain) == 0 || energy_ > eps;
}
void HeatVisionController::spend(double cost) {
    if (cfg_.unlimited || cost <= 0) return;
    energy_ = std::max(0.,energy_-cost);
    spent_ = now_;
}
bool HeatVisionController::aiming() const {
    return attacking(phase_);
}

void HeatVisionController::select() {
    block(ControlSelectWeapon);
    block(ControlWeaponWheelNext);
    block(ControlWeaponWheelPrev);
    block(ControlSelectNextWeapon);
    block(ControlSelectPrevWeapon);
    const int next = CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0,ControlSelectNextWeapon) ? 1 : 0;
    const int prev = CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0,ControlSelectPrevWeapon) ? 1 : 0;
    // Стрелки работают и на экранной клавиатуре без физического колеса.
    const bool left = down(VK_LEFT), right = down(VK_RIGHT);
    const int keys = int(right && !previousRight_) - int(left && !previousLeft_);
    previousLeft_ = left;
    previousRight_ = right;
    const int step = next != prev ? next-prev : keys;
    preview_ = static_cast<Mode>((static_cast<int>(preview_)+3+step)%3);
}

Request HeatVisionController::tag(Stage stage) const {
    Request r;
    r.stage = stage;
    r.attack = attack_;
    r.sent = now_;
    r.owner = owner_;
    r.model = model_;
    r.mode = mode_;
    r.origin = face_.center();
    r.direction = mode_ == Mode::Slice ? locked_.forward : camera_.forward;
    r.speed = speed_;
    return r;
}
void HeatVisionController::aim(const Camera& cam, float range) {
    auto r = tag(Stage::Camera);
    r.a.start = cam.origin;
    r.a.end = cam.origin+cam.forward*range;
    if (probes_.send(r)) ++hits_.stats.cameras;
    else hits_.stats.reason = "queue-full";
}
void HeatVisionController::trace(const Face& face, Vec3 point, float range) {
    auto r = tag(Stage::Pair);
    r.intended = aim_.a.target;
    if (mode_ != Mode::Slice) {
        r.source = aim_.sent;
        r.direction = aim_.direction;
    }
    r.origin = face.center();
    if ((point-r.origin).dot(r.direction) <= 0) return;
    // На кузове сохраняем часть межглазного расстояния до самой цели.
    // Обе трассы проверяют укрытия независимо. Урон начисляется одной цели.
    // Камерная трасса хранит только ID. Тип берём из уже проверенной пары.
    const auto* previous = pair_.primary();
    const bool separate = mode_ == Mode::Laser && previous &&
        previous->target.type == 2 && previous->target.id == r.intended.id;
    const auto path = [&](Vec3 eye) {
        const Vec3 offset = separate ? (eye-r.origin)*.7f : Vec3{};
        const auto delta = (point-eye)+offset;
        const float distance = mode_ == Mode::Slice ? range : std::min(range,delta.length()+.045f);
        return Ray{0,eye,eye+unit(delta,r.direction)*distance};
    };
    r.a = path(face.left);
    r.b = path(face.right);
    if (probes_.send(r)) hits_.stats.eyes += 2;
    else hits_.stats.reason = "queue-full";
}
bool HeatVisionController::same(const Request& r) const {
    return r.serial && !r.failed && r.owner == owner_ && r.model == model_ &&
        r.attack == attack_ && r.mode == mode_;
}
bool HeatVisionController::fresh(const Request& r) const {
    if (!same(r) || now_-r.sent > cfg_.age+eps) return false;
    if (r.source >= 0 && now_-r.source > cfg_.age+eps) return false;
    const auto age = static_cast<float>(now_-r.sent);
    const float tolerance = .65f + (std::max(speed_,r.speed)*1.6f+6)*age;
    if ((face_.center()-r.origin).length() > tolerance) return false;
    if (mode_ != Mode::Slice && (!facing_ || camera_.forward.dot(r.direction) < .96f)) return false;
    if (r.stage == Stage::Camera && (camera_.origin-r.a.start).length() > tolerance) return false;
    if (r.stage == Stage::Pair) {
        for (auto ray : {&r.a,&r.b}) {
            if ((ray->point-face_.center()).dot(r.direction) < -.005f) return false;
            if (ray->target.id && !(identify(ray->target.id) == ray->target)) return false;
        }
    }
    const auto* hit = r.primary();
    const Vec3 target = hit ? hit->point : r.a.point;
    return (target-face_.center()).dot(r.direction) > -.005f;
}

void HeatVisionController::begin() {
    cancel();
    ++attack_;
    hits_.stats = {};
    began_ = now_;
    phase_ = mode_ == Mode::Blast ? Phase::Firing : Phase::Warmup;
    render_.play(cfg_,mode_ == Mode::Blast ? Cue::Blast : Cue::Start,owner_);
    if (mode_ != Mode::Slice) return;
    locked_ = camera_;
    sign_ = nextSign_;
    if (cfg_.slice.alternate) nextSign_ = -sign_;
    spend(cfg_.energy.slice);
    readyAt_ = began_+cfg_.slice.warmup+cfg_.slice.duration+cfg_.slice.recovery;
    aim(locked_,cfg_.slice.range);
}
void HeatVisionController::sweep() {
    if (!aim_.serial) return;
    const auto& s = cfg_.slice;
    const auto point = aim_.a.point;
    if ((point-face_.center()).dot(locked_.forward) <= 0 || face_.forward.dot(locked_.forward) < -.1f) {
        cancel();
        return;
    }
    const float d = (point-locked_.origin).length();
    const float half = std::min(s.half,d*std::tan(rad*s.angle));
    const auto axis = s.vertical ? locked_.up : locked_.right;
    const float elapsed = static_cast<float>(now_-began_)-s.warmup;
    const float end = sweepOffset(elapsed,half,sign_,s);
    const float start = sampled_ ? offset_ : -sign_*half;
    const int first = sampled_ ? 1 : 0;
    const int steps = std::min(s.samples-1+first, int(std::ceil(std::abs(end-start)/s.step)));
    for (int i=first; i<=steps; ++i) {
        const float x = steps ? mix(start,end,float(i)/steps) : end;
        trace(face_,point+axis*x,s.range);
    }
    sampled_ = true;
    offset_ = end;
}

void HeatVisionController::results() {
    Request r;
    const bool slice = mode_ == Mode::Slice;
    if (pair_.serial && !fresh(pair_)) pair_ = {};
    while (probes_.pop(Stage::Camera,r)) {
        aim_ = fresh(r) ? r : Request{};
        if (!aim_.serial && !slice) { pair_ = {}; hits_.loseContact(); }
    }
    while (probes_.pop(Stage::Pair,r)) {
        if (!fresh(r)) { hits_.stats.reason = "stale-pair"; pair_ = {}; hits_.loseContact(); continue; }
        if (!slice && phase_ != Phase::Firing) continue;
        pair_ = r;
        const Ray* hit = r.primary();
        hits_.stats.age = now_-(r.source < 0 ? r.sent : r.source);
        if (!hit) { hits_.stats.reason = "miss"; hits_.loseContact(); continue; }
        ++hits_.stats.contacts;
        hits_.stats.target = hit->target;
        hits_.stats.material = hit->material;
        render_.impact(cfg_,mode_,*hit,now_);
        if (slice) hits_.slice(cfg_,*hit,owner_);
        else {
            hits_.expose(cfg_,mode_,*hit,owner_,now_);
            if (hits_.vaporized()) render_.vapor(cfg_,hit->point,now_);
        }
    }
    while (probes_.pop(Stage::Wave,r))
        if (same(r)) hits_.resolve(cfg_,r,now_,render_);
    hits_.wave(cfg_,tag(Stage::Wave),probes_);
}

void HeatVisionController::advance(bool held, float dt) {
    const double elapsed = now_-began_;
    if (mode_ == Mode::Slice) {
        if (camera_.forward.dot(locked_.forward) <= 0 || face_.forward.dot(locked_.forward) < -.1f) {
            cancel();
            return;
        }
        results();
        if (phase_ == Phase::Recovery) {
            if (now_+eps >= readyAt_) cancel();
            return;
        }
        if (elapsed+eps < cfg_.slice.warmup) return;
        if (phase_ == Phase::Warmup) render_.play(cfg_,Cue::Slice,owner_);
        phase_ = Phase::Sweeping;
        sweep();
        if (phase_ == Phase::Sweeping && elapsed+eps >= cfg_.slice.warmup+cfg_.slice.duration)
            phase_ = Phase::Recovery;
        return;
    }
    const bool heavy = mode_ == Mode::Blast;
    const double warmup = heavy ? 0 : cfg_.laser.warmup;
    const float range = heavy ? cfg_.blast.range :
        cfg_.profile == Config::Profile::Freeze ? 120.f : cfg_.laser.range;
    if (held && elapsed+eps >= warmup) {
        if (phase_ == Phase::Warmup) render_.play(cfg_,Cue::Laser,owner_);
        phase_ = Phase::Firing;
        spend(std::clamp(elapsed-warmup,0.,double(dt))*(heavy ? cfg_.energy.blast : cfg_.energy.drain));
    }
    if (!held || !canStart()) {
        cancel();
        fadeUntil_ = now_+cfg_.laser.fade;
        return;
    }
    results();
    if (!facing_) { hits_.loseContact(); return; }
    if (fresh(aim_) && aim_.serial != sentAim_) {
        trace(face_,aim_.a.point,range);
        sentAim_ = aim_.serial;
    }
    aim(camera_,range);
}

void HeatVisionController::draw(bool valid) {
    View v{};
    v.valid = valid;
    v.camera = camera_;
    v.face = face_;
    v.now = now_;
    v.phase = phase_;
    v.mode = phase_ == Phase::Selecting ? preview_ : mode_;
    v.ready = attacking(phase_) || canStart();
    v.showName = now_ < labelUntil_;
    v.heat = hits_.heat(cfg_);
    v.energy = energy()/cfg_.energy.capacity;
    v.glow = glow_ ? .26f : 0;
    if (attacking(phase_)) v.glow = mode_ == Mode::Blast ? 2.f : 1.f;
    else if (now_ < fadeUntil_) v.glow = mix(v.glow,1,clamp01(static_cast<float>((fadeUntil_-now_)/cfg_.laser.fade)));
    if (pair_.serial && (phase_ == Phase::Firing || phase_ == Phase::Sweeping))
        v.pair = &pair_;
    const auto core = cfg_.fx.core, shell = cfg_.fx.shell, halo = cfg_.fx.halo;
    if (mode_ == Mode::Laser && cfg_.profile == Config::Profile::Freeze) {
        cfg_.fx.core = {220,250,255};
        cfg_.fx.shell = cfg_.fx.halo = {75,190,255};
    } else if (mode_ == Mode::Laser && cfg_.profile == Config::Profile::Electric) {
        cfg_.fx.core = {235,245,255};
        cfg_.fx.shell = cfg_.fx.halo = {105,135,255};
    }
    render_.draw(cfg_,v);
    cfg_.fx.core = core;
    cfg_.fx.shell = shell;
    cfg_.fx.halo = halo;
}

void HeatVisionController::update(const FlightFrame& frame) {
    if (!enabled_) return;
    Input input{down(cfg_.fire),down(cfg_.select),down(cfg_.glow)};
    for (int i=0; i<3; ++i)
        if (down(cfg_.shortcuts[i])) input.digits |= 1 << i;
    const Input previous = last_;
    last_ = input; // Запоминаем и на паузе, чтобы удержание не стало новым нажатием.
    const auto ped = PLAYER::PLAYER_PED_ID();
    const char* reason = blocked(ped,frame);
    const bool allowed = !reason;
    const Hash model = allowed && ENTITY::IS_ENTITY_A_PED(ped) ? checkedModel(ped,"player  ") : 0;
    const bool changed = owner_ && (owner_ != ped || model != model_);
    if (!allowed || !model || changed) {
        // Во время Alt+Tab Windows может вернуть нулевое состояние клавиш.
        // Подтверждаем отпускание только после возврата управления.
        hits_.thaw();
        if (input.fire || attacking(phase_)) {
            hits_.stats.reason = reason ? reason : "model";
            if (attacking(phase_)) hits_.stats.reportAt = 0;
            hits_.stats.report(mode_,now_);
        }
        waitRelease_ = true;
        cancel();
        probes_.poll(now_,cfg_.age);
        if (changed && allowed) owner_ = 0;
        return;
    }
    // После первого прыжка режим недоступен. Разрешаем новое нажатие
    // ровно на втором пробеле, но не переносим удерживаемый огонь из прыжка.
    if (!input.fire || (frame.enteredHover && !previous.fire)) waitRelease_ = false;
    if (!owner_) {
        owner_ = ped;
        model_ = model;
        skeleton_.bind(ped,model,cfg_);
        glow_ = skeleton_.profile.glow;
    }
    const float dt = std::isfinite(frame.dt) ? std::clamp(frame.dt,0.f,.1f) : 0;
    now_ += dt;
    probes_.poll(now_,cfg_.age);
    hits_.stats.sample();
    hits_.update(cfg_,ped,dt);
    if (!cfg_.unlimited && !attacking(phase_)) {
        const double elapsed = std::clamp(now_-spent_-cfg_.energy.delay,0.,double(dt));
        energy_ = std::min<double>(cfg_.energy.capacity,energy_+elapsed*cfg_.energy.regen);
    }
    if (input.digits) {
        block(ControlSelectWeapon);
        if (input.digits & 1) block(ControlSelectWeaponUnarmed);
        if (input.digits & 2) block(ControlSelectWeaponMelee);
        if (input.digits & 4) block(ControlSelectWeaponShotgun);
    }
    const int pressed = input.digits & ~previous.digits;
    if (pressed) {
        const Mode selected = (pressed & 1) ? Mode::Laser : (pressed & 2) ? Mode::Slice : Mode::Blast;
        if (selected != mode_ || phase_ == Phase::Selecting) {
            cancel();
            waitRelease_ = input.fire && previous.fire;
        }
        mode_ = preview_ = selected;
        labelUntil_ = now_ + .85;
    }
    if (input.fire) {
        capture(cfg_.fire);
        // Лазер работает и с оружием в руках. Исключаем обычный выстрел GTA.
        block(ControlAttack);
        block(ControlAttack2);
    }
    if (input.glow) capture(cfg_.glow);
    if (input.menu) capture(cfg_.select);
    if (!pressed && input.menu && !previous.menu) {
        cancel();
        preview_ = mode_;
        previousLeft_ = previousRight_ = false;
        phase_ = Phase::Selecting;
    }
    if (phase_ == Phase::Selecting) {
        if (input.menu) select();
        else {
            block(ControlSelectWeapon);
            mode_ = preview_;
            phase_ = Phase::Idle;
            labelUntil_ = now_+.85;
        }
        draw(false);
        return;
    }
    if (input.glow && !previous.glow) glow_ = !glow_;
    const bool start = input.fire && !previous.fire && !waitRelease_ && canStart();
    if (!start && phase_ == Phase::Idle && !glow_ && !cfg_.debug && now_ >= fadeUntil_) {
        if (cfg_.hud) draw(false);
        return;
    }
    auto fail = [&](const char* why) {
        hits_.stats.reason = why;
        hits_.stats.report(mode_,now_);
        cancel();
    };
    if (!cameraPose(camera_)) { fail("camera"); return; }
    if (!frame.active() && (start || attacking(phase_))) {
        const float heading = ENTITY::GET_ENTITY_HEADING(ped);
        const float goal = mode_ == Mode::Slice && !start ? locked_.yaw : camera_.yaw;
        const float delta = std::remainder(goal-heading,360.f);
        if (std::isfinite(delta) && std::abs(delta) > .05f)
            ENTITY::SET_ENTITY_HEADING(ped,heading+delta*(1-std::exp(-13.f*dt)));
    }
    if (!skeleton_.read(ped,face_)) { fail("head"); return; }
    speed_ = frame.active() ? frame.speed : ENTITY::GET_ENTITY_SPEED(ped);
    if (!std::isfinite(speed_)) speed_ = 0;
    // У зенита и надира горизонтальная компонента стремится к нулю.
    // Ограничиваем боковую стрельбу только при достаточной проекции на XY.
    const float plane = std::hypot(camera_.forward.x,camera_.forward.y);
    const float threshold = frame.fast() ? -.045f : mix(-.045f,.25f,clamp01(plane));
    facing_ = face_.forward.dot(camera_.forward) >= threshold;
    // Короткое задание взгляда без сброса основного клипа. Не выкручиваем
    // шею при взгляде назад, а в быстром полёте оставляем позу YCD.
    if ((start || attacking(phase_)) && !frame.fast() &&
        now_ >= lookAt_ && face_.forward.dot(camera_.forward) > .25f) {
        const Camera& view = mode_ == Mode::Slice && !start ? locked_ : camera_;
        // На малой дистанции цель смещена относительно оси камеры.
        // Ведём взгляд на подтверждённое попадание, пока оно актуально.
        Vec3 point = view.origin + view.forward*18.f;
        if (!start && mode_ != Mode::Slice && fresh(aim_) && aim_.a.hit &&
            (aim_.a.point-face_.center()).length() > .5f)
            point = aim_.a.point;
        if (face_.forward.dot(unit(point-face_.center())) > .25f) {
            // В обёртке 2016 года duration ошибочно объявлена как float.
            invoke<Void>(0x6FA46612594F7973ULL,ped,point.x,point.y,point.z,180,2,3);
            lookAt_ = now_+.05;
        }
    }
    if (start) begin();
    if (phase_ != Phase::Idle) advance(input.fire,dt);
    if (attacking(phase_)) hits_.stats.report(mode_,now_);
    draw(true);
}
} // namespace superman::heat
