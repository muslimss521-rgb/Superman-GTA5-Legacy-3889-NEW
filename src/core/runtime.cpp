#include "core/runtime.h"
#include "config/config.h"
namespace superman {
void Runtime::initialize() {
    if (initialized_) return;
    Config::load("Superman.ini");
    initialized_ = true;
}
void Runtime::update() {
    if (!initialized_) return;
}
void Runtime::shutdown() {
    if (!initialized_) return;
    initialized_ = false;
}
}
