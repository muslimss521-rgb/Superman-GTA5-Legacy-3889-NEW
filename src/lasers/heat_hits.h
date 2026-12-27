#pragma once
#include "lasers/heat_probes.h"

namespace superman::heat {
constexpr Hash kCarbine = 0x83BF0278u, kMachete = 0xDD5DF8D9u;
constexpr Hash kSniper = 0x05FC3C11u, kFire = 0xDF8E89EBu;
struct Metrics {
    unsigned cameras = 0, eyes = 0, contacts = 0, allowed = 0;
    double dose = 0, applied = 0, age = 0, reportAt = 0;
    Target target{}, pending{};
    Hash material = 0;
    float before = 0, after = 0, deformation = 0;
    int armor = 0, armorAfter = 0;
    const char* reason = "idle";
    void sample();
    void report(Mode, double now);
};
class Renderer;
class Hits {
public:
    Metrics stats{};
    void reset();
    void loseContact();
    float heat(const Config& cfg) const;
    void expose(const Config&, Mode, const Ray&, Ped, double now);
    void update(const Config&, Ped, float dt);
    void thaw() { cold_ = {}; }
    double remainder() const { return laser_.pending; }
    bool vaporized() const { return vaporized_; }
    void slice(const Config& cfg, const Ray& contact, Ped owner);
    void wave(const Config& cfg, Request tag, Probes& probes);
    void resolve(const Config& cfg, const Request& result, double now, Renderer&);
private:
    struct Contact {
        Target target{};
        Vec3 point{};
        double last = -1, time = 0, pending = 0, tick = 0;
        bool ignited = false;
        int wheel = -1, burst = 0;
        Entity weapon = 0;
        double since = 0;
    } laser_, heavy_;
    struct Cold { Target target{}; float left = 0; };
    std::array<Cold,16> cold_{};
    struct Fraction { Target target{}; double value = 0; };
    std::array<Fraction,64> fractions_{};
    size_t cursor_ = 0;
    Once affected_, exploded_, disarmed_;
    double nextWave_ = 0, expires_ = 0;
    std::uint64_t generation_ = 0;
    bool electric_ = false, vaporized_ = false;
    int chains_ = 0;
    void beginWave(const Config&, const Ray&, Ped, double now, bool electric);
    void fraction(Target, double amount);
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
