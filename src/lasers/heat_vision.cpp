#include "lasers/heat_vision.h"

#include <utility>
#include "enums.h"
#include "lasers/heat_natives.h"

namespace superman::heat {
namespace {
bool down(int key) { return key && (GetAsyncKeyState(key) & 0x8000) != 0; }
bool fireDown(int key) {
    // Читаем очередь даже при активном GetAsyncKeyState, чтобы один тап
    // экранной клавиатуры не превратился в два выстрела.
    const bool message = key == 'R' && FlightController::sampleR();
    return message || down(key);
}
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
    waitRelease_ = fireDown(cfg_.fire);
    if (cfg_.scale > 0) {
        WEAPON::REQUEST_WEAPON_ASSET(kCarbine,31,FALSE);
        WEAPON::REQUEST_WEAPON_ASSET(kSniper,31,FALSE);
    }
    render_.initialize(cfg_,sharedCore);
}

void HeatVisionController::shutdown() noexcept {
    if (!enabled_) return;
    cancel();
    hits_.thaw(0,true);
    hits_.split.clear();
    if (cfg_.scale > 0) {
        WEAPON::REMOVE_WEAPON_ASSET(kCarbine);
        WEAPON::REMOVE_WEAPON_ASSET(kSniper);
    }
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
    q_ = 0;
    fadeUntil_ = labelUntil_ = waveUntil_ = 0;
    sampled_ = false;
    // readyAt_ сохраняется и при открытии меню, и при потере фокуса.
}

bool HeatVisionController::available(Ped ped, const FlightFrame& frame) const {
    DWORD process = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &process);
    if (process != GetCurrentProcessId() || frame.landingRequested || frame.state == FlightState::Landing ||
        frame.state == FlightState::Takeoff || (frame.state == FlightState::Boost && !cfg_.boost) ||
        (frame.state == FlightState::Superboost && !cfg_.superboost) ||
        !ped || !ENTITY::DOES_ENTITY_EXIST(ped) || UI::IS_PAUSE_MENU_ACTIVE() ||
        NETWORK::NETWORK_IS_GAME_IN_PROGRESS() || CUTSCENE::IS_CUTSCENE_ACTIVE() ||
        STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS() || !PLAYER::IS_PLAYER_CONTROL_ON(PLAYER::PLAYER_ID()) ||
        ENTITY::IS_ENTITY_DEAD(ped) || PED::IS_PED_DEAD_OR_DYING(ped,TRUE) ||
        PED::IS_PED_IN_ANY_VEHICLE(ped,TRUE) || PED::IS_PED_GETTING_INTO_A_VEHICLE(ped) ||
        PED::IS_PED_SWIMMING(ped)) return false;
    if (frame.active()) return frame.player == ped;
    // R может уже запустить штатную перезарядку или атаку ближнего боя.
    // Проверки машины и плавания выше общие для пешего режима и полёта.
    return !PED::IS_PED_RAGDOLL(ped) && !PED::IS_PED_CLIMBING(ped);
}

