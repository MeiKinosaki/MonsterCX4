#include "monster/memory/memory_pressure.h"

namespace monster {
MemoryPressureController::MemoryPressureController(std::uint64_t safety_reserve_bytes,
                                                   std::uint64_t hard_cap_bytes,
                                                   std::uint64_t warning_headroom_bytes) noexcept
    : safety_reserve_bytes_(safety_reserve_bytes),
      hard_cap_bytes_(hard_cap_bytes),
      warning_headroom_bytes_(warning_headroom_bytes) {}

MemoryPressureDecision MemoryPressureController::evaluate(
    const HostMemorySnapshot& snapshot) const noexcept {
    MemoryPressureDecision decision{};
    decision.safe_budget_bytes = calculate_safe_budget(
        snapshot, safety_reserve_bytes_, hard_cap_bytes_);

    if (!snapshot.valid || snapshot.total_physical_bytes == 0 ||
        snapshot.available_physical_bytes <= safety_reserve_bytes_ ||
        decision.safe_budget_bytes == 0) {
        decision.level = MemoryPressureLevel::Critical;
        decision.trim_optional_caches = true;
        decision.pause_background_loading = true;
        return decision;
    }

    const auto warning_threshold =
        safety_reserve_bytes_ > UINT64_MAX - warning_headroom_bytes_
            ? UINT64_MAX
            : safety_reserve_bytes_ + warning_headroom_bytes_;

    if (snapshot.available_physical_bytes <= warning_threshold) {
        decision.level = MemoryPressureLevel::Warning;
        decision.trim_optional_caches = true;
        decision.pause_background_loading = false;
        return decision;
    }

    decision.level = MemoryPressureLevel::Normal;
    decision.trim_optional_caches = false;
    decision.pause_background_loading = false;
    return decision;
}
}
