#pragma once
#include "slice/DismembermentController.h"

namespace superman::heat {
constexpr Hash kCarbine = 0x83BF0278u;
constexpr Hash kSniper = 0x05FC3C11u, kShock = 0x3656C8C1u;
class Hits {
public:
    DismembermentController split;
    void reset();
    void thaw(float dt, bool all = false);
    static void gust(const Config& cfg, Ped owner, Vec3 direction);
    void loseContact();
    float heat(const Config& cfg) const;
    void continuous(const Config& cfg, const Ray& contact, Ped owner, double timestamp, Mode mode = Mode::Laser);
    void slice(const Config& cfg, const Ray& contact, Ped owner);
    void wave(const Config& cfg, Request tag, Probes& probes);
    void resolve(const Config& cfg, const Request& result, double now);
private:
    struct Contact {
        Target target{};
        Vec3 point{};
        double wheelTime = 0, last = -1, time = 0, pending = 0, tick = 0;
        bool ignited = false, exploded = false;
        int wheel = -1;
        Entity gun = 0;
        double exposure = 0;
        bool dropped = false;
    } contact_, heavy_;
    struct Cold { Target target{}; float left = 0; };
    std::array<Cold,16> cold_{};
    struct Fraction { Target target{}; double remainder = 0; };
    std::array<Fraction,64> fractions_{};
    size_t cursor_ = 0;
    void shock(Target t, double amount);
    void chill(Target t);
    void beginWave(const Config&, const Ray&, Ped, double, bool);
    Target finisher_{};
    Vec3 finishPoint_{};
    Once exploded_;
    double nextWave_ = 0, expires_ = 0;
    std::uint64_t waveId_ = 0;
    bool electric_ = false;
public:
    struct Arc { Vec3 a{}, b{}; double until = 0; };
    std::array<Arc,2> arcs{};
private:
    Once affected_;
    struct Candidate {
        Target target{};
        float distance = 0;
    };
    std::array<Candidate, 12> candidates_{};
    std::array<int, 4096> pool_{};
    int count_ = 0, next_ = 0;
    float radius_ = 0, damage_ = 0, impulse_ = 0;
    Vec3 center_{}, origin_{}, direction_{};
    void collect(const Config& cfg, Ped owner, Entity skip, int count);
};
} // namespace superman::heat
