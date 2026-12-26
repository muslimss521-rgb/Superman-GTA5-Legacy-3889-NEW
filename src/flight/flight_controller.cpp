#include "flight/flight_controller.h"

#include <Windows.h>
#include <cctype>
#include <cmath>
#include <cstring>
#include <string>

#include "natives.h"

namespace superman {
namespace {
// Cinematic Justice League-inspired target speeds, converted from km/h to GTA velocity units (m/s).
// Hover: 36 km/h, Boost: 360 km/h, Superboost: 1,200 km/h.
constexpr float kHoverSpeed = 10.0f;
constexpr float kBoostSpeed = 100.0f;
constexpr float kSuperboostSpeed = 333.3333f;
constexpr float kCollisionClearance = 1.85f;
constexpr float kMaxMovementDeltaSeconds = 0.05f;
constexpr float kLandingTouchHeight = 0.65f;
constexpr float kMinimumLandingSpeed = 8.0f;
constexpr float kAccelerationPerFrame = 0.06f;
constexpr float kHoverDragPerFrame = 0.12f;
constexpr float kSpeedEpsilon = 0.15f;
constexpr std::uint64_t kDoubleTapWindowMs = 800;

constexpr float kDegreesToRadians = 0.017453292519943295769f;

struct FlightConfig {
    bool enabled = true;
    int toggleKey = 'H';
    int forwardKey = 'W';
    int backwardKey = 'S';
    int leftKey = 'A';
    int rightKey = 'D';
    int boostKey = VK_SHIFT;
    bool superboostDoubleTap = true;
    bool loaded = false;
};

FlightConfig& getConfig() noexcept {
    static FlightConfig cfg{};
    return cfg;
}

int parseVirtualKey(const char* value, int fallback) noexcept {
    if (!value || value[0] == '\0') return fallback;

    std::string s(value);
    for (char& ch : s) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }

    if (s.size() == 1) {
        const unsigned char c = static_cast<unsigned char>(s[0]);
        if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
            return static_cast<int>(c);
        }
    }

    if (s == "SHIFT" || s == "LSHIFT") return VK_SHIFT;
    if (s == "RSHIFT") return VK_RSHIFT;
    if (s == "CTRL" || s == "CONTROL" || s == "LCTRL") return VK_CONTROL;
    if (s == "ALT" || s == "LMENU") return VK_MENU;
    if (s == "SPACE") return VK_SPACE;
    if (s == "TAB") return VK_TAB;
    if (s == "CAPS" || s == "CAPSLOCK") return VK_CAPITAL;
    if (s == "UP") return VK_UP;
    if (s == "DOWN") return VK_DOWN;
    if (s == "LEFT") return VK_LEFT;
    if (s == "RIGHT") return VK_RIGHT;

    if (s.size() >= 2 && s[0] == 'F') {
        const int fNum = std::atoi(s.c_str() + 1);
        if (fNum >= 1 && fNum <= 24) {
            return VK_F1 + (fNum - 1);
        }
    }

    return fallback;
}

