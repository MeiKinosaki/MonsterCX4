#include "monster/platform/cpu_info.h"
#include <thread>

namespace monster {
CpuInfo detect_cpu() {
    CpuInfo info;
#if defined(_M_X64) || defined(__x86_64__)
    info.architecture = "x86_64";
    info.x86_64 = true;
#elif defined(_M_IX86) || defined(__i386__)
    info.architecture = "x86";
#elif defined(_M_ARM64) || defined(__aarch64__)
    info.architecture = "ARM64";
#else
    info.architecture = "unknown";
#endif
    info.logical_threads = std::thread::hardware_concurrency();
    return info;
}
}
