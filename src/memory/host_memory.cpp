#include "monster/memory/host_memory.h"

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#elif defined(__linux__)
#include <sys/sysinfo.h>
#endif

namespace monster {
std::uint64_t calculate_safe_budget(const HostMemorySnapshot& snapshot,
                                    std::uint64_t safety_reserve_bytes,
                                    std::uint64_t hard_cap_bytes) noexcept {
    if (!snapshot.valid || snapshot.total_physical_bytes == 0 ||
        snapshot.available_physical_bytes <= safety_reserve_bytes ||
        hard_cap_bytes == 0) {
        return 0;
    }
    const auto after_reserve = snapshot.available_physical_bytes - safety_reserve_bytes;
    return after_reserve < hard_cap_bytes ? after_reserve : hard_cap_bytes;
}

HostMemorySnapshot query_host_memory() noexcept {
    HostMemorySnapshot result{};
#if defined(_WIN32)
    MEMORYSTATUSEX status{};
    status.dwLength = sizeof(status);
    if (GlobalMemoryStatusEx(&status) != 0) {
        result.total_physical_bytes = status.ullTotalPhys;
        result.available_physical_bytes = status.ullAvailPhys;
        result.valid = true;
    }
#elif defined(__linux__)
    struct sysinfo info{};
    if (sysinfo(&info) == 0) {
        const auto unit = static_cast<std::uint64_t>(info.mem_unit);
        result.total_physical_bytes = static_cast<std::uint64_t>(info.totalram) * unit;
        result.available_physical_bytes =
            (static_cast<std::uint64_t>(info.freeram) +
             static_cast<std::uint64_t>(info.bufferram)) * unit;
        result.valid = true;
    }
#endif
    return result;
}
}