void ensureConfigLoaded() noexcept {
    FlightConfig& cfg = getConfig();
    if (cfg.loaded) return;
    cfg.loaded = true;

    char modulePath[MAX_PATH]{};
    HMODULE selfModule = nullptr;
    if (GetModuleHandleExA(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCSTR>(&ensureConfigLoaded),
            &selfModule) &&
        GetModuleFileNameA(selfModule, modulePath, MAX_PATH) > 0) {
        char* lastSlash = std::strrchr(modulePath, '\\');
        if (!lastSlash) lastSlash = std::strrchr(modulePath, '/');
        if (lastSlash) {
            *(lastSlash + 1) = '\0';
        }
    }

    std::string iniPath = std::string(modulePath) + "Superman.ini";
    if (GetFileAttributesA(iniPath.c_str()) == INVALID_FILE_ATTRIBUTES) {
        iniPath = ".\\Superman.ini";
    }

    char buf[64]{};
    GetPrivateProfileStringA("Flight", "Enabled", "true", buf, sizeof(buf), iniPath.c_str());
    cfg.enabled = (_stricmp(buf, "true") == 0 || std::strcmp(buf, "1") == 0);

    GetPrivateProfileStringA("Flight", "ToggleKey", "H", buf, sizeof(buf), iniPath.c_str());
    cfg.toggleKey = parseVirtualKey(buf, 'H');

    GetPrivateProfileStringA("Flight", "ForwardKey", "W", buf, sizeof(buf), iniPath.c_str());
    cfg.forwardKey = parseVirtualKey(buf, 'W');

    GetPrivateProfileStringA("Flight", "BackwardKey", "S", buf, sizeof(buf), iniPath.c_str());
    cfg.backwardKey = parseVirtualKey(buf, 'S');

    GetPrivateProfileStringA("Flight", "LeftKey", "A", buf, sizeof(buf), iniPath.c_str());
    cfg.leftKey = parseVirtualKey(buf, 'A');

    GetPrivateProfileStringA("Flight", "RightKey", "D", buf, sizeof(buf), iniPath.c_str());
    cfg.rightKey = parseVirtualKey(buf, 'D');

    GetPrivateProfileStringA("Flight", "BoostKey", "SHIFT", buf, sizeof(buf), iniPath.c_str());
    cfg.boostKey = parseVirtualKey(buf, VK_SHIFT);

    GetPrivateProfileStringA("Flight", "SuperboostDoubleTap", "true", buf, sizeof(buf), iniPath.c_str());
    cfg.superboostDoubleTap = (_stricmp(buf, "true") == 0 || std::strcmp(buf, "1") == 0);
}

bool keyDown(int key) noexcept {
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

int startPlayerSweep(
    const Vector3& from,
    const Vector3& to,
    Entity ignoredEntity,
    float bodyHeightOffset
) noexcept {
    constexpr std::uint64_t kStartShapeTestCapsule = 0x28579D1B8F8AAC80;
    return invoke<int>(
        kStartShapeTestCapsule,
        from.x, from.y, from.z + bodyHeightOffset,
        to.x, to.y, to.z + bodyHeightOffset,
        0.65f, 511, ignoredEntity, 7
    );
}

void suppressConflictingGameControls() {
    CONTROLS::DISABLE_CONTROL_ACTION(0, 144, true); // INPUT_PARACHUTE_DEPLOY
    CONTROLS::DISABLE_CONTROL_ACTION(0, 145, true); // INPUT_PARACHUTE_DETACH

    CONTROLS::DISABLE_CONTROL_ACTION(0, 21, true);  // INPUT_SPRINT (Shift)
    CONTROLS::DISABLE_CONTROL_ACTION(0, 22, true);  // INPUT_JUMP (Space)
    CONTROLS::DISABLE_CONTROL_ACTION(0, 36, true);  // INPUT_DUCK (Ctrl)
    CONTROLS::DISABLE_CONTROL_ACTION(0, 44, true);  // INPUT_COVER (Q)
    CONTROLS::DISABLE_CONTROL_ACTION(0, 140, true); // INPUT_MELEE_ATTACK_LIGHT
    CONTROLS::DISABLE_CONTROL_ACTION(0, 141, true); // INPUT_MELEE_ATTACK_HEAVY
    CONTROLS::DISABLE_CONTROL_ACTION(0, 142, true); // INPUT_MELEE_ATTACK_ALTERNATE
}
} // namespace
void FlightController::enable() {
    ensureConfigLoaded();
    const FlightConfig& cfg = getConfig();
    if (!cfg.enabled) {
        return;
    }

    const Ped player = PLAYER::PLAYER_PED_ID();
    if (player == 0 || !ENTITY::DOES_ENTITY_EXIST(player)) {
        return;
    }

    AI::CLEAR_PED_TASKS_IMMEDIATELY(player);

    active_ = true;
    state_ = FlightState::Hover;
    superboostWasAirborne_ = false;
    superboostUntilShiftRelease_ = false;
    previousShiftDown_ = keyDown(cfg.boostKey);
    lastShiftTapMs_ = 0;
    for (int& test : pendingSuperboostShapeTests_) test = 0;
    pendingSuperboostCollisionFound_ = false;
    pendingSuperboostSafeDistance_ = 0.0f;
    currentSpeed_ = 0.0f;

    constexpr Hash kParachuteWeaponHash = 0xFBAB5776;
    WEAPON::REMOVE_WEAPON_FROM_PED(player, kParachuteWeaponHash);
    wasParachuteFreeFall_ = false;
    wasFreeFalling_ = false;

    PED::SET_PED_CAN_RAGDOLL(player, false);
    PED::SET_PED_CONFIG_FLAG(player, 362, false);
    PED::SET_PED_CONFIG_FLAG(player, 363, false);

    ENTITY::SET_ENTITY_VELOCITY(player, 0.0f, 0.0f, 0.0f);
    ENTITY::SET_ENTITY_HAS_GRAVITY(player, false);
}

