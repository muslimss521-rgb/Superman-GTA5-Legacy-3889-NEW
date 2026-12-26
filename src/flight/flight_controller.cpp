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
constexpr float kMaxPhysicsFlightSpeed = 120.0f;
constexpr float kCollisionClearance = 1.0f;
constexpr float kMaxMovementDeltaSeconds = 0.05f;
constexpr float kLandingTouchHeight = 0.65f;
constexpr float kMinimumLandingSpeed = 8.0f;
constexpr std::uint64_t kDoubleTapWindowMs = 400;

constexpr float kDegreesToRadians = 0.017453292519943295769f;

bool keyDown(int key) noexcept {
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

// A swept capsule checks the player's body volume, not just a thin center line.
// Shape tests are asynchronous: Pending must never be treated as a clear path.
enum class SweepResult { Clear, Hit, Pending };

SweepResult sweepPlayerPath(
    const Vector3& from,
    const Vector3& to,
    Entity ignoredEntity,
    Vector3& hitPosition
) noexcept {
    constexpr std::uint64_t kStartShapeTestCapsule = 0x28579D1B8F8AAC80;
    constexpr std::uint64_t kGetShapeTestResult = 0x3D87450E15D98694;

    const int handle = invoke<int>(
        kStartShapeTestCapsule,
        from.x, from.y, from.z + 0.9f,
        to.x, to.y, to.z + 0.9f,
        0.45f, 511, ignoredEntity, 7
    );
    if (handle == 0) {
        return SweepResult::Pending;
    }

    for (int attempt = 0; attempt < 8; ++attempt) {
        BOOL didHit = FALSE;
        Vector3 surfaceNormal{};
        Entity hitEntity = 0;
        const int result = invoke<int>(
            kGetShapeTestResult,
            handle, &didHit, &hitPosition, &surfaceNormal, &hitEntity
        );

        if (result == 2) {
            return didHit != FALSE ? SweepResult::Hit : SweepResult::Clear;
        }
        if (result == 0) {
            return SweepResult::Pending;
        }
    }

    return SweepResult::Pending;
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

    // Remove any currently equipped parachute. Config flags 362/363 are
    // HasReserveParachute / UseReserveParachute; false clears both states.
    constexpr Hash kParachuteWeaponHash = 0xFBAB5776;
    WEAPON::REMOVE_WEAPON_FROM_PED(player, kParachuteWeaponHash);
    wasParachuteFreeFall_ = false;
    wasFreeFalling_ = false;

    // Keep the ped out of ragdoll/parachute fallback while custom flight runs.
    PED::SET_PED_CAN_RAGDOLL(player, false);
    PED::SET_PED_CONFIG_FLAG(player, 362, false);
    PED::SET_PED_CONFIG_FLAG(player, 363, false);

    // Cancel momentum and gravity so H starts with a stable stationary hover.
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

    // RAGE may re-grant the parachute at altitude. Remove it whenever it
    // reappears, and clear the parachute backpack component only in that case.
    constexpr Hash kParachuteWeaponHash = 0xFBAB5776;
    if (WEAPON::HAS_PED_GOT_WEAPON(player, kParachuteWeaponHash, FALSE)) {
        WEAPON::REMOVE_WEAPON_FROM_PED(player, kParachuteWeaponHash);
        PED::SET_PED_COMPONENT_VARIATION(player, 5, 0, 0, 0);
    }

    CONTROLS::DISABLE_CONTROL_ACTION(0, 144, true); // parachute deploy
    CONTROLS::DISABLE_CONTROL_ACTION(0, 145, true); // parachute detach
    PED::SET_PED_CAN_RAGDOLL(player, false);
    PED::SET_PED_CONFIG_FLAG(player, 362, false); // HasReserveParachute
    PED::SET_PED_CONFIG_FLAG(player, 363, false); // UseReserveParachute
    PED::SET_PED_RESET_FLAG(player, 217, true);   // DisableParachuting

    // State 0 means no parachute task is active; only 1..3 or explicit
    // free-fall indicate a deployed/falling parachute task.
    const int parachuteState = PED::GET_PED_PARACHUTE_STATE(player);
    const bool parachuteTaskActive =
        (parachuteState >= 1 && parachuteState <= 3) ||
        PED::IS_PED_IN_PARACHUTE_FREE_FALL(player);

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

    // Clamp pitch so looking behind/over the shoulder cannot invert horizontal
    // movement and send the player backwards through the map.
    const float safePitch = (pitch < -1.553343f) ? -1.553343f
        : ((pitch > 1.553343f) ? 1.553343f : pitch);
    const float horizontalScale = std::cos(safePitch);
    const float directionX = -std::sin(yaw) * horizontalScale;
    const float directionY =  std::cos(yaw) * horizontalScale;
    const float directionZ =  std::sin(safePitch);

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

    if (state_ == FlightState::Superboost) {
        // Move the full 333 m/s distance only after a completed swept-capsule
        // test. No physics velocity + extra teleport: that combination tunneled
        // through geometry when the asynchronous LOS probe was still pending.
        ENTITY::SET_ENTITY_VELOCITY(player, 0.0f, 0.0f, 0.0f);

        const float dt = (deltaSeconds > 0.0f)
            ? (deltaSeconds < kMaxMovementDeltaSeconds
                ? deltaSeconds : kMaxMovementDeltaSeconds)
            : 0.0f;
        const float distance = speed * dt;
        if (distance > 0.0f) {
            const Vector3 current = ENTITY::GET_ENTITY_COORDS(player, TRUE);
            const Vector3 target{
                current.x + directionX * distance,
                current.y + directionY * distance,
                current.z + directionZ * distance
            };

            Vector3 hitPosition{};
            const SweepResult sweep = sweepPlayerPath(
                current, target, player, hitPosition
            );

            if (sweep == SweepResult::Clear) {
                ENTITY::SET_ENTITY_COORDS_NO_OFFSET(
                    player, target.x, target.y, target.z,
                    FALSE, FALSE, FALSE
                );
            } else if (sweep == SweepResult::Hit) {
                const float dx = hitPosition.x - current.x;
                const float dy = hitPosition.y - current.y;
                const float dz = hitPosition.z - current.z;
                const float hitDistance = std::sqrt(dx * dx + dy * dy + dz * dz);
                const float safeDistance = (hitDistance > kCollisionClearance)
                    ? (hitDistance - kCollisionClearance) : 0.0f;

                ENTITY::SET_ENTITY_COORDS_NO_OFFSET(
                    player,
                    current.x + directionX * safeDistance,
                    current.y + directionY * safeDistance,
                    current.z + directionZ * safeDistance,
                    FALSE, FALSE, FALSE
                );
            }
            // Pending/invalid shape test: freeze this frame rather than
            // assuming the path is clear and teleporting through an obstacle.
        }
    } else {
        ENTITY::SET_ENTITY_VELOCITY(
            player,
            directionX * speed,
            directionY * speed,
            directionZ * speed
        );
    }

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
