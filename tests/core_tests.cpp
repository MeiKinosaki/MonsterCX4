#include "monster/memory/memory_manager.h"
#include <cassert>

int main() {
    monster::MemoryManager memory(1024);
    assert(memory.used() == 0);
    assert(memory.reserve(512));
    assert(memory.used() == 512);
    assert(!memory.reserve(513));
    memory.reset();
    assert(memory.used() == 0);
    return 0;
}
