#pragma once
#include "slice/BodyParts.h"

namespace superman::heat {
class DismembermentController {
public:
    void prepare(const Config& cfg, const Ray& hit, Ped owner);
    void update(const Config& cfg, Ped owner, float dt);
    void clear() noexcept;
private:
    struct Slot {
        Target target{};
        Ped owner = 0;
        BodyParts parts{};
        bool confirmed = false;
        float age = 0;
    };
    std::array<Slot,3> slots_{};
};
} // namespace superman::heat
