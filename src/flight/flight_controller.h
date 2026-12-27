#pragma once

#include <array>
#include "types.h"
#include "config/flight_config.h"

namespace superman {

enum class FlightState { Grounded, Takeoff, Hover, Boost, Superboost, Braking, Landing };

// Неизменяемый для потребителей результат одного тика. События живут ровно один кадр.
// Landing уже отпустил физику педа, но несёт координаты для ударной волны.
struct FlightFrame {
    Ped player = 0;
    FlightState state = FlightState::Grounded;
    float speed = 0.0f, dt = 0.0f;
    bool tookOff = false, sonicBoom = false;

    bool landingRequested = false, enteredHover = false;
    float forward = 0.f, side = 0.f, horizontal = 0.f;
    const char* motion = "idle";
    bool measured = false;
    float progress = 0.f, command = 0.f;
    float afterTurn = -1.f, afterProtection = -1.f, afterPose = -1.f, endSpeed = -1.f;
    bool retried = false;

    bool superLanding = false;
    bool active() const noexcept {
        return state != FlightState::Grounded && state != FlightState::Landing;
    }
    bool fast() const noexcept {
        return state == FlightState::Boost || state == FlightState::Superboost;
    }
};

namespace flight_detail {
// Вектор для расчётов. SDK Vector3 содержит выравнивающие DWORD после каждой компоненты.
// Передавать Vec3* вместо Vector3* в нативы нельзя.
struct Vec3 {
    float x = 0.0f, y = 0.0f, z = 0.0f;
    Vec3 operator+(Vec3 b) const { return {x + b.x, y + b.y, z + b.z}; }
    Vec3 operator-(Vec3 b) const { return {x - b.x, y - b.y, z - b.z}; }
    Vec3 operator*(float s) const { return {x * s, y * s, z * s}; }
    float dot(Vec3 b) const { return x * b.x + y * b.y + z * b.z; }
    float length() const;
};
}

class FlightController {
public:
    static bool powerDown();
    static bool sampleR();
    static void keyboard(DWORD key, WORD, BYTE, BOOL, BOOL, BOOL, BOOL up);
    void initialize(const FlightConfig& config);
    FlightFrame update(float dt, bool aiming = false);
    void shutdown() noexcept;
    // Измеряем результат на границах модулей, не меняя порядок их обновления.
    float readHorizontal() const;
    void finishMotion(FlightFrame& frame);
private:
    using Vec3 = flight_detail::Vec3;
    struct Input {
        float forward = 0.0f, side = 0.0f;
        bool boost = false, boostEdge = false, toggleEdge = false;
        bool moving() const { return forward != 0.0f || side != 0.0f; }
    };
    struct Probe {
        int handle = 0;
        float offset = 0.f;
        bool hit = false;
        Vector3 point{}, normal{};
    };
    struct Sweep {
        std::array<Probe, 3> probes{};
        Vec3 start{}, direction{};
        float distance = 0.0f, speed = 0.0f, age = 0.0f;
        bool pending = false;
    };
    FlightConfig config_{};
    FlightState state_ = FlightState::Grounded;
    Ped owner_ = 0;
    Hash model_ = 0;
    bool wet_ = false, hadContact_ = false;
    BOOL ragdoll_ = TRUE;
    bool lastToggle_ = false, lastBoost_ = false, primed_ = false;
    bool releaseBrake_ = false, blocked_ = false, sweptBrake_ = false;
    DWORD tapTime_ = 0, flightTapTime_ = 0;
    Ped firstTapPed_ = 0;
    bool firstTapGrounded_ = false;
    float timer_ = 0.0f, bob_ = 0.0f, drag_ = 0.0f;
    FlightState pose_ = FlightState::Grounded;
    float transitionAge_ = 0.f, transitionPitch_ = 0.f;
    float descentSpeed_ = 0.f, slideTime_ = 0.f;
    Vec3 wallNormal_{};
    void slide();
    float turnLean_ = 0.f;
    float pitch_ = 0.0f, roll_ = 0.0f, yaw_ = 0.0f, previousYaw_ = 0.0f;
    float currentSpeed_ = 0.0f;
    Vec3 currentVelocity_{}, targetVelocity_{};
    Sweep sweep_{};
    Vec3 lastPosition_{}, lastDirection_{}, applied_{};
    float advance_ = 0.f;
    const char* stopReason_ = "stop";
    float stalled_ = 0.f, blockTime_ = 0.f;
    unsigned stationaryFrames_ = 0;
    bool recovery_ = false;
    bool trackingMotion_ = false, inhibitBoost_ = false;
    void monitorMotion(FlightFrame& frame, const Input& input);
    // Отменённые запросы дочитываются, но не могут изменить положение нового педа.
    std::array<int, 12> retired_{};
    float floorTime_ = 0.0f;
    bool floorApproach_ = false;
    bool superDescent_ = false, manualDescent_ = false, suspended_ = false;

    Input sample();
    void enable(Ped ped, float cameraYaw, bool groundJump);
    void disable(FlightState next = FlightState::Grounded) noexcept;
    void stopAtObstacle(const char* reason = "stop");
    void descendToLand(float dt);
    void selectState(const Input& input, FlightFrame& frame);
    void steer(const Input& input, const Vector3& camera, float dt);
    void orient(const Input& input, const Vector3& camera, float dt, bool aiming);
    void move(float dt);
    void stepSweep(float dt);
    void beginSweep(float dt);
    void cancelSweep() noexcept;
    void drainRetired();
};

} // namespace superman