bool HeatVisionController::canStart() const {
    if (!cfg_.fire || now_+eps < readyAt_) return false;
    if (cfg_.unlimited) return true;
    const auto& e = cfg_.energy;
    if (sustained(mode_)) return e.drain == 0 || energy_ > eps;
    return energy_+eps >= (mode_ == Mode::Slice ? e.slice : e.minimum);
}
float HeatVisionController::limit() const {
    const auto& e = cfg_.energy;
    if (cfg_.unlimited || e.minimum == e.maximum) return 1;
    return clamp01(static_cast<float>((energy_-e.minimum)/(e.maximum-e.minimum)));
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
    preview_ = static_cast<Mode>((static_cast<int>(preview_)+5+step)%5);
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
    r.direction = sustained(mode_) ? camera_.forward : locked_.forward;
    r.speed = speed_;
    return r;
}
void HeatVisionController::aim(const Camera& cam, float range) {
    auto r = tag(Stage::Camera);
    r.a.start = cam.origin;
    r.a.end = cam.origin+cam.forward*range;
    probes_.send(r);
}
void HeatVisionController::trace(const Face& face, Vec3 point, float range) {
    auto r = tag(Stage::Pair);
    r.intended = aim_.a.target;
    r.origin = face.center();
    if ((point-r.origin).dot(r.direction) <= 0) return;
    // На кузове сохраняем часть межглазного расстояния до самой цели.
    // Обе трассы проверяют укрытия независимо. Урон начисляется одной цели.
    // Камерная трасса хранит только ID. Тип берём из уже проверенной пары.
    const auto* previous = pair_.primary();
    const bool separate = sustained(mode_) && previous &&
        previous->target.type == 2 && previous->target.id == r.intended.id;
    const auto path = [&](Vec3 eye) {
        const Vec3 offset = separate ? (eye-r.origin)*.7f : Vec3{};
        const auto delta = (point-eye)+offset;
        const float distance = mode_ == Mode::Slice ? range : std::min(range,delta.length()+.35f);
        return Ray{0,eye,eye+unit(delta,r.direction)*distance};
    };
    r.a = path(face.left);
    r.b = path(face.right);
    probes_.send(r);
}
bool HeatVisionController::same(const Request& r) const {
    return r.serial && !r.failed && r.owner == owner_ && r.model == model_ &&
        r.attack == attack_ && r.mode == mode_;
}
bool HeatVisionController::fresh(const Request& r) const {
    if (!same(r) || now_-r.sent > cfg_.age+eps) return false;
    if (mode_ == Mode::Blast) return now_-fired_ <= cfg_.age+eps;
    const auto age = static_cast<float>(now_-r.sent);
    const float tolerance = .65f + (std::max(speed_,r.speed)*1.6f+6)*age;
    if ((face_.center()-r.origin).length() > tolerance) return false;
    if (sustained(mode_) && (!facing_ || camera_.forward.dot(r.direction) < .96f)) return false;
    const auto* hit = r.primary();
    const Vec3 target = hit ? hit->point : r.a.point;
    return (target-face_.center()).dot(r.direction) > -.005f;
}

void HeatVisionController::begin() {
    cancel();
    ++attack_;
    began_ = now_;
    locked_ = camera_;
    render_.play(cfg_,Cue::Start,owner_);
    if (mode_ == Mode::Blast) {
        fireBlast();
    } else {
        phase_ = Phase::Warmup;
        if (mode_ == Mode::Slice) {
            sign_ = nextSign_;
            if (cfg_.slice.alternate) nextSign_ = -sign_;
            spend(cfg_.energy.slice);
            readyAt_ = now_+cfg_.slice.warmup+cfg_.slice.duration+cfg_.slice.recovery;
            aim(locked_,cfg_.slice.range);
        }
    }
}
void HeatVisionController::fireBlast() {
    const auto& b = cfg_.blast;
    q_ = limit();
    spend(mix(cfg_.energy.minimum,cfg_.energy.maximum,q_));
    fired_ = now_;
    locked_ = camera_;
    release_ = face_;
    phase_ = Phase::Burst;
    readyAt_ = now_+b.burst+b.recovery;
    render_.play(cfg_,Cue::Blast,owner_);
    aim(locked_,b.range);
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
    const float desired = sweepOffset(elapsed,half,sign_,s);
    int available = s.samples;
    if (!sampled_) {
        sampled_ = true;
        offset_ = -sign_*half;
        trace(face_,point+axis*offset_,s.range);
        --available;
    }
    const int n = std::min(available,static_cast<int>(std::ceil(std::abs(desired-offset_)/s.step)));
    for (int i = 1; i <= n; ++i) {
        const float x = mix(offset_,desired,float(i)/float(n));
        trace(face_,point+axis*x,s.range);
    }
    if (n) offset_ = desired;
}

void HeatVisionController::results() {
    Request r;
    // У Blast уже подтверждённый снимок живёт до конца вспышки.
    // Это не продлевает срок приёма новых ответов и не повторяет урон.
    if (pair_.serial && mode_ != Mode::Blast && !fresh(pair_)) {
        pair_ = {};
        hits_.loseContact();
    }
    while (probes_.pop(Stage::Camera,r)) {
        if (!fresh(r)) {
            aim_ = {};
            if (sustained(mode_)) { hits_.loseContact(); pair_ = {}; }
            continue;
        }
        aim_ = r;
        if (mode_ == Mode::Blast) trace(release_,r.a.point,cfg_.blast.range);
    }
    while (probes_.pop(Stage::Pair,r)) {
        if (!fresh(r)) {
            hits_.loseContact();
            pair_ = {};
            continue;
        }
        if (sustained(mode_) && phase_ != Phase::Firing) continue;
        pair_ = r;
        const auto* hit = r.primary();
        if (!hit) { hits_.loseContact(); continue; }
        render_.impact(cfg_,mode_,*hit,now_);
        if (sustained(mode_)) hits_.continuous(cfg_,*hit,owner_,std::max(r.sent,began_+cfg_.laser.warmup),mode_);
        else if (mode_ == Mode::Slice) hits_.slice(cfg_,*hit,owner_);
        else {
            hits_.blast(cfg_,*hit,owner_,q_);
            waveUntil_ = now_+cfg_.age;
        }
    }
    while (probes_.pop(Stage::Wave,r))
        if (same(r) && now_ <= waveUntil_+eps) hits_.resolve(cfg_,r);
    if (mode_ == Mode::Blast && now_ < waveUntil_) hits_.wave(cfg_,tag(Stage::Wave),probes_);
}

