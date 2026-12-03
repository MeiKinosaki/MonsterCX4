# MonsterCX4

**MonsterCX4** is an experimental, independent PlayStation 4 emulation research project for Windows 10/11 x64.

## Goals
- Host compatibility with x86-64 CPUs without requiring AVX/AVX2.
- Research low-memory operation, targeting 4 GB host RAM as a constraint, not a guarantee that PS4 games will run in 4 GB.
- Portable Windows distribution when usable.
- Incremental CPU, memory, GPU, kernel, filesystem and game-loading development.

## Version 0.1b — foundation
Implemented:
- CMake C++17 project structure.
- Host CPU architecture and logical-thread detection.
- Bounded internal memory-reservation helper.
- Unit test for memory reservations.
- Windows x64 CI workflow (build and test).

Not implemented:
- PS4 AMD Jaguar CPU emulation.
- AMD GCN GPU and graphics backends.
- Orbis OS/kernel and system libraries.
- ELF/SELF/PKG game loading.
- Audio, controllers, save states or commercial game compatibility.

Build and test success will only be claimed after a passing CI run.

## Build on Windows
Install CMake and Visual Studio 2022 Build Tools with the C++ workload:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

A 4 GB RAM target is highly restrictive for PS4 emulation. Actual compatibility and performance require measurement on real hardware.


## Memory stability and anti-stutter workstream (project-wide)
This is a permanent development priority for the 4 GB RAM research target. The goal is to reduce memory-pressure freezes, allocation spikes, and avoidable crashes; it is not a guarantee that every PS4 title can run within 4 GB.

Planned and tracked work:
- Establish a host-memory budget and configurable safety reserve; never assume all physical RAM is available to the emulator.
- Track process working set, committed memory, allocation failures, and subsystem memory use.
- Add bounded allocation pools, reuse buffers, and avoid repeated large allocations in frame-critical paths.
- Add back-pressure and graceful degradation under pressure (reduce optional caches and background work before disrupting emulation).
- Implement cache limits, least-recently-used eviction, and explicit cache cleanup.
- Stream large assets where possible rather than loading everything at once.
- Detect allocation failures and report actionable diagnostics instead of silently continuing with invalid state.
- Keep memory-pressure handling coordinated across CPU, GPU, shader/pipeline caches, audio, filesystem, UI, and save-state subsystems.
- Add stress tests for fragmentation, allocation failure, repeated load/unload, long sessions, and low-memory conditions.
- Measure frame-time spikes and memory usage before/after each optimization; do not label an optimization successful without test evidence.

Status: requirements recorded; these optimizations are not yet implemented or validated unless separately listed in the implementation status above.


## Memory manager progress
The core memory helper now tracks a fixed allocation budget, rejects reservations that exceed the remaining budget, supports releasing a matching reservation, and reports current usage, available capacity, and high-water usage. Unit tests cover limit rejection, release, reset, and high-water tracking.

This is bookkeeping for MonsterCX4-owned allocations only; it is not yet an operating-system-wide RAM monitor, a PS4 guest-memory implementation, or a complete anti-stutter solution. Pool allocators, cache eviction, streaming, pressure-based quality reduction, and long-session stress tests remain future work.
