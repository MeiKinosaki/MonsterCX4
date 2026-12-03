#include "monster/memory/host_memory.h"
#include "monster/memory/memory_manager.h"
#include "monster/memory/memory_pressure.h"

#include <cassert>
#include <cstdint>

int main() {
    constexpr std::uint64_t MiB = 1024ull * 1024ull;
    const monster::HostMemorySnapshot host{
        4ull * 1024ull * MiB,
        2ull * 1024ull * MiB,
        true
    };

    assert(monster::calculate_safe_budget(host, 512ull * MiB, 1024ull * MiB) == 1024ull * MiB);
    assert(monster::calculate_safe_budget(host, 1536ull * MiB, 1024ull * MiB) == 512ull * MiB);
    assert(monster::calculate_safe_budget(host, 2ull * 1024ull * MiB, 1024ull * MiB) == 0);
    assert(monster::calculate_safe_budget({}, 0, 1024) == 0);

    monster::MemoryPressureController pressure(512ull * MiB, 1024ull * MiB, 512ull * MiB);
    const auto normal = pressure.evaluate({4ull * 1024ull * MiB, 2ull * 1024ull * MiB, true});
    assert(normal.level == monster::MemoryPressureLevel::Normal);
    assert(!normal.trim_optional_caches);
    assert(!normal.pause_background_loading);

    const auto warning = pressure.evaluate({4ull * 1024ull * MiB, 800ull * MiB, true});
    assert(warning.level == monster::MemoryPressureLevel::Warning);
    assert(warning.trim_optional_caches);
    assert(!warning.pause_background_loading);

    const auto critical = pressure.evaluate({4ull * 1024ull * MiB, 400ull * MiB, true});
    assert(critical.level == monster::MemoryPressureLevel::Critical);
    assert(critical.trim_optional_caches);
    assert(critical.pause_background_loading);

    const auto invalid = pressure.evaluate({});
    assert(invalid.level == monster::MemoryPressureLevel::Critical);
    assert(invalid.trim_optional_caches);
    assert(invalid.pause_background_loading);

    monster::MemoryManager memory(1024);
    assert(memory.used() == 0);
    assert(memory.available() == 1024);
    assert(memory.reserve(512));
    assert(memory.used() == 512);
    assert(memory.available() == 512);
    assert(memory.high_watermark() == 512);
    assert(!memory.reserve(513));
    assert(memory.release(512));
    assert(memory.used() == 0);
    assert(!memory.release(512));
    assert(memory.reserve(700));
    assert(memory.reserve(200));
    assert(memory.high_watermark() == 900);
    memory.reset();
    assert(memory.used() == 0);
    assert(memory.available() == 1024);
    assert(memory.high_watermark() == 900);
    return 0;
}
