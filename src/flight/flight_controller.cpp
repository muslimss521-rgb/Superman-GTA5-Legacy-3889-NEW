#include "flight/flight_controller.h"

#include <Windows.h>
#include <cmath>

#include "natives.h"

namespace superman {
namespace {
constexpr int kFlightToggleKey = 'H';
constexpr int kMoveForwardControl = 32; // INPUT_MOVE_UP_ONLY
constexpr int kShiftKey = VK_SHIFT;

// Cinematic Justice League-inspired target speeds, converted from km/h to GTA velocity units (m/s).
// Hover: 36 km/h, Boost: 360 km/h, Superboost: 1,200 km/h.
constexpr float kHoverSpeed = 10.0f;
constexpr float kBoostSpeed = 100.0f;
constexpr float kSuperboostSpeed = 333.3333f;
constexpr float kLandingTouchHeight = 0.65f;
constexpr float kMinimumLandingSpeed = 8.0f;
constexpr std::uint64_t kDoubleTapWindowMs = 400;

constexpr float kDegreesToRadians = 0.017453292519943295769f;

bool keyDown(int key) noexcept {
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

} // namespace

void FlightController::enable() {
    const Ped player = PLAYER::PLAYER_PED_ID();
    if (player == 0 || !ENTITY::DOES_ENTITY_EXIST(player)) {
        return;
    }

    // Clear the previous GTA task stack once at takeoff. This removes any
    // residual free-fall/falling task before Runtime immediately starts Hover.
    // Do not call this from update(): repeated task clearing causes stutter.
    AI::CLEAR_PED_TASKS_IMMEDIATELY(player);

    active_ = true;
    state_ = FlightState::Hover;
    superboostWasAirborne_ = false;

    // Remove the parachute once when flight starts; never repeat this native every frame.
    char parachuteWeaponName[] = "GADGET_PARACHUTE";
    WEAPON::REMOVE_WEAPON_FROM_PED(player, GAMEPLAY::GET_HASH_KEY(parachuteWeaponName));
    wasParachuteFreeFall_ = false;
    wasFreeFalling_ = false;

    // Cancel momentum and gravity so H starts with a stable stationary hover.
    ENTITY::SET_ENTITY_VELOCITY(player, 0.0f, 0.0f, 0.0f);
    PED::SET_PED_CAN_RAGDOLL(player, false);
    PED::SET_PED_CONFIG_FLAG(player, 362, false); // HasReserveParachute
    PED::SET_PED_CONFIG_FLAG(player, 363, false); // UseReserveParachute
    ENTITY::SET_ENTITY_HAS_GRAVITY(player, false);
}

void FlightController::disable() {
    const Ped player = PLAYER::PLAYER_PED_ID();
    if (player != 0 && ENTITY::DOES_ENTITY_EXIST(player)) {
        ENTITY::SET_ENTITY_VELOCITY(player, 0.0f, 0.0f, 0.0f);
        ENTITY::SET_ENTITY_HAS_GRAVITY(player, true);
        PED::SET_PED_CAN_RAGDOLL(player, true);
        PED::SET_PED_CONFIG_FLAG(player, 362, true);
        PED::SET_PED_CONFIG_FLAG(player, 363, true);
    }

    active_ = false;
    state_ = FlightState::Grounded;
    superboostUntilShiftRelease_ = false;
    superboostWasAirborne_ = false;
    wasParachuteFreeFall_ = false;
    wasFreeFalling_ = false;
}

void FlightController::shutdown() noexcept {
    // Called during DLL detach; do not invoke game natives under the loader lock.
    active_ = false;
    state_ = FlightState::Grounded;
    superboostWasAirborne_ = false;
    wasParachuteFreeFall_ = false;
    wasFreeFalling_ = false;
}

void FlightController::update(float deltaSeconds) {
    (void)deltaSeconds;

    const bool toggleDown = keyDown(kFlightToggleKey);
    if (toggleDown && !previousToggleKeyDown_) {
        if (active_) {
            disable();
        } else {
            enable();
        }
    }
    previousToggleKeyDown_ = toggleDown;

    if (!active_) {
        return;
    }

    const Ped player = PLAYER::PLAYER_PED_ID();
    if (player == 0 || !ENTITY::DOES_ENTITY_EXIST(player)) {
        active_ = false;
        state_ = FlightState::Grounded;
        superboostWasAirborne_ = false;
        return;
    }

    // Suppress parachute controls every frame while custom flight is active.
    CONTROLS::DISABLE_CONTROL_ACTION(0, 144, true); // parachute deploy
    CONTROLS::DISABLE_CONTROL_ACTION(0, 145, true); // parachute detach

    // Keep RAGE from switching this custom flight into a ragdoll/parachute path.
    PED::SET_PED_CAN_RAGDOLL(player, false);
    PED::SET_PED_CONFIG_FLAG(player, 362, false); // HasReserveParachute
    PED::SET_PED_CONFIG_FLAG(player, 363, false); // UseReserveParachute

    // Reset flag 217 is Rockstar's DisableParachuting ped reset flag.
    // Reset flags are frame-scoped, so it must be asserted on every flight tick.
    // This blocks the engine parachute task at its source instead of only
    // removing the gadget or hiding its controls.
    PED::SET_PED_RESET_FLAG(player, 217, true);

    // Detect an already-running parachute task. State 0 means only that the
    // parachute pack is worn; states 1-3 represent deployment/open/fall states.
    // Clear tasks only on entry, never every frame, to avoid task-stack stutter.
    const int parachuteState = PED::GET_PED_PARACHUTE_STATE(player);
    const bool parachuteFreeFall =
        PED::IS_PED_IN_PARACHUTE_FREE_FALL(player);
    const bool parachuteTaskActive =
        (parachuteState >= 1 && parachuteState <= 3) || parachuteFreeFall;

    if (parachuteTaskActive && !wasParachuteFreeFall_) {
        AI::CLEAR_PED_TASKS_IMMEDIATELY(player);
    }
    wasParachuteFreeFall_ = parachuteTaskActive;

    // GTA can independently switch the player into its ordinary free-fall
    // task when the ped approaches the ground. Cancel that task only on its
    // rising edge; AnimationController reapplies the selected Superman loop
    // later in this same Runtime tick. This does not disable ground detection
    // or the custom Superboost touchdown logic.
    const bool ordinaryFreeFall = PED::IS_PED_FALLING(player);
    if (ordinaryFreeFall && !wasFreeFalling_) {
        AI::CLEAR_PED_TASKS_IMMEDIATELY(player);
    }
    wasFreeFalling_ = ordinaryFreeFall;

    // Keep custom flight independent from RAGE's falling animation state.
    ENTITY::SET_ENTITY_HAS_GRAVITY(player, false);

    // Reassert flight animation through AnimationController after this update.
    // Do not return here: movement input and velocity must still be processed.

    const bool shiftDown = keyDown(kShiftKey);
    if (shiftDown && !previousShiftDown_) {
        const std::uint64_t now = GetTickCount64();
        if (lastShiftTapMs_ != 0 && now - lastShiftTapMs_ <= kDoubleTapWindowMs) {
            superboostUntilShiftRelease_ = true;
        }
        lastShiftTapMs_ = now;
    }

    if (!shiftDown && previousShiftDown_) {
        superboostUntilShiftRelease_ = false;
    }
    previousShiftDown_ = shiftDown;

    // Remember that the double-shift superboost actually left the ground.
    if (state_ == FlightState::Superboost &&
        (ENTITY::IS_ENTITY_IN_AIR(player) ||
         ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(player) > 1.2f)) {
        superboostWasAirborne_ = true;
    }

    // Check touchdown before processing this frame's movement input. This
    // also catches a landing if W is released just before ground contact.
    const float heightBeforeMovement = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(player);
    const float speedBeforeMovement = ENTITY::GET_ENTITY_SPEED(player);
    if (superboostWasAirborne_ &&
        !ENTITY::IS_ENTITY_IN_AIR(player) &&
        heightBeforeMovement <= kLandingTouchHeight &&
        speedBeforeMovement >= kMinimumLandingSpeed) {
        state_ = FlightState::Landing;
        active_ = false;
        superboostUntilShiftRelease_ = false;
        superboostWasAirborne_ = false;
        ENTITY::SET_ENTITY_HAS_GRAVITY(player, true);
        return;
    }

    const bool moveForward = CONTROLS::IS_CONTROL_PRESSED(0, kMoveForwardControl);
    if (!moveForward) {
        ENTITY::SET_ENTITY_VELOCITY(player, 0.0f, 0.0f, 0.0f);
        state_ = FlightState::Hover;
        return;
    }

    const Vector3 cameraRotation = CAM::GET_GAMEPLAY_CAM_ROT(2);
    const float pitch = cameraRotation.x * kDegreesToRadians;
    const float yaw = cameraRotation.z * kDegreesToRadians;

    const float horizontalScale = std::cos(pitch);
    const float directionX = -std::sin(yaw) * horizontalScale;
    const float directionY =  std::cos(yaw) * horizontalScale;
    const float directionZ =  std::sin(pitch);

    float speed = kHoverSpeed;
    state_ = FlightState::Hover;

    if (shiftDown && superboostUntilShiftRelease_) {
        speed = kSuperboostSpeed;
        state_ = FlightState::Superboost;
    } else if (shiftDown) {
        speed = kBoostSpeed;
        state_ = FlightState::Boost;
    }

    ENTITY::SET_ENTITY_HEADING(player, cameraRotation.z);
    ENTITY::SET_ENTITY_VELOCITY(
        player,
        directionX * speed,
        directionY * speed,
        directionZ * speed
    );

    // Arm touchdown detection once superboost has actually become airborne.
    if (state_ == FlightState::Superboost &&
        (ENTITY::IS_ENTITY_IN_AIR(player) ||
         ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(player) > 1.2f)) {
        superboostWasAirborne_ = true;
    }

    // Also catch touchdown in the same frame as the superboost velocity update.
    if (superboostWasAirborne_ &&
        !ENTITY::IS_ENTITY_IN_AIR(player) &&
        ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(player) <= kLandingTouchHeight &&
        ENTITY::GET_ENTITY_SPEED(player) >= kMinimumLandingSpeed) {
        state_ = FlightState::Landing;
        active_ = false;
        superboostUntilShiftRelease_ = false;
        superboostWasAirborne_ = false;
        ENTITY::SET_ENTITY_HAS_GRAVITY(player, true);
    }
}

} // namespace superman