void FlightController::disable() {
    const Ped player = PLAYER::PLAYER_PED_ID();
    if (player != 0 && ENTITY::DOES_ENTITY_EXIST(player)) {
        ENTITY::SET_ENTITY_VELOCITY(player, 0.0f, 0.0f, 0.0f);
        ENTITY::SET_ENTITY_HAS_GRAVITY(player, true);
        PED::SET_PED_CAN_RAGDOLL(player, true);
        PED::SET_PED_CONFIG_FLAG(player, 362, false);
        PED::SET_PED_CONFIG_FLAG(player, 363, false);
    }

    active_ = false;
    state_ = FlightState::Grounded;
    superboostUntilShiftRelease_ = false;
    superboostWasAirborne_ = false;
    previousShiftDown_ = false;
    lastShiftTapMs_ = 0;
    currentSpeed_ = 0.0f;
    for (int& test : pendingSuperboostShapeTests_) test = 0;
    wasParachuteFreeFall_ = false;
    wasFreeFalling_ = false;
}

void FlightController::shutdown() noexcept {
    active_ = false;
    state_ = FlightState::Grounded;
    superboostWasAirborne_ = false;
    for (int& test : pendingSuperboostShapeTests_) test = 0;
    wasParachuteFreeFall_ = false;
    wasFreeFalling_ = false;
}

