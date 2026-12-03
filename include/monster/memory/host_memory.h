#pragma once
#include <cstdint>

namespace monster {
struct HostMemorySnapshot {
    std::uint64_t total_physical_bytes = 0;
    std::uint64_t available_physical_bytes = 0;
    bool valid = false;
};

// Returns zero for invalid snapshots or when the safety reserve cannot be kept.
std::uint64_t calculate_safe_budget(const HostMemorySnapshot& snapshot,
                                    std::uint64_t safety_reserve_bytes,
                                    std::uint64_t hard_cap_bytes) noexcept;

HostMemorySnapshot query_host_memory() noexcept;
}
