#include "core/runtime.h"
#include "natives.h"

namespace superman {
void Runtime::initialize(HMODULE module) {
    if (initialized_) return;
    const auto config = FlightConfig::load(module);
    if (!config.enabled) return;
    flight_.initialize(config);
    animation_.initialize(config);
    effects_.initialize(config);
    initialized_ = true;
}

void Runtime::update() {
    if (!initialized_) return;
    // Только контроллер полёта меняет автомат. Оба потребителя видят один и тот же
    // кадр, включая результаты коллизий, Landing и одноразовый переход на сверхзвук.
    const FlightFrame frame = flight_.update(GAMEPLAY::GET_FRAME_TIME());
    animation_.update(frame);
    effects_.update(frame);
}

void Runtime::shutdown() noexcept {
    if (!initialized_) return;
    effects_.shutdown();
    animation_.shutdown();
    flight_.shutdown();
    initialized_ = false;
}
} // namespace superman
