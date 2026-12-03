#include "monster/platform/cpu_info.h"
#include "monster/memory/host_memory.h"
#include "monster/memory/memory_manager.h"

#include <algorithm>
#include <cstdint>
#include <iostream>

int main() {
    constexpr std::uint64_t MiB = 1024ull * 1024ull;
    constexpr std::uint64_t safety_reserve = 512ull * MiB;
    constexpr std::uint64_t hard_cap = 1024ull * MiB;
    constexpr std::uint64_t initial_cap = 64ull * MiB;

    const auto cpu = monster::detect_cpu();
    const auto host_memory = monster::query_host_memory();
    const auto safe_budget = monster::calculate_safe_budget(
        host_memory, safety_reserve, hard_cap);
    const auto initial_budget = std::min(initial_cap, safe_budget);
    monster::MemoryManager memory(static_cast<std::size_t>(initial_budget));

    std::cout << "MonsterCX4 - experimental PS4 emulator foundation\n";
    std::cout << "Build: 0.1b | Architecture: " << cpu.architecture << '\n';
    std::cout << "Logical processors: " << cpu.logical_threads << '\n';
    std::cout << "AVX/AVX2 requirement: none in this foundation\n";
    if (host_memory.valid) {
        std::cout << "Host RAM available: " << host_memory.available_physical_bytes / MiB << " MiB\n";
        std::cout << "Safe host budget (512 MiB reserve, 1 GiB cap): "
                  << safe_budget / MiB << " MiB\n";
    } else {
        std::cout << "Host RAM telemetry: unavailable; internal budget set to 0 MiB\n";
    }
    std::cout << "Initial internal memory budget: " << memory.limit() / MiB << " MiB\n";
    std::cout << "Status: foundation only; commercial PS4 games are not yet supported.\n";
    return cpu.x86_64 ? 0 : 2;
}
