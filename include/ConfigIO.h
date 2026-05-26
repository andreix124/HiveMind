#pragma once
#include "Config.h"

class ConfigIO {
public:
    static bool load(const char* filename, Config& cfg);
};
