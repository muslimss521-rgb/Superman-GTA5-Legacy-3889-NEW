#pragma once
#include "slice/DismembermentController.h"

namespace superman::heat {
constexpr Hash kCarbine = 0x83BF0278u;
constexpr Hash kSniper = 0x05FC3C11u, kFire = 0xDF8E89EBu;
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
    void blast(const Config& cfg, const Ray& contact, Ped owner, float q);
    void wave(const Config& cfg, Request tag, Probes& probes);
    void resolve(const Config& cfg, const Request& result);
private:
    struct Contact {
        Target target{};
        Vec3 point{};
        double nextShock = 0, last = -1, time = 0, pending = 0, tick = 0;
        bool ignited = false, exploded = false;
    } contact_;
    struct Frozen { Target target{}; float left = 0; };
    std::array<Frozen,16> frozen_{};
    void freeze(Target t);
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
