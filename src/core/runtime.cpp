#include "core/runtime.h"
#include "config/ini.h"
#include "lasers/heat_natives.h"
#include <utility>

namespace superman {
void Runtime::initialize(HMODULE module) {
    if (initialized_) return;
    const auto path = ini::iniPath(module);
    if (!path.empty() && !ini::Section(path, L"General").flag(L"Enabled", true)) return;
    const auto config = FlightConfig::load(module);
    auto vision = heat::Config::load(path, config);
    if (!config.enabled && !vision.enabled) return;
#ifdef SUPERMAN_HEAT_TRACE
    if (vision.enabled && ini::Section(path,L"HeatVision").flag(L"TraceNatives",true))
        heat::trace::openLog(path);
#endif
    flight_.initialize(config);
    animation_.initialize(config);
    effects_.initialize(config,module);
    initialized_ = true;
    heat_.initialize(std::move(vision), config.enabled);
}

void Runtime::update() {
    if (!initialized_) return;
    // Только контроллер полёта меняет автомат. Все потребители видят один и тот же
    // кадр, включая результаты коллизий, Landing и одноразовый переход на сверхзвук.
    const FlightFrame frame = flight_.update(GAMEPLAY::GET_FRAME_TIME(), heat_.aiming());
    animation_.update(frame);
    effects_.update(frame);
    heat_.update(frame);
}

void Runtime::shutdown() noexcept {
    if (!initialized_) return;
    heat_.shutdown();
    effects_.shutdown();
    animation_.shutdown();
    flight_.shutdown();
#ifdef SUPERMAN_HEAT_TRACE
    heat::trace::closeLog();
#endif
    initialized_ = false;
}
} // namespace superman
