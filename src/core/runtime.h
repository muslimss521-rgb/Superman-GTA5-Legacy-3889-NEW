#pragma once
namespace superman {
class Runtime {
public:
    void initialize();
    void update();
    void shutdown();
private:
    bool initialized_ = false;
};
}
