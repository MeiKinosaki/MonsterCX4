#include "monster/platform/cpu_info.h"
#include "monster/memory/memory_manager.h"\n#include "monster/memory/host_memory.h"
#include <iostream>

int main() {
    const auto cpu = monster::detect_cpu();
    constexpr std::size_t initial_memory_budget = 64u * 1024u * 1024u;
    monster::MemoryManager memory(initial_memory_budget);

    std::cout << "MonsterCX4 - experimental PS4 emulator foundation\n";
    std::cout << "Build: 0.1b | Architecture: " << cpu.architecture << '\n';
    std::cout << "Logical processors: " << cpu.logical_threads << '\n';
    std::cout << "AVX/AVX2 requirement: none in this foundation\n";
    std::cout << "Initial internal memory budget: " << memory.limit() / (1024u * 1024u) << " MiB\n";
    std::cout << "Status: foundation only; commercial PS4 games are not yet supported.\n";
    return cpu.x86_64 ? 0 : 2;
}
