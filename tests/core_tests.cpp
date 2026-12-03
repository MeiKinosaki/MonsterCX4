#include "monster/memory/memory_manager.h"
#include "monster/memory/host_memory.h"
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
