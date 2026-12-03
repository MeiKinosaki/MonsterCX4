#pragma once
#include <string>

namespace monster {
struct CpuInfo {
    std::string architecture;
    unsigned logical_threads = 0;
    bool x86_64 = false;
};
CpuInfo detect_cpu();
}
