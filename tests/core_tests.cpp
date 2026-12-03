#include "monster/memory/memory_manager.h"
#include "monster/memory/host_memory.h"\n#include "monster/memory/memory_pressure.h"
#include <cassert>

int main() {
    const monster::HostMemorySnapshot host{
        4ull * 1024 * 1024 * 1024,
        2ull * 1024 * 1024 * 1024,
        true
    };
    assert(monster::calculate_safe_budget(
        host, 512ull * 1024 * 1024, 1024ull * 1024 * 1024) == 1024ull * 1024 * 1024);
    assert(monster::calculate_safe_budget(
        host, 1536ull * 1024 * 1024, 1024ull * 1024 * 1024) == 512ull * 1024 * 1024);
    assert(monster::calculate_safe_budget(
        host, 2ull * 1024 * 1024 * 1024, 1024ull * 1024 * 1024) == 0);
    assert(monster::calculate_safe_budget({}, 0, 1024) == 0);

    constexpr std::uint64_t MiB = 1024ull * 1024;\n    monster::MemoryPressureController pressure(512 * MiB, 1024 * MiB, 512 * MiB);\n    const auto normal = pressure.evaluate({4 * 1024 * MiB, 2 * 1024 * MiB, true});\n    assert(normal.level == monster::MemoryPressureLevel::Normal);\n    assert(!normal.trim_optional_caches);\n    const auto warning = pressure.evaluate({4 * 1024 * MiB, 800 * MiB, true});\n    assert(warning.level == monster::MemoryPressureLevel::Warning);\n    assert(warning.trim_optional_caches);\n    assert(!warning.pause_background_loading);\n    const auto critical = pressure.evaluate({4 * 1024 * MiB, 400 * MiB, true});\n    assert(critical.level == monster::MemoryPressureLevel::Critical);\n    assert(critical.trim_optional_caches);\n    assert(critical.pause_background_loading);\n    const auto invalid = pressure.evaluate({});\n    assert(invalid.level == monster::MemoryPressureLevel::Critical);\n\n    monster::MemoryManager memory(1024);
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