void FlightController::update(float deltaSeconds) {
    ensureConfigLoaded();
    const FlightConfig& cfg = getConfig();

    const bool toggleDown = keyDown(cfg.toggleKey);
    if (toggleDown && !previousToggleKeyDown_) {
        if (active_) {
            disable();
        } else {
            enable();
        }
    }
    previousToggleKeyDown_ = toggleDown;

    if (!active_) {
        if (state_ == FlightState::Landing) {
            state_ = FlightState::Grounded;
        }
        return;
    }

    const Ped player = PLAYER::PLAYER_PED_ID();
    if (player == 0 || !ENTITY::DOES_ENTITY_EXIST(player)) {
        active_ = false;
        state_ = FlightState::Grounded;
        superboostWasAirborne_ = false;
        currentSpeed_ = 0.0f;
        return;
    }

    suppressConflictingGameControls();

    constexpr Hash kParachuteWeaponHash = 0xFBAB5776;
    if (WEAPON::HAS_PED_GOT_WEAPON(player, kParachuteWeaponHash, FALSE)) {
        WEAPON::REMOVE_WEAPON_FROM_PED(player, kParachuteWeaponHash);
        PED::SET_PED_COMPONENT_VARIATION(player, 5, 0, 0, 0);
    }

    PED::SET_PED_CAN_RAGDOLL(player, false);
    PED::SET_PED_CONFIG_FLAG(player, 362, false);
    PED::SET_PED_CONFIG_FLAG(player, 363, false);
    PED::SET_PED_RESET_FLAG(player, 217, true);

    const int parachuteState = PED::GET_PED_PARACHUTE_STATE(player);
    const bool parachuteTaskActive =
        (parachuteState >= 1 && parachuteState <= 3) ||
        PED::IS_PED_IN_PARACHUTE_FREE_FALL(player);

    if (parachuteTaskActive && !wasParachuteFreeFall_) {
        AI::CLEAR_PED_TASKS_IMMEDIATELY(player);
    }
    wasParachuteFreeFall_ = parachuteTaskActive;

    const bool ordinaryFreeFall = PED::IS_PED_FALLING(player);
    if (ordinaryFreeFall && !wasFreeFalling_) {
        AI::CLEAR_PED_TASKS_IMMEDIATELY(player);
    }
    wasFreeFalling_ = ordinaryFreeFall;

    ENTITY::SET_ENTITY_HAS_GRAVITY(player, false);

    const bool shiftDown = keyDown(cfg.boostKey);
    const bool forwardPressedNow = keyDown(cfg.forwardKey);

    if (shiftDown && !previousShiftDown_) {
        const std::uint64_t now = GetTickCount64();
        if (!cfg.superboostDoubleTap) {
            superboostUntilShiftRelease_ = true;
        } else if (lastShiftTapMs_ != 0 && (now - lastShiftTapMs_) <= kDoubleTapWindowMs) {
            superboostUntilShiftRelease_ = true;
        }
        lastShiftTapMs_ = now;
    }

    // Exit flight completely as soon as Shift or W is released after entering Superboost.
    if (state_ == FlightState::Superboost && (!shiftDown || !forwardPressedNow)) {
        disable();
        return;
    }

    if (!shiftDown) {
        superboostUntilShiftRelease_ = false;
    }
    previousShiftDown_ = shiftDown;

    if (state_ == FlightState::Superboost &&
        (ENTITY::IS_ENTITY_IN_AIR(player) ||
         ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(player) > 1.5f)) {
        superboostWasAirborne_ = true;
    }

    const float heightBeforeMovement = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(player);
    const float effectiveSpeedBefore = (currentSpeed_ > ENTITY::GET_ENTITY_SPEED(player))
        ? currentSpeed_ : ENTITY::GET_ENTITY_SPEED(player);

    if (superboostWasAirborne_ &&
        !ENTITY::IS_ENTITY_IN_AIR(player) &&
        heightBeforeMovement <= kLandingTouchHeight &&
        effectiveSpeedBefore >= kMinimumLandingSpeed) {
        state_ = FlightState::Landing;
        active_ = false;
        superboostUntilShiftRelease_ = false;
        superboostWasAirborne_ = false;
        currentSpeed_ = 0.0f;
        ENTITY::SET_ENTITY_VELOCITY(player, 0.0f, 0.0f, 0.0f);
        ENTITY::SET_ENTITY_HAS_GRAVITY(player, true);
        return;
    }
    const float forwardInput =
        (keyDown(cfg.forwardKey) ? 1.0f : 0.0f) - (keyDown(cfg.backwardKey) ? 1.0f : 0.0f);
    const float lateralInput =
        (keyDown(cfg.rightKey) ? 1.0f : 0.0f) - (keyDown(cfg.leftKey) ? 1.0f : 0.0f);

    const bool hasMovementInput = (forwardInput != 0.0f || lateralInput != 0.0f);

    if (!hasMovementInput) {
        superboostUntilShiftRelease_ = false;
        for (int& test : pendingSuperboostShapeTests_) test = 0;
        const float dt = (deltaSeconds > 0.0f)
            ? (deltaSeconds < kMaxMovementDeltaSeconds ? deltaSeconds : kMaxMovementDeltaSeconds)
            : 0.0f;
        const float drag = 1.0f - std::pow(1.0f - kHoverDragPerFrame, dt * 60.0f);
        currentSpeed_ += (0.0f - currentSpeed_) * drag;
        if (currentSpeed_ < kSpeedEpsilon) currentSpeed_ = 0.0f;
        ENTITY::SET_ENTITY_VELOCITY(player, 0.0f, 0.0f, 0.0f);
        state_ = FlightState::Hover;
        return;
    }

    const Vector3 cameraRotation = CAM::GET_GAMEPLAY_CAM_ROT(2);
    const float pitch = cameraRotation.x * kDegreesToRadians;
    const float yaw = cameraRotation.z * kDegreesToRadians;

    const float safePitch = (pitch < -1.553343f) ? -1.553343f
        : ((pitch > 1.553343f) ? 1.553343f : pitch);
    const float horizontalScale = std::cos(safePitch);

    const float forwardX = -std::sin(yaw) * horizontalScale;
    const float forwardY =  std::cos(yaw) * horizontalScale;
    const float forwardZ =  std::sin(safePitch);
    const float rightX = std::cos(yaw);
    const float rightY = std::sin(yaw);

    float directionX = forwardX * forwardInput + rightX * lateralInput;
    float directionY = forwardY * forwardInput + rightY * lateralInput;
    float directionZ = forwardZ * forwardInput;

    const float directionLength = std::sqrt(
        directionX * directionX + directionY * directionY + directionZ * directionZ);
    if (directionLength > 0.001f) {
        directionX /= directionLength;
        directionY /= directionLength;
        directionZ /= directionLength;
    }

    float speed = kHoverSpeed;
    state_ = FlightState::Hover;

    if (forwardInput > 0.0f && shiftDown && superboostUntilShiftRelease_) {
        speed = kSuperboostSpeed;
        state_ = FlightState::Superboost;
    } else if (forwardInput > 0.0f && shiftDown) {
        speed = kBoostSpeed;
        state_ = FlightState::Boost;
    }

    const float dtForAccel = (deltaSeconds > 0.0f)
        ? (deltaSeconds < kMaxMovementDeltaSeconds ? deltaSeconds : kMaxMovementDeltaSeconds)
        : 0.0f;
    const float accelBlend = 1.0f - std::pow(
        1.0f - kAccelerationPerFrame, dtForAccel * 60.0f);
    currentSpeed_ += (speed - currentSpeed_) * accelBlend;
    if (std::fabs(speed - currentSpeed_) < kSpeedEpsilon) currentSpeed_ = speed;
    speed = currentSpeed_;

    const float heading = std::atan2(-directionX, directionY) / kDegreesToRadians;
    ENTITY::SET_ENTITY_HEADING(player, heading);

    if (state_ == FlightState::Superboost) {
        ENTITY::SET_ENTITY_VELOCITY(
            player,
            directionX * 0.1f,
            directionY * 0.1f,
            directionZ * 0.1f
        );

        const float dt = (deltaSeconds > 0.0f)
            ? (deltaSeconds < kMaxMovementDeltaSeconds
                ? deltaSeconds : kMaxMovementDeltaSeconds)
            : 0.0f;
        const float distance = speed * dt;

        constexpr std::uint64_t kGetShapeTestResult = 0x3D87450E15D98694;
        constexpr float kSweepHeights[3] = {0.20f, 0.90f, 1.60f};
        bool sweepPending = false;
        bool sweepInvalid = false;
        bool allComplete = true;

        for (int i = 0; i < 3; ++i) {
            int& handle = pendingSuperboostShapeTests_[i];
            if (handle == 0) {
                allComplete = false;
                continue;
            }
            if (handle == -1) continue;

            BOOL didHit = FALSE;
            Vector3 hitPosition{};
            Vector3 surfaceNormal{};
            Entity hitEntity = 0;
            const int result = invoke<int>(
                kGetShapeTestResult,
                handle,
                &didHit,
                &hitPosition,
                &surfaceNormal,
                &hitEntity
            );

            if (result == 1) {
                allComplete = false;
                sweepPending = true;
                continue;
            }
            if (result == 0) {
                sweepInvalid = true;
                handle = 0;
                continue;
            }

            handle = -1;
            if (didHit != FALSE) {
                const float segmentX = pendingSuperboostTarget_.x - pendingSuperboostStart_.x;
                const float segmentY = pendingSuperboostTarget_.y - pendingSuperboostStart_.y;
                const float segmentZ = pendingSuperboostTarget_.z - pendingSuperboostStart_.z;
                const float segmentLength = std::sqrt(
                    segmentX * segmentX + segmentY * segmentY + segmentZ * segmentZ);
                if (segmentLength > 0.001f) {
                    const float hitX = hitPosition.x - pendingSuperboostStart_.x;
                    const float hitY = hitPosition.y - pendingSuperboostStart_.y;
                    const float hitZ = hitPosition.z - kSweepHeights[i] -
                                       pendingSuperboostStart_.z;
                    const float projected = (hitX * segmentX + hitY * segmentY +
                                             hitZ * segmentZ) / segmentLength;
                    const float safeDistance = (projected > kCollisionClearance)
                        ? projected - kCollisionClearance : 0.0f;
                    if (!pendingSuperboostCollisionFound_ ||
                        safeDistance < pendingSuperboostSafeDistance_) {
                        pendingSuperboostSafeDistance_ = safeDistance;
                    }
                    pendingSuperboostCollisionFound_ = true;
                }
            }
        }

        if (sweepInvalid) {
            for (int& test : pendingSuperboostShapeTests_) test = 0;
            pendingSuperboostCollisionFound_ = false;
            pendingSuperboostSafeDistance_ = 0.0f;
            return;
        }

        if (allComplete && !sweepPending) {
            if (pendingSuperboostCollisionFound_) {
                const float segmentX = pendingSuperboostTarget_.x - pendingSuperboostStart_.x;
                const float segmentY = pendingSuperboostTarget_.y - pendingSuperboostStart_.y;
                const float segmentZ = pendingSuperboostTarget_.z - pendingSuperboostStart_.z;
                const float segmentLength = std::sqrt(
                    segmentX * segmentX + segmentY * segmentY + segmentZ * segmentZ);
                if (segmentLength > 0.001f && pendingSuperboostSafeDistance_ > 0.05f) {
                    const float ratio = pendingSuperboostSafeDistance_ / segmentLength;
                    ENTITY::SET_ENTITY_COORDS_NO_OFFSET(
                        player,
                        pendingSuperboostStart_.x + segmentX * ratio,
                        pendingSuperboostStart_.y + segmentY * ratio,
                        pendingSuperboostStart_.z + segmentZ * ratio,
                        FALSE, FALSE, FALSE
                    );
                }

                for (int& test : pendingSuperboostShapeTests_) test = 0;
                pendingSuperboostCollisionFound_ = false;
                pendingSuperboostSafeDistance_ = 0.0f;
                currentSpeed_ = kHoverSpeed;
                superboostUntilShiftRelease_ = false;
                ENTITY::SET_ENTITY_VELOCITY(player, 0.0f, 0.0f, 0.0f);

                if (superboostWasAirborne_ &&
                    directionZ <= 0.05f &&
                    ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(player) <= 1.25f) {
                    state_ = FlightState::Landing;
                    active_ = false;
                    superboostWasAirborne_ = false;
                    currentSpeed_ = 0.0f;
                    ENTITY::SET_ENTITY_HAS_GRAVITY(player, true);
                } else {
                    state_ = FlightState::Hover;
                }
                return;
            }

            ENTITY::SET_ENTITY_COORDS_NO_OFFSET(
                player,
                pendingSuperboostTarget_.x,
                pendingSuperboostTarget_.y,
                pendingSuperboostTarget_.z,
                FALSE, FALSE, FALSE
            );
            for (int& test : pendingSuperboostShapeTests_) test = 0;
            pendingSuperboostCollisionFound_ = false;
            pendingSuperboostSafeDistance_ = 0.0f;
        }

        bool noSweepActive = true;
        for (int test : pendingSuperboostShapeTests_) {
            if (test != 0) noSweepActive = false;
        }
        if (noSweepActive && !sweepPending && distance > 0.0f) {
            const Vector3 current = ENTITY::GET_ENTITY_COORDS(player, TRUE);
            pendingSuperboostStart_ = current;
            pendingSuperboostTarget_.x = current.x + directionX * distance;
            pendingSuperboostTarget_.y = current.y + directionY * distance;
            pendingSuperboostTarget_.z = current.z + directionZ * distance;
            pendingSuperboostCollisionFound_ = false;
            pendingSuperboostSafeDistance_ = 0.0f;
            for (int i = 0; i < 3; ++i) {
                pendingSuperboostShapeTests_[i] = startPlayerSweep(
                    pendingSuperboostStart_,
                    pendingSuperboostTarget_,
                    player,
                    kSweepHeights[i]
                );
            }
        }
    } else {
        for (int& test : pendingSuperboostShapeTests_) test = 0;
        ENTITY::SET_ENTITY_VELOCITY(
            player,
            directionX * speed,
            directionY * speed,
            directionZ * speed
        );
    }

if (state_ == FlightState::Superboost &&
(ENTITY::IS_ENTITY_IN_AIR(player) ||
ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(player) > 1.5f)) {
superboostWasAirborne_ = true;
}
if (superboostWasAirborne_ &&
directionZ <= 0.05f &&
!ENTITY::IS_ENTITY_IN_AIR(player) &&
ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(player) <= kLandingTouchHeight &&
currentSpeed_ >= kMinimumLandingSpeed) {
state_ = FlightState::Landing;
active_ = false;
superboostUntilShiftRelease_ = false;
superboostWasAirborne_ = false;
currentSpeed_ = 0.0f;
ENTITY::SET_ENTITY_VELOCITY(player, 0.0f, 0.0f, 0.0f);
ENTITY::SET_ENTITY_HAS_GRAVITY(player, true);
}
}
} // namespace superman
