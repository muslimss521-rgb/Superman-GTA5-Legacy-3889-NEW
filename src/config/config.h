#pragma once
#include <string>
namespace superman {
class Config {
public:
    static void load(const std::string& path);
};
}
