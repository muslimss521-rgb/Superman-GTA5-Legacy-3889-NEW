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
constexpr float kCollisionClearance = 1.0f;
constexpr float kMaxMovementDeltaSeconds = 0.05f;
constexpr float kLandingTouchHeight = 0.65f;
constexpr float kMinimumLandingSpeed = 8.0f;
constexpr std::uint64_t kDoubleTapWindowMs = 700;

constexpr float kDegreesToRadians = 0.017453292519943295769f;

bool keyDown(int key) noexcept {
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

// Start an asynchronous capsule sweep around the player's body.
// Its handle is polled on the following game tick before any movement is applied.
int startPlayerSweep(
    const Vector3& from,
    const Vector3& to,
    Entity ignoredEntity,
    float bodyHeightOffset
) noexcept {
    constexpr std::uint64_t kStartShapeTestCapsule = 0x28579D1B8F8AAC80;
    // Three parallel sweeps are issued at ankle, torso and head height.
    // Each capsule follows the flight segment and overlaps the full ped body.
    return invoke<int>(
        kStartShapeTestCapsule,
        from.x, from.y, from.z + bodyHeightOffset,
        to.x, to.y, to.z + bodyHeightOffset,
        0.42f, 511, ignoredEntity, 7
    );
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
    superboostUntilShiftRelease_ = false;
    previousShiftDown_ = keyDown(kShiftKey);
    lastShiftTapMs_ = 0;
    for (int& test : pendingSuperboostShapeTests_) test = 0;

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
    previousShiftDown_ = false;
    lastShiftTapMs_ = 0;
    for (int& test : pendingSuperboostShapeTests_) test = 0;
    wasParachuteFreeFall_ = false;
    wasFreeFalling_ = false;
}

void FlightController::shutdown() noexcept {
    // Called during DLL detach; do not invoke game natives under the loader lock.
    active_ = false;
    state_ = FlightState::Grounded;
    superboostWasAirborne_ = false;
    for (int& test : pendingSuperboostShapeTests_) test = 0;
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

    // Once the second Shift tap is detected, keep Superboost latched while W
    // remains held. Releasing Shift after the double tap must not drop back to Boost.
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

    // Keyboard flight input is camera-relative: W/S move along the view
    // direction, while A/D strafe along the camera's horizontal right axis.
    const float forwardInput =
        (keyDown('W') ? 1.0f : 0.0f) - (keyDown('S') ? 1.0f : 0.0f);
    const float lateralInput =
        (keyDown('D') ? 1.0f : 0.0f) - (keyDown('A') ? 1.0f : 0.0f);
    const bool hasMovementInput =
        (forwardInput != 0.0f) || (lateralInput != 0.0f);

    if (!hasMovementInput) {
        superboostUntilShiftRelease_ = false;
        lastShiftTapMs_ = 0;
        for (int& test : pendingSuperboostShapeTests_) test = 0;
        ENTITY::SET_ENTITY_VELOCITY(player, 0.0f, 0.0f, 0.0f);
        state_ = FlightState::Hover;
        return;
    }

    const Vector3 cameraRotation = CAM::GET_GAMEPLAY_CAM_ROT(2);
    const float pitch = cameraRotation.x * kDegreesToRadians;
    const float yaw = cameraRotation.z * kDegreesToRadians;

    // Clamp pitch so looking almost straight up/down remains numerically stable.
    const float safePitch = (pitch < -1.553343f) ? -1.553343f
        : ((pitch > 1.553343f) ? 1.553343f : pitch);
    const float horizontalScale = std::cos(safePitch);

    // GTA camera forward and right vectors in world space.
    const float forwardX = -std::sin(yaw) * horizontalScale;
    const float forwardY =  std::cos(yaw) * horizontalScale;
    const float forwardZ =  std::sin(safePitch);
    const float rightX = std::cos(yaw);
    const float rightY = std::sin(yaw);

    float directionX = forwardX * forwardInput + rightX * lateralInput;
    float directionY = forwardY * forwardInput + rightY * lateralInput;
    float directionZ = forwardZ * forwardInput;

    // Normalize diagonals so W+A is not faster than W or A alone.
    const float directionLength = std::sqrt(
        directionX * directionX + directionY * directionY + directionZ * directionZ);
    if (directionLength > 0.001f) {
        directionX /= directionLength;
        directionY /= directionLength;
        directionZ /= directionLength;
    }

    float speed = kHoverSpeed;
    state_ = FlightState::Hover;

    if (superboostUntilShiftRelease_) {
        speed = kSuperboostSpeed;
        state_ = FlightState::Superboost;
    } else if (shiftDown) {
        speed = kBoostSpeed;
        state_ = FlightState::Boost;
    }

    ENTITY::SET_ENTITY_HEADING(player, cameraRotation.z);

    if (state_ == FlightState::Superboost) {
        // Keep the full target speed, but apply each movement segment only after
        // GTA completes a swept capsule test on the next tick.
        ENTITY::SET_ENTITY_VELOCITY(player, 0.0f, 0.0f, 0.0f);

        const float dt = (deltaSeconds > 0.0f)
            ? (deltaSeconds < kMaxMovementDeltaSeconds
                ? deltaSeconds : kMaxMovementDeltaSeconds)
            : 0.0f;
        const float distance = speed * dt;

        constexpr std::uint64_t kGetShapeTestResult = 0x3D87450E15D98694;
        constexpr float kSweepHeights[3] = {0.25f, 0.90f, 1.55f};
        bool sweepPending = false;
        bool sweepInvalid = false;
        bool collisionFound = false;
        float nearestSafeDistance = distance;

        // Poll every height lane. Do not advance until all three sweeps finish.
        for (int i = 0; i < 3; ++i) {
            int& handle = pendingSuperboostShapeTests_[i];
            if (handle == 0 || handle == -1) continue;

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
                sweepPending = true;
                continue;
            }
            if (result == 0) {
                sweepInvalid = true;
                handle = 0;
                continue;
            }

            handle = -1; // completed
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
                    if (safeDistance < nearestSafeDistance) {
                        nearestSafeDistance = safeDistance;
                    }
                    collisionFound = true;
                }
            }
        }

        if (collisionFound) {
            const float segmentX = pendingSuperboostTarget_.x - pendingSuperboostStart_.x;
            const float segmentY = pendingSuperboostTarget_.y - pendingSuperboostStart_.y;
            const float segmentZ = pendingSuperboostTarget_.z - pendingSuperboostStart_.z;
            const float segmentLength = std::sqrt(
                segmentX * segmentX + segmentY * segmentY + segmentZ * segmentZ);
            if (segmentLength > 0.001f) {
                const float ratio = nearestSafeDistance / segmentLength;
                ENTITY::SET_ENTITY_COORDS_NO_OFFSET(
                    player,
                    pendingSuperboostStart_.x + segmentX * ratio,
                    pendingSuperboostStart_.y + segmentY * ratio,
                    pendingSuperboostStart_.z + segmentZ * ratio,
                    FALSE, FALSE, FALSE
                );
            }
            for (int& test : pendingSuperboostShapeTests_) test = 0;
            sweepPending = true; // hold position; do not launch another segment this tick
        } else if (sweepInvalid) {
            for (int& test : pendingSuperboostShapeTests_) test = 0;
        } else {
            bool allComplete = true;
            for (int test : pendingSuperboostShapeTests_) {
                if (test != -1) allComplete = false;
                if (test > 0) sweepPending = true;
            }
            if (!sweepPending && allComplete) {
                ENTITY::SET_ENTITY_COORDS_NO_OFFSET(
                    player,
                    pendingSuperboostTarget_.x,
                    pendingSuperboostTarget_.y,
                    pendingSuperboostTarget_.z,
                    FALSE, FALSE, FALSE
                );
                for (int& test : pendingSuperboostShapeTests_) test = 0;
            }
        }

        bool noSweepActive = true;
        for (int test : pendingSuperboostShapeTests_) {
            if (test != 0) noSweepActive = false;
        }
        if (noSweepActive && !sweepPending && distance > 0.0f) {
            const Vector3 current = ENTITY::GET_ENTITY_COORDS(player, TRUE);
            pendingSuperboostStart_ = current;
            // ScriptHookV Vector3 contains padding DWORDs; assign coordinates explicitly.
            pendingSuperboostTarget_.x = current.x + directionX * distance;
            pendingSuperboostTarget_.y = current.y + directionY * distance;
            pendingSuperboostTarget_.z = current.z + directionZ * distance;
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