void HeatVisionController::advance(bool held, float dt) {
    const double elapsed = now_-began_;
    if (phase_ == Phase::Recovery && now_+eps >= readyAt_) {
        cancel();
        labelUntil_ = now_+.45;
        return;
    }
    if (sustained(mode_)) {
        const auto& l = cfg_.laser;
        if (!held) {
            cancel();
            fadeUntil_ = now_+l.fade;
            return;
        }
        if (elapsed+eps >= l.warmup) {
            if (phase_ == Phase::Warmup) render_.play(cfg_,Cue::Laser,owner_);
            phase_ = Phase::Firing;
            spend(std::clamp(elapsed-l.warmup,0.,double(dt))*cfg_.energy.drain);
            if (!canStart()) { cancel(); return; }
        }
        results();
        if (facing_) {
            if (fresh(aim_)) trace(face_,aim_.a.point,l.range);
            aim(camera_,l.range);
        }
    } else if (mode_ == Mode::Slice) {
        results();
        if (phase_ == Phase::Recovery || elapsed+eps < cfg_.slice.warmup) return;
        if (phase_ == Phase::Warmup) render_.play(cfg_,Cue::Slice,owner_);
        phase_ = Phase::Sweeping;
        sweep();
        if (phase_ == Phase::Sweeping && elapsed+eps >= cfg_.slice.warmup+cfg_.slice.duration)
            phase_ = Phase::Recovery;
    } else {
        results();
        if (phase_ == Phase::Burst && (!held || now_-fired_+eps >= std::max(.12f,cfg_.blast.burst))) {
            if (held && (cfg_.unlimited || energy_+eps >= cfg_.energy.minimum)) {
                // На каждом импульсе заново берём прицел. Прошлая волна
                // не может повредить цели следующего импульса.
                probes_.cancel();
                hits_.reset();
                ++attack_;
                waveUntil_ = 0;
                fireBlast();
            } else {
                // Быстрый тап успевает завершить уже отправленные проверки.
                phase_ = Phase::Recovery;
                readyAt_ = now_+std::max(cfg_.age,cfg_.blast.recovery);
            }
        }
    }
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
    if (attacking(phase_)) v.glow = phase_ == Phase::Burst ? 2.6f : 1;
    else if (now_ < fadeUntil_) v.glow = mix(v.glow,1,clamp01(static_cast<float>((fadeUntil_-now_)/cfg_.laser.fade)));
    // После короткого тапа трассировка может завершиться уже в Recovery.
    const bool tap = mode_ == Mode::Blast && phase_ == Phase::Recovery &&
        now_-began_ < std::min(.15f,cfg_.blast.burst);
    if (pair_.serial && (tap || phase_ == Phase::Firing || phase_ == Phase::Sweeping || phase_ == Phase::Burst))
        v.pair = &pair_;
    render_.draw(cfg_,v);
}

