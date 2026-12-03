#include "monster/memory/memory_manager.h"
#include <cassert>

int main() {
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
