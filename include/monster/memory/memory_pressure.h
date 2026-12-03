#pragma once
#include "monster/memory/host_memory.h"
#include <cstdint>

namespace monster {
enum class MemoryPressureLevel {
    Normal,
    Warning,
    Critical
};

struct MemoryPressureDecision {
    MemoryPressureLevel level = MemoryPressureLevel::Critical;
    std::uint64_t safe_budget_bytes = 0;
    bool trim_optional_caches = false;
    bool pause_background_loading = true;
};

class MemoryPressureController {
public:
    MemoryPressureController(std::uint64_t safety_reserve_bytes,
                             std::uint64_t hard_cap_bytes,
                             std::uint64_t warning_headroom_bytes) noexcept;
    MemoryPressureDecision evaluate(const HostMemorySnapshot& snapshot) const noexcept;
private:
    std::uint64_t safety_reserve_bytes_;
    std::uint64_t hard_cap_bytes_;
    std::uint64_t warning_headroom_bytes_;
};
}