void HeatVisionController::update(const FlightFrame& frame) {
    if (!enabled_) return;
    Input input{fireDown(cfg_.fire),down(cfg_.select),down(cfg_.glow)};
    for (int i=0; i<5; ++i)
        if (down(cfg_.shortcuts[i])) input.digits |= 1 << i;
    const Input previous = last_;
    last_ = input; // Запоминаем и на паузе, чтобы удержание не стало новым нажатием.
    const auto ped = PLAYER::PLAYER_PED_ID();
    const bool allowed = available(ped,frame);
    const Hash model = allowed && ENTITY::IS_ENTITY_A_PED(ped) ? checkedModel(ped,"player  ") : 0;
    const bool changed = owner_ && (owner_ != ped || model != model_);
    if (!allowed || !model || changed) {
        hits_.thaw(0,true);
        hits_.split.clear();
        // Во время Alt+Tab Windows может вернуть нулевое состояние клавиш.
        // Подтверждаем отпускание только после возврата управления.
        waitRelease_ = true;
        cancel();
        probes_.poll(now_,cfg_.age);
        if (changed && allowed) owner_ = 0;
        return;
    }
    // После блокировки удержание R не запускает повторную атаку.
    if (!input.fire || (frame.enteredHover && !previous.fire)) waitRelease_ = false;
    if (!owner_) {
        owner_ = ped;
        model_ = model;
        skeleton_.bind(ped,model,cfg_);
        glow_ = skeleton_.profile.glow;
    }
    const float dt = std::isfinite(frame.dt) ? std::clamp(frame.dt,0.f,.1f) : 0;
    hits_.thaw(dt);
    hits_.split.update(cfg_,ped,dt);
    now_ += dt;
    probes_.poll(now_,cfg_.age);
    if (!cfg_.unlimited && !attacking(phase_)) {
        const double elapsed = std::clamp(now_-spent_-cfg_.energy.delay,0.,double(dt));
        energy_ = std::min<double>(cfg_.energy.capacity,energy_+elapsed*cfg_.energy.regen);
    }
    if (input.digits) {
        block(ControlSelectWeapon);
        if (input.digits & 1) block(ControlSelectWeaponUnarmed);
        if (input.digits & 2) block(ControlSelectWeaponMelee);
        if (input.digits & 4) block(ControlSelectWeaponShotgun);
        if (input.digits & 8) block(ControlSelectWeaponSmg);
        if (input.digits & 16) block(ControlSelectWeaponAutoRifle);
    }
    const int pressed = input.digits & ~previous.digits;
    if (pressed) {
        const Mode selected = (pressed & 1) ? Mode::Laser : (pressed & 2) ? Mode::Slice :
            (pressed & 4) ? Mode::Blast : (pressed & 8) ? Mode::Freeze : Mode::Electric;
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
    if (!cameraPose(camera_)) { cancel(); return; }
    if (!frame.active() && (start || attacking(phase_))) {
        const float heading = ENTITY::GET_ENTITY_HEADING(ped);
        const float goal = mode_ == Mode::Slice && !start ? locked_.yaw : camera_.yaw;
        const float delta = std::remainder(goal-heading,360.f);
        if (std::isfinite(delta) && std::abs(delta) > .05f)
            ENTITY::SET_ENTITY_HEADING(ped,start ? goal : heading+delta*(1-std::exp(-13.f*dt)));
    }
    if (!skeleton_.read(ped,face_)) { cancel(); return; }
    speed_ = frame.active() ? frame.speed : ENTITY::GET_ENTITY_SPEED(ped);
    if (!std::isfinite(speed_)) speed_ = 0;
    // У зенита и надира горизонтальная компонента стремится к нулю.
    // Ограничиваем боковую стрельбу только при достаточной проекции на XY.
    const float plane = std::hypot(camera_.forward.x,camera_.forward.y);
    const float threshold = frame.fast() ? -.045f : mix(-.045f,.25f,clamp01(plane));
    facing_ = !frame.active() || face_.forward.dot(camera_.forward) >= threshold;
    // Короткое задание взгляда без сброса основного клипа. Не выкручиваем
    // шею при взгляде назад, а в быстром полёте оставляем позу YCD.
    if ((start || attacking(phase_)) && !frame.fast() &&
        now_ >= lookAt_ && face_.forward.dot(camera_.forward) > .25f) {
        const Camera& view = mode_ == Mode::Slice && !start ? locked_ : camera_;
        // На малой дистанции цель смещена относительно оси камеры.
        // Ведём взгляд на подтверждённое попадание, пока оно актуально.
        Vec3 point = view.origin + view.forward*18.f;
        if (!start && sustained(mode_) && fresh(aim_) && aim_.a.hit &&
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
    if (mode_ == Mode::Blast && pair_.serial &&
        ((pair_.a.point-face_.center()).dot(locked_.forward) < 0 ||
         (pair_.b.point-face_.center()).dot(locked_.forward) < 0)) pair_ = {};
    draw(true);
}
} // namespace superman::heat
